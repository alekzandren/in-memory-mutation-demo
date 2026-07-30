#include "PolymorphicPayload.hpp"
#include <algorithm>
#include <numeric>

namespace Security::Payload {

    ProtectedData::ProtectedData(std::span<uint8_t> data, uint8_t initialKey)
        : m_data(data), m_currentKey(initialKey) {}

    void ProtectedData::Mutate(uint8_t key) noexcept {
        const uint8_t transformKey = m_currentKey ^ key;

        for (size_t i = 0; i < m_data.size(); ++i) {
            m_data[i] ^= (transformKey + static_cast<uint8_t>(i));
        }

        m_currentKey = key;
    }

    void ProtectedData::Wipe() noexcept {
        std::ranges::fill(m_data, static_cast<uint8_t>(0));
    }

    std::string_view ProtectedData::AsStringView() const noexcept {
        return std::string_view(reinterpret_cast<const char*>(m_data.data()), m_data.size());
    }

    std::span<std::byte> ProtectedData::AsMemorySpan() noexcept {
        return std::span<std::byte>(reinterpret_cast<std::byte*>(m_data.data()), m_data.size());
    }

} // namespace Security::Payload