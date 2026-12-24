#pragma once

#include <cstdint>

namespace arch {
    enum class table_indicator : std::uint16_t {
        global,
        local
    };

    struct segment_selector {
        std::uint16_t value{};

        constexpr segment_selector() = default;
        constexpr segment_selector(const std::uint16_t from) noexcept : value(from) {
        }

        constexpr operator std::uint16_t() const noexcept {
            return value;
        }

        constexpr std::uint8_t requestor_privilege_level() const noexcept {
            return value & 0x3;
        }

        constexpr void requestor_privilege_level(const std::uint8_t v) noexcept {
            value = static_cast<std::uint16_t>((value & ~0x3) | (v & 0x3));
        }

        constexpr table_indicator table() const noexcept {
            return static_cast<table_indicator>((value >> 2) & 1);
        }

        constexpr void table(const table_indicator v) noexcept {
            value = static_cast<std::uint16_t>((value & ~(1 << 2)) | ((static_cast<std::uint16_t>(v) & 1) << 2));
        }

        constexpr std::uint16_t index() const noexcept {
            return (value >> 3) & 0x1FFF;
        }

        constexpr void index(const std::uint16_t v) noexcept {
            value = static_cast<std::uint16_t>((value & ~(0x1FFF << 3)) | ((v & 0x1FFF) << 3));
        }
    };

    struct segment_attributes {
        std::uint16_t value{};

        constexpr segment_attributes() = default;
        constexpr segment_attributes(const std::uint16_t from) noexcept : value(from) {
        }

        constexpr operator std::uint16_t() const noexcept {
            return value;
        }

        // TODO: implement attribute fields
    };
} // namespace arch
