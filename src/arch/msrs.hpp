#pragma once

#include <concepts>
#include <cstdint>

namespace arch {
    template <typename T>
    concept is_msr = requires(T msr) {
        { T::number } -> std::convertible_to<std::uint32_t>;
        { msr.value } -> std::same_as<std::uint64_t&>;
    };

    struct efer {
        std::uint64_t value{};

        constexpr efer() = default;
        constexpr efer(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        static constexpr std::uint32_t number = 0xC000'0080;

        constexpr bool syscall_extensions() const noexcept {
            return value & 1;
        }

        constexpr void syscall_extensions(const bool v) noexcept {
            value = (value & ~1ull) | static_cast<std::uint64_t>(v);
        }

        constexpr std::uint8_t reserved1() const noexcept {
            return (value >> 1) & 0x7F;
        }

        constexpr void reserved1(const std::uint8_t v) noexcept {
            value = (value & ~(0x7Full << 1)) | ((v & 0x7Full) << 1);
        }

        constexpr bool long_mode() const noexcept {
            return (value >> 8) & 1;
        }

        constexpr void long_mode(const bool v) noexcept {
            value = (value & ~(1ull << 8)) | (static_cast<std::uint64_t>(v) << 8);
        }

        constexpr bool reserved2() const noexcept {
            return (value >> 9) & 1;
        }

        constexpr void reserved2(const bool v) noexcept {
            value = (value & ~(1ull << 9)) | (static_cast<std::uint64_t>(v) << 9);
        }

        constexpr bool long_mode_active() const noexcept {
            return (value >> 10) & 1;
        }

        constexpr void long_mode_active(const bool v) noexcept {
            value = (value & ~(1ull << 10)) | (static_cast<std::uint64_t>(v) << 10);
        }

        constexpr bool no_execute() const noexcept {
            return (value >> 11) & 1;
        }

        constexpr void no_execute(const bool v) noexcept {
            value = (value & ~(1ull << 11)) | (static_cast<std::uint64_t>(v) << 11);
        }

        constexpr bool secure_virtual_machine() const noexcept {
            return (value >> 12) & 1;
        }

        constexpr void secure_virtual_machine(const bool v) noexcept {
            value = (value & ~(1ull << 12)) | (static_cast<std::uint64_t>(v) << 12);
        }

        constexpr bool long_mode_segment_limit() const noexcept {
            return (value >> 13) & 1;
        }

        constexpr void long_mode_segment_limit(const bool v) noexcept {
            value = (value & ~(1ull << 13)) | (static_cast<std::uint64_t>(v) << 13);
        }

        constexpr bool fast_fxsave_fxrstor() const noexcept {
            return (value >> 14) & 1;
        }

        constexpr void fast_fxsave_fxrstor(const bool v) noexcept {
            value = (value & ~(1ull << 14)) | (static_cast<std::uint64_t>(v) << 14);
        }

        constexpr bool translation_cache_extension() const noexcept {
            return (value >> 15) & 1;
        }

        constexpr void translation_cache_extension(const bool v) noexcept {
            value = (value & ~(1ull << 15)) | (static_cast<std::uint64_t>(v) << 15);
        }

        constexpr bool execute_only_pte_extension() const noexcept {
            return (value >> 16) & 1;
        }

        constexpr void execute_only_pte_extension(const bool v) noexcept {
            value = (value & ~(1ull << 16)) | (static_cast<std::uint64_t>(v) << 16);
        }

        constexpr bool mcommit() const noexcept {
            return (value >> 17) & 1;
        }

        constexpr void mcommit(const bool v) noexcept {
            value = (value & ~(1ull << 17)) | (static_cast<std::uint64_t>(v) << 17);
        }

        constexpr bool interruptible_wbinvd_wbnoinvd() const noexcept {
            return (value >> 18) & 1;
        }

        constexpr void interruptible_wbinvd_wbnoinvd(const bool v) noexcept {
            value = (value & ~(1ull << 18)) | (static_cast<std::uint64_t>(v) << 18);
        }

        constexpr bool reserved3() const noexcept {
            return (value >> 19) & 1;
        }

        constexpr void reserved3(const bool v) noexcept {
            value = (value & ~(1ull << 19)) | (static_cast<std::uint64_t>(v) << 19);
        }

        constexpr bool upper_address_ignore() const noexcept {
            return (value >> 20) & 1;
        }

        constexpr void upper_address_ignore(const bool v) noexcept {
            value = (value & ~(1ull << 20)) | (static_cast<std::uint64_t>(v) << 20);
        }

        constexpr bool auto_ibrs() const noexcept {
            return (value >> 21) & 1;
        }

        constexpr void auto_ibrs(const bool v) noexcept {
            value = (value & ~(1ull << 21)) | (static_cast<std::uint64_t>(v) << 21);
        }

        constexpr std::uint64_t reserved4() const noexcept {
            return (value >> 22) & 0x3FFFFFFFFFF;
        }

        constexpr void reserved4(const std::uint64_t v) noexcept {
            value = (value & ~(0x3FFFFFFFFFFull << 22)) | ((v & 0x3FFFFFFFFFFull) << 22);
        }
    };

    // virtual machine host save physical address as per the AMD manual
    struct vmhs_pa {
        std::uint64_t value{};

        constexpr vmhs_pa() = default;
        constexpr vmhs_pa(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        static constexpr std::uint32_t number = 0xC001'0117;
    };

    struct lstar {
        std::uint64_t value{};

        constexpr lstar() = default;
        constexpr lstar(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        static constexpr std::uint32_t number = 0xC000'0082;
    };

    struct cstar {
        std::uint64_t value{};

        constexpr cstar() = default;
        constexpr cstar(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        static constexpr std::uint32_t number = 0xC000'0083;
    };

    struct syscall_flag_mask {
        std::uint64_t value{};

        constexpr syscall_flag_mask() = default;
        constexpr syscall_flag_mask(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        static constexpr std::uint32_t number = 0xC000'0084;
    };

    // max performance
    struct mperf {
        std::uint64_t value{};

        constexpr mperf() = default;
        constexpr mperf(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        static constexpr std::uint32_t number = 0xC000'00E7;

        constexpr std::uint64_t max_core_clocks_counter() const noexcept {
            return value;
        }

        constexpr void max_core_clocks_counter(const std::uint64_t v) noexcept {
            value = v;
        }
    };

    // actual performance
    struct aperf {
        std::uint64_t value{};

        constexpr aperf() = default;
        constexpr aperf(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        static constexpr std::uint32_t number = 0xC000'00E8;

        constexpr std::uint64_t actual_core_clocks_counter() const noexcept {
            return value;
        }

        constexpr void actual_core_clocks_counter(const std::uint64_t v) noexcept {
            value = v;
        }
    };

    // instructions retired
    struct irperf {
        std::uint64_t value{};

        constexpr irperf() = default;
        constexpr irperf(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        static constexpr std::uint32_t number = 0xC000'00E9;

        constexpr std::uint64_t instructions_retired_counter() const noexcept {
            return value & 0xFFFFFFFFFFFF;
        }

        constexpr void instructions_retired_counter(const std::uint64_t v) noexcept {
            value = (value & ~0xFFFFFFFFFFFFull) | (v & 0xFFFFFFFFFFFFull);
        }

        constexpr std::uint16_t reserved() const noexcept {
            return (value >> 48) & 0xFFFF;
        }

        constexpr void reserved(const std::uint16_t v) noexcept {
            value = (value & ~(0xFFFFull << 48)) | ((v & 0xFFFFull) << 48);
        }
    };

    struct fs_base {
        std::uint64_t value{};

        constexpr fs_base() = default;
        constexpr fs_base(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        static constexpr std::uint32_t number = 0xC000'0100;
    };

    struct gs_base {
        std::uint64_t value{};

        constexpr gs_base() = default;
        constexpr gs_base(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        static constexpr std::uint32_t number = 0xC000'0101;
    };

    struct kernel_gs_base {
        std::uint64_t value{};

        constexpr kernel_gs_base() = default;
        constexpr kernel_gs_base(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        static constexpr std::uint32_t number = 0xC000'0102;
    };

    struct auxiliary_tsc {
        std::uint64_t value{};

        constexpr auxiliary_tsc() = default;
        constexpr auxiliary_tsc(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        static constexpr std::uint32_t number = 0xC000'0103;

        constexpr std::uint32_t auxiliary_tsc_data() const noexcept {
            return value & 0xFFFFFFFF;
        }

        constexpr void auxiliary_tsc_data(const std::uint32_t v) noexcept {
            value = (value & ~0xFFFFFFFFull) | (v & 0xFFFFFFFFull);
        }

        constexpr std::uint32_t reserved() const noexcept {
            return (value >> 32) & 0xFFFFFFFF;
        }

        constexpr void reserved(const std::uint32_t v) noexcept {
            value = (value & ~(0xFFFFFFFFull << 32)) | ((v & 0xFFFFFFFFull) << 32);
        }
    };
} // namespace arch
