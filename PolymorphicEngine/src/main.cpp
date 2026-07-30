#include "MemoryProtection.hpp"
#include "PolymorphicPayload.hpp"

#include <array>
#include <iostream>
#include <random>

alignas(16) static uint8_t g_EncryptedPayload[] = {
    0x32, 0x3E, 0x37, 0x37, 0x33, 0x7B, 0x3A, 0x2A,
    0x30, 0x30, 0x73, 0x1B, 0x7A, 0x6E, 0x7E, 0x7A,
    0x3E, 0x33, 0x22, 0x30, 0x31, 0x33, 0x2E, 0x35,
    0x30, 0x3A, 0x7A, 0x18, 0x32, 0x3B, 0x34, 0x30,
    0x3E, 0x10, 0x7C, 0x73
};

constexpr uint8_t INITIAL_KEY = 0x5A;

int main() {
    std::cout << "[+] Initializing polymorphic module...\n";
    Security::Payload::ProtectedData payload(g_EncryptedPayload, INITIAL_KEY);
    auto memorySpan = payload.AsMemorySpan();
    std::cout << "[!] Data state in memory BEFORE decryption: "
              << payload.AsStringView().substr(0, 10) << "...\n";
    std::cout << "[+] Requesting memory protection change (ReadWrite)...\n";
    auto oldProtection = Security::Memory::ChangeProtection(
        memorySpan,
        Security::Memory::ProtectionFlags::ReadWrite
    );

    if (!oldProtection) {
        std::cerr << "[-] Memory protection change error: "
                  << oldProtection.error().message() << '\n';
        return 1;
    }

    std::cout << "[+] Decrypting payload in memory...\n";
    payload.Mutate(0x00);
    std::cout << "[==] Decrypted message: " << payload.AsStringView() << "\n";
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<uint16_t> distrib(1, 255);
    const uint8_t newDynamicKey = static_cast<uint8_t>(distrib(gen));
    std::cout << "[+] Encrypting data with new dynamic key: 0x"
              << std::hex << static_cast<int>(newDynamicKey) << std::dec << "\n";
    payload.Mutate(newDynamicKey);
    std::cout << "[+] Restoring original memory protection...\n";
    auto restoreRes = Security::Memory::ChangeProtection(memorySpan, *oldProtection);
    if (!restoreRes) {
        std::cerr << "[-] Failed to restore memory protection!\n";
    }

    (void)Security::Memory::ChangeProtection(memorySpan, Security::Memory::ProtectionFlags::ReadWrite);
    payload.Wipe();
    std::cout << "[+] Memory successfully wiped.\n";

    return 0;
}