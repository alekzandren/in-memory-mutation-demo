#include "MemoryProtection.hpp"

#if defined(PLATFORM_WINDOWS)
    #define WIN32_LEAN_AND_MEAN
    #include <windows.h>
#elif defined(PLATFORM_LINUX)
    #include <sys/mman.h>
    #include <unistd.h>
#endif

namespace Security::Memory {

namespace {

#if defined(PLATFORM_WINDOWS)
DWORD ToNativeFlags(ProtectionFlags flags) noexcept {
    switch (flags) {
        case ProtectionFlags::Read:             return PAGE_READONLY;
        case ProtectionFlags::ReadWrite:        return PAGE_READWRITE;
        case ProtectionFlags::ReadExecute:      return PAGE_EXECUTE_READ;
        case ProtectionFlags::ReadWriteExecute: return PAGE_EXECUTE_READWRITE;
    }
    return PAGE_NOACCESS;
}

ProtectionFlags FromNativeFlags(DWORD flags) noexcept {
    switch (flags) {
        case PAGE_READONLY:          return ProtectionFlags::Read;
        case PAGE_READWRITE:         return ProtectionFlags::ReadWrite;
        case PAGE_EXECUTE_READ:      return ProtectionFlags::ReadExecute;
        case PAGE_EXECUTE_READWRITE: return ProtectionFlags::ReadWriteExecute;
        default:                     return ProtectionFlags::Read;
    }
}
#elif defined(PLATFORM_LINUX)
int ToNativeFlags(ProtectionFlags flags) noexcept {
    switch (flags) {
        case ProtectionFlags::Read:             return PROT_READ;
        case ProtectionFlags::ReadWrite:        return PROT_READ | PROT_WRITE;
        case ProtectionFlags::ReadExecute:      return PROT_READ | PROT_EXEC;
        case ProtectionFlags::ReadWriteExecute: return PROT_READ | PROT_WRITE | PROT_EXEC;
    }
    return PROT_NONE;
}
#endif

} // namespace

[[nodiscard]] std::expected<ProtectionFlags, std::error_code>
ChangeProtection(std::span<std::byte> memoryRegion, ProtectionFlags newProtection) noexcept {
    if (memoryRegion.empty()) {
        return std::unexpected(std::make_error_code(std::errc::invalid_argument));
    }

#if defined(PLATFORM_WINDOWS)
    DWORD oldProtect = 0;
    const BOOL success = VirtualProtect(
        memoryRegion.data(),
        memoryRegion.size(),
        ToNativeFlags(newProtection),
        &oldProtect
    );

    if (!success) {
        return std::unexpected(std::error_code(static_cast<int>(GetLastError()), std::system_category()));
    }

    return FromNativeFlags(oldProtect);

#elif defined(PLATFORM_LINUX)
    // mprotect требует, чтобы адрес был выравниваем по размеру страницы (Page Boundary)
    const size_t pageSize = sysconf(_SC_PAGESIZE);
    const auto uintptr = reinterpret_cast<uintptr_t>(memoryRegion.data());
    const auto alignedPtr = reinterpret_cast<void*>(uintptr & ~(pageSize - 1));
    const size_t alignedLength = memoryRegion.size() + (uintptr - reinterpret_cast<uintptr_t>(alignedPtr));

    if (mprotect(alignedPtr, alignedLength, ToNativeFlags(newProtection)) != 0) {
        return std::unexpected(std::error_code(errno, std::generic_category()));
    }

    // В Linux mprotect не возвращает старые флаги, поэтому возвращаем базовое значение
    return ProtectionFlags::Read;
#else
    return std::unexpected(std::make_error_code(std::errc::function_not_supported));
#endif
}

} // namespace Security::Memory