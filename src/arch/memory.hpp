#pragma once

#include <bit>
#include <compare>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace arch {
    template <typename T>
    concept is_address_capable =
            (sizeof(T) == 8 && std::is_trivially_copyable_v<T>) || std::is_pointer_v<T> || std::is_null_pointer_v<T>;

    struct address {
        std::uint64_t value{};

        constexpr std::uint16_t offset_4kb() const noexcept {
            return value & 0xFFF;
        }

        constexpr void offset_4kb(const std::uint16_t v) noexcept {
            value = (value & ~0xFFFull) | (v & 0xFFFull);
        }

        constexpr std::uint32_t offset_2mb() const noexcept {
            return value & 0x1FFFFF;
        }

        constexpr void offset_2mb(const std::uint32_t v) noexcept {
            value = (value & ~0x1FFFFFull) | (v & 0x1FFFFFull);
        }

        constexpr std::uint32_t offset_1gb() const noexcept {
            return value & 0x3FFFFFFF;
        }

        constexpr void offset_1gb(const std::uint32_t v) noexcept {
            value = (value & ~0x3FFFFFFFull) | (v & 0x3FFFFFFFull);
        }

        constexpr std::uint16_t p1_index() const noexcept {
            return (value >> 12) & 0x1FF;
        }

        constexpr void p1_index(const std::uint16_t v) noexcept {
            value = (value & ~(0x1FFull << 12)) | ((v & 0x1FFull) << 12);
        }

        constexpr std::uint16_t p2_index() const noexcept {
            return (value >> 21) & 0x1FF;
        }

        constexpr void p2_index(const std::uint16_t v) noexcept {
            value = (value & ~(0x1FFull << 21)) | ((v & 0x1FFull) << 21);
        }

        constexpr std::uint16_t p3_index() const noexcept {
            return (value >> 30) & 0x1FF;
        }

        constexpr void p3_index(const std::uint16_t v) noexcept {
            value = (value & ~(0x1FFull << 30)) | ((v & 0x1FFull) << 30);
        }

        constexpr std::uint16_t p4_index() const noexcept {
            return (value >> 39) & 0x1FF;
        }

        constexpr void p4_index(const std::uint16_t v) noexcept {
            value = (value & ~(0x1FFull << 39)) | ((v & 0x1FFull) << 39);
        }

        constexpr std::uint16_t sign() const noexcept {
            return (value >> 48) & 0xFFFF;
        }

        constexpr void sign(const std::uint16_t v) noexcept {
            value = (value & ~(0xFFFFull << 48)) | ((v & 0xFFFFull) << 48);
        }

        constexpr address() = default;
        constexpr address(const is_address_capable auto& from) :
            value(std::bit_cast<std::uint64_t>(from)) {
        }

        template <std::integral T>
            requires(sizeof(T) < 8)
        constexpr address(const T from) noexcept : value(static_cast<std::uint64_t>(from)) {
        }

        constexpr address& operator=(const is_address_capable auto& from) noexcept {
            value = std::bit_cast<std::uint64_t>(from);
            return *this;
        }

        constexpr operator void*() const noexcept {
            return std::bit_cast<void*>(value);
        }

        explicit constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        template <is_address_capable T>
        explicit constexpr operator T() const noexcept {
            return std::bit_cast<T>(value);
        }

        explicit constexpr operator bool() const noexcept {
            return static_cast<bool>(value);
        }

        constexpr address operator~() const noexcept {
            return ~static_cast<std::uint64_t>(*this);
        }

        constexpr address& operator+=(const address& other) noexcept {
            value += other.value;
            return *this;
        }

        constexpr address& operator-=(const address& other) noexcept {
            value -= other.value;
            return *this;
        }

        constexpr address& operator<<=(const address& other) noexcept {
            value <<= other.value;
            return *this;
        }

        constexpr address& operator>>=(const address& other) noexcept {
            value >>= other.value;
            return *this;
        }

        constexpr address& operator&=(const address& other) noexcept {
            value &= other.value;
            return *this;
        }

        constexpr address& operator|=(const address& other) noexcept {
            value |= other.value;
            return *this;
        }

        constexpr address& operator^=(const address& val) noexcept {
            value ^= val.value;
            return *this;
        }

        constexpr address& operator++() noexcept {
            ++value;
            return *this;
        }

        constexpr address operator++(int) noexcept {
            const auto ret = *this;
            ++value;
            return ret;
        }

        constexpr address& operator--() noexcept {
            --value;
            return *this;
        }

        constexpr address operator--(int) noexcept {
            const auto ret = *this;
            --value;
            return ret;
        }

        friend constexpr address operator+(address lhs, address rhs) noexcept {
            return lhs += rhs;
        }

        friend constexpr address operator-(address lhs, address rhs) noexcept {
            return lhs -= rhs;
        }

        friend constexpr address operator<<(address lhs, address rhs) {
            return lhs <<= rhs;
        }

        friend constexpr address operator>>(address lhs, address rhs) {
            return lhs >>= rhs;
        }

        friend constexpr address operator&(address lhs, address rhs) {
            return lhs &= rhs;
        }

        friend constexpr address operator|(address lhs, address rhs) {
            return lhs |= rhs;
        }

        friend constexpr address operator^(address lhs, address rhs) {
            return lhs ^= rhs;
        }

        friend constexpr bool operator==(address lhs, address rhs) {
            return lhs.value == rhs.value;
        }

        friend constexpr bool operator==(address lhs, std::nullptr_t) {
            return lhs.value == 0;
        }

        friend constexpr bool operator!=(address lhs, address rhs) {
            return !(lhs == rhs);
        }

        friend constexpr auto operator<=>(address lhs, address rhs) {
            return lhs.value <=> rhs.value;
        }
    };

    struct page_entry_4kb {
        std::uint64_t value{};

        constexpr page_entry_4kb() = default;
        constexpr page_entry_4kb(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        constexpr bool present() const noexcept {
            return value & 1;
        }

        constexpr void present(const bool v) noexcept {
            value = (value & ~1ull) | static_cast<std::uint64_t>(v);
        }

        constexpr bool write() const noexcept {
            return (value >> 1) & 1;
        }

        constexpr void write(const bool v) noexcept {
            value = (value & ~(1ull << 1)) | (static_cast<std::uint64_t>(v) << 1);
        }

        constexpr bool user() const noexcept {
            return (value >> 2) & 1;
        }

        constexpr void user(const bool v) noexcept {
            value = (value & ~(1ull << 2)) | (static_cast<std::uint64_t>(v) << 2);
        }

        constexpr bool write_through() const noexcept {
            return (value >> 3) & 1;
        }

        constexpr void write_through(const bool v) noexcept {
            value = (value & ~(1ull << 3)) | (static_cast<std::uint64_t>(v) << 3);
        }

        constexpr bool cache_disable() const noexcept {
            return (value >> 4) & 1;
        }

        constexpr void cache_disable(const bool v) noexcept {
            value = (value & ~(1ull << 4)) | (static_cast<std::uint64_t>(v) << 4);
        }

        constexpr bool accessed() const noexcept {
            return (value >> 5) & 1;
        }

        constexpr void accessed(const bool v) noexcept {
            value = (value & ~(1ull << 5)) | (static_cast<std::uint64_t>(v) << 5);
        }

        constexpr bool dirty() const noexcept {
            return (value >> 6) & 1;
        }

        constexpr void dirty(const bool v) noexcept {
            value = (value & ~(1ull << 6)) | (static_cast<std::uint64_t>(v) << 6);
        }

        constexpr bool page_attribute_table() const noexcept {
            return (value >> 7) & 1;
        }

        constexpr void page_attribute_table(const bool v) noexcept {
            value = (value & ~(1ull << 7)) | (static_cast<std::uint64_t>(v) << 7);
        }

        constexpr bool global() const noexcept {
            return (value >> 8) & 1;
        }

        constexpr void global(const bool v) noexcept {
            value = (value & ~(1ull << 8)) | (static_cast<std::uint64_t>(v) << 8);
        }

        constexpr std::uint8_t ignored1() const noexcept {
            return (value >> 9) & 0x7;
        }

        constexpr void ignored1(const std::uint8_t v) noexcept {
            value = (value & ~(0x7ull << 9)) | ((v & 0x7ull) << 9);
        }

        constexpr std::uint64_t page_frame_number() const noexcept {
            return (value >> 12) & 0xFFFFFFFFFF;
        }

        constexpr void page_frame_number(const std::uint64_t v) noexcept {
            value = (value & ~(0xFFFFFFFFFFull << 12)) | ((v & 0xFFFFFFFFFFull) << 12);
        }

        constexpr std::uint8_t ignored2() const noexcept {
            return (value >> 52) & 0x7F;
        }

        constexpr void ignored2(const std::uint8_t v) noexcept {
            value = (value & ~(0x7Full << 52)) | ((v & 0x7Full) << 52);
        }

        constexpr std::uint8_t memory_protection_key() const noexcept {
            return (value >> 59) & 0xF;
        }

        constexpr void memory_protection_key(const std::uint8_t v) noexcept {
            value = (value & ~(0xFull << 59)) | ((v & 0xFull) << 59);
        }

        constexpr bool execute_disable() const noexcept {
            return (value >> 63) & 1;
        }

        constexpr void execute_disable(const bool v) noexcept {
            value = (value & ~(1ull << 63)) | (static_cast<std::uint64_t>(v) << 63);
        }
    };

    struct page_entry_2mb {
        std::uint64_t value{};

        constexpr page_entry_2mb() = default;
        constexpr page_entry_2mb(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        constexpr bool present() const noexcept {
            return value & 1;
        }

        constexpr void present(const bool v) noexcept {
            value = (value & ~1ull) | static_cast<std::uint64_t>(v);
        }

        constexpr bool write() const noexcept {
            return (value >> 1) & 1;
        }

        constexpr void write(const bool v) noexcept {
            value = (value & ~(1ull << 1)) | (static_cast<std::uint64_t>(v) << 1);
        }

        constexpr bool user() const noexcept {
            return (value >> 2) & 1;
        }

        constexpr void user(const bool v) noexcept {
            value = (value & ~(1ull << 2)) | (static_cast<std::uint64_t>(v) << 2);
        }

        constexpr bool write_through() const noexcept {
            return (value >> 3) & 1;
        }

        constexpr void write_through(const bool v) noexcept {
            value = (value & ~(1ull << 3)) | (static_cast<std::uint64_t>(v) << 3);
        }

        constexpr bool cache_disable() const noexcept {
            return (value >> 4) & 1;
        }

        constexpr void cache_disable(const bool v) noexcept {
            value = (value & ~(1ull << 4)) | (static_cast<std::uint64_t>(v) << 4);
        }

        constexpr bool accessed() const noexcept {
            return (value >> 5) & 1;
        }

        constexpr void accessed(const bool v) noexcept {
            value = (value & ~(1ull << 5)) | (static_cast<std::uint64_t>(v) << 5);
        }

        constexpr bool dirty() const noexcept {
            return (value >> 6) & 1;
        }

        constexpr void dirty(const bool v) noexcept {
            value = (value & ~(1ull << 6)) | (static_cast<std::uint64_t>(v) << 6);
        }

        constexpr bool page_size() const noexcept {
            return (value >> 7) & 1;
        }

        constexpr void page_size(const bool v) noexcept {
            value = (value & ~(1ull << 7)) | (static_cast<std::uint64_t>(v) << 7);
        }

        constexpr bool global() const noexcept {
            return (value >> 8) & 1;
        }

        constexpr void global(const bool v) noexcept {
            value = (value & ~(1ull << 8)) | (static_cast<std::uint64_t>(v) << 8);
        }

        constexpr std::uint8_t ignored1() const noexcept {
            return (value >> 9) & 0x7;
        }

        constexpr void ignored1(const std::uint8_t v) noexcept {
            value = (value & ~(0x7ull << 9)) | ((v & 0x7ull) << 9);
        }

        constexpr bool page_attribute_table() const noexcept {
            return (value >> 12) & 1;
        }

        constexpr void page_attribute_table(const bool v) noexcept {
            value = (value & ~(1ull << 12)) | (static_cast<std::uint64_t>(v) << 12);
        }

        constexpr std::uint32_t must_be_zero() const noexcept {
            return (value >> 13) & 0xFF;
        }

        constexpr void must_be_zero(const std::uint32_t v) noexcept {
            value = (value & ~(0xFFull << 13)) | ((v & 0xFFull) << 13);
        }

        constexpr std::uint64_t page_frame_number() const noexcept {
            return (value >> 21) & 0x7FFFFFFF;
        }

        constexpr void page_frame_number(const std::uint64_t v) noexcept {
            value = (value & ~(0x7FFFFFFFull << 21)) | ((v & 0x7FFFFFFFull) << 21);
        }

        constexpr std::uint8_t ignored2() const noexcept {
            return (value >> 52) & 0x7F;
        }

        constexpr void ignored2(const std::uint8_t v) noexcept {
            value = (value & ~(0x7Full << 52)) | ((v & 0x7Full) << 52);
        }

        constexpr std::uint8_t memory_protection_key() const noexcept {
            return (value >> 59) & 0xF;
        }

        constexpr void memory_protection_key(const std::uint8_t v) noexcept {
            value = (value & ~(0xFull << 59)) | ((v & 0xFull) << 59);
        }

        constexpr bool execute_disable() const noexcept {
            return (value >> 63) & 1;
        }

        constexpr void execute_disable(const bool v) noexcept {
            value = (value & ~(1ull << 63)) | (static_cast<std::uint64_t>(v) << 63);
        }
    };

    struct page_entry_1gb {
        std::uint64_t value{};

        constexpr page_entry_1gb() = default;
        constexpr page_entry_1gb(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        constexpr bool present() const noexcept {
            return value & 1;
        }

        constexpr void present(const bool v) noexcept {
            value = (value & ~1ull) | static_cast<std::uint64_t>(v);
        }

        constexpr bool write() const noexcept {
            return (value >> 1) & 1;
        }

        constexpr void write(const bool v) noexcept {
            value = (value & ~(1ull << 1)) | (static_cast<std::uint64_t>(v) << 1);
        }

        constexpr bool user() const noexcept {
            return (value >> 2) & 1;
        }

        constexpr void user(const bool v) noexcept {
            value = (value & ~(1ull << 2)) | (static_cast<std::uint64_t>(v) << 2);
        }

        constexpr bool write_through() const noexcept {
            return (value >> 3) & 1;
        }

        constexpr void write_through(const bool v) noexcept {
            value = (value & ~(1ull << 3)) | (static_cast<std::uint64_t>(v) << 3);
        }

        constexpr bool cache_disable() const noexcept {
            return (value >> 4) & 1;
        }

        constexpr void cache_disable(const bool v) noexcept {
            value = (value & ~(1ull << 4)) | (static_cast<std::uint64_t>(v) << 4);
        }

        constexpr bool accessed() const noexcept {
            return (value >> 5) & 1;
        }

        constexpr void accessed(const bool v) noexcept {
            value = (value & ~(1ull << 5)) | (static_cast<std::uint64_t>(v) << 5);
        }

        constexpr bool dirty() const noexcept {
            return (value >> 6) & 1;
        }

        constexpr void dirty(const bool v) noexcept {
            value = (value & ~(1ull << 6)) | (static_cast<std::uint64_t>(v) << 6);
        }

        constexpr bool page_size() const noexcept {
            return (value >> 7) & 1;
        }

        constexpr void page_size(const bool v) noexcept {
            value = (value & ~(1ull << 7)) | (static_cast<std::uint64_t>(v) << 7);
        }

        constexpr bool global() const noexcept {
            return (value >> 8) & 1;
        }

        constexpr void global(const bool v) noexcept {
            value = (value & ~(1ull << 8)) | (static_cast<std::uint64_t>(v) << 8);
        }

        constexpr std::uint8_t ignored1() const noexcept {
            return (value >> 9) & 0x7;
        }

        constexpr void ignored1(const std::uint8_t v) noexcept {
            value = (value & ~(0x7ull << 9)) | ((v & 0x7ull) << 9);
        }

        constexpr bool page_attribute_table() const noexcept {
            return (value >> 12) & 1;
        }

        constexpr void page_attribute_table(const bool v) noexcept {
            value = (value & ~(1ull << 12)) | (static_cast<std::uint64_t>(v) << 12);
        }

        constexpr std::uint32_t must_be_zero() const noexcept {
            return (value >> 13) & 0x1FFFF;
        }

        constexpr void must_be_zero(const std::uint32_t v) noexcept {
            value = (value & ~(0x1FFFFull << 13)) | ((v & 0x1FFFFull) << 13);
        }

        constexpr std::uint64_t page_frame_number() const noexcept {
            return (value >> 30) & 0x3FFFFF;
        }

        constexpr void page_frame_number(const std::uint64_t v) noexcept {
            value = (value & ~(0x3FFFFFull << 30)) | ((v & 0x3FFFFFull) << 30);
        }

        constexpr std::uint8_t ignored2() const noexcept {
            return (value >> 52) & 0x7F;
        }

        constexpr void ignored2(const std::uint8_t v) noexcept {
            value = (value & ~(0x7Full << 52)) | ((v & 0x7Full) << 52);
        }

        constexpr std::uint8_t memory_protection_key() const noexcept {
            return (value >> 59) & 0xF;
        }

        constexpr void memory_protection_key(const std::uint8_t v) noexcept {
            value = (value & ~(0xFull << 59)) | ((v & 0xFull) << 59);
        }

        constexpr bool execute_disable() const noexcept {
            return (value >> 63) & 1;
        }

        constexpr void execute_disable(const bool v) noexcept {
            value = (value & ~(1ull << 63)) | (static_cast<std::uint64_t>(v) << 63);
        }
    };

    using pml4e = page_entry_4kb;
    using pdpe = page_entry_4kb;
    using pde = page_entry_4kb;
    using pte = page_entry_4kb;

    using pdpe_1gb = page_entry_1gb;
    using pde_2mb = page_entry_2mb;
} // namespace arch
