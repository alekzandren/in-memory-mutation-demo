#pragma once

#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>

namespace Security::Payload {

    class ProtectedData {
    public:
        explicit ProtectedData(std::span<uint8_t> data, uint8_t initialKey);

        void Mutate(uint8_t key) noexcept;

        void Wipe() noexcept;

        [[nodiscard]] std::string_view AsStringView() const noexcept;
        [[nodiscard]] std::span<std::byte> AsMemorySpan() noexcept;

    private:
        std::span<uint8_t> m_data;
        uint8_t m_currentKey;
    };

} // namespace Security::Payload