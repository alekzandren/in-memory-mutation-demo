#pragma once

#include <cstddef>
#include <expected>
#include <span>
#include <system_error>

namespace Security::Memory {

    enum class ProtectionFlags {
        Read,
        ReadWrite,
        ReadExecute,
        ReadWriteExecute
    };

    [[nodiscard]] std::expected<ProtectionFlags, std::error_code>
    ChangeProtection(std::span<std::byte> memoryRegion, ProtectionFlags newProtection) noexcept;

} // namespace Security::Memory