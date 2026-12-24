#pragma once

#include <cstdint>

namespace arch {
    struct cr0 {
        std::uint64_t value{};

        constexpr cr0() = default;
        constexpr cr0(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        constexpr bool protection() const noexcept {
            return value & 1;
        }

        constexpr void protection(const bool v) noexcept {
            value = (value & ~1ull) | static_cast<std::uint64_t>(v);
        }

        constexpr bool monitor_coprocessor() const noexcept {
            return (value >> 1) & 1;
        }

        constexpr void monitor_coprocessor(const bool v) noexcept {
            value = (value & ~(1ull << 1)) | (static_cast<std::uint64_t>(v) << 1);
        }

        constexpr bool emulate_fpu() const noexcept {
            return (value >> 2) & 1;
        }

        constexpr void emulate_fpu(const bool v) noexcept {
            value = (value & ~(1ull << 2)) | (static_cast<std::uint64_t>(v) << 2);
        }

        constexpr bool task_switched() const noexcept {
            return (value >> 3) & 1;
        }

        constexpr void task_switched(const bool v) noexcept {
            value = (value & ~(1ull << 3)) | (static_cast<std::uint64_t>(v) << 3);
        }

        constexpr bool extension_type() const noexcept {
            return (value >> 4) & 1;
        }

        constexpr void extension_type(const bool v) noexcept {
            value = (value & ~(1ull << 4)) | (static_cast<std::uint64_t>(v) << 4);
        }

        constexpr bool numeric_error() const noexcept {
            return (value >> 5) & 1;
        }

        constexpr void numeric_error(const bool v) noexcept {
            value = (value & ~(1ull << 5)) | (static_cast<std::uint64_t>(v) << 5);
        }

        constexpr std::uint16_t reserved1() const noexcept {
            return (value >> 6) & 0x3FF;
        }

        constexpr void reserved1(const std::uint16_t v) noexcept {
            value = (value & ~(0x3FFull << 6)) | ((v & 0x3FFull) << 6);
        }

        constexpr bool write_protect() const noexcept {
            return (value >> 16) & 1;
        }

        constexpr void write_protect(const bool v) noexcept {
            value = (value & ~(1ull << 16)) | (static_cast<std::uint64_t>(v) << 16);
        }

        constexpr bool reserved2() const noexcept {
            return (value >> 17) & 1;
        }

        constexpr void reserved2(const bool v) noexcept {
            value = (value & ~(1ull << 17)) | (static_cast<std::uint64_t>(v) << 17);
        }

        constexpr bool alignment_mask() const noexcept {
            return (value >> 18) & 1;
        }

        constexpr void alignment_mask(const bool v) noexcept {
            value = (value & ~(1ull << 18)) | (static_cast<std::uint64_t>(v) << 18);
        }

        constexpr std::uint16_t reserved3() const noexcept {
            return (value >> 19) & 0x3FF;
        }

        constexpr void reserved3(const std::uint16_t v) noexcept {
            value = (value & ~(0x3FFull << 19)) | ((v & 0x3FFull) << 19);
        }

        constexpr bool not_write_through() const noexcept {
            return (value >> 29) & 1;
        }

        constexpr void not_write_through(const bool v) noexcept {
            value = (value & ~(1ull << 29)) | (static_cast<std::uint64_t>(v) << 29);
        }

        constexpr bool cache_disable() const noexcept {
            return (value >> 30) & 1;
        }

        constexpr void cache_disable(const bool v) noexcept {
            value = (value & ~(1ull << 30)) | (static_cast<std::uint64_t>(v) << 30);
        }

        constexpr bool paging() const noexcept {
            return (value >> 31) & 1;
        }

        constexpr void paging(const bool v) noexcept {
            value = (value & ~(1ull << 31)) | (static_cast<std::uint64_t>(v) << 31);
        }

        constexpr std::uint32_t reserved4() const noexcept {
            return (value >> 32) & 0xFFFFFFFF;
        }

        constexpr void reserved4(const std::uint32_t v) noexcept {
            value = (value & ~(0xFFFFFFFFull << 32)) | ((v & 0xFFFFFFFFull) << 32);
        }
    };

    struct cr2 {
        std::uint64_t value{};

        constexpr cr2() = default;
        constexpr cr2(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        constexpr std::uint64_t page_fault_linear_address() const noexcept {
            return value;
        }

        constexpr void page_fault_linear_address(const std::uint64_t v) noexcept {
            value = v;
        }
    };

    struct cr3 {
        std::uint64_t value{};

        constexpr cr3() = default;
        constexpr cr3(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        constexpr std::uint8_t reserved1() const noexcept {
            return value & 0x7;
        }

        constexpr void reserved1(const std::uint8_t v) noexcept {
            value = (value & ~0x7ull) | (v & 0x7ull);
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

        constexpr std::uint8_t reserved2() const noexcept {
            return (value >> 5) & 0x7F;
        }

        constexpr void reserved2(const std::uint8_t v) noexcept {
            value = (value & ~(0x7Full << 5)) | ((v & 0x7Full) << 5);
        }

        constexpr std::uint64_t pml4_frame_number() const noexcept {
            return (value >> 12) & 0xFFFFFFFFFF;
        }

        constexpr void pml4_frame_number(const std::uint64_t v) noexcept {
            value = (value & ~(0xFFFFFFFFFFull << 12)) | ((v & 0xFFFFFFFFFFull) << 12);
        }

        constexpr std::uint16_t reserved3() const noexcept {
            return (value >> 52) & 0xFFF;
        }

        constexpr void reserved3(const std::uint16_t v) noexcept {
            value = (value & ~(0xFFFull << 52)) | ((v & 0xFFFull) << 52);
        }
    };

    struct cr4 {
        std::uint64_t value{};

        constexpr cr4() = default;
        constexpr cr4(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        constexpr bool virtual_8086_mode_extensions() const noexcept {
            return value & 1;
        }

        constexpr void virtual_8086_mode_extensions(const bool v) noexcept {
            value = (value & ~1ull) | static_cast<std::uint64_t>(v);
        }

        constexpr bool protected_mode_virtual_interrupts() const noexcept {
            return (value >> 1) & 1;
        }

        constexpr void protected_mode_virtual_interrupts(const bool v) noexcept {
            value = (value & ~(1ull << 1)) | (static_cast<std::uint64_t>(v) << 1);
        }

        constexpr bool time_stamp_disable() const noexcept {
            return (value >> 2) & 1;
        }

        constexpr void time_stamp_disable(const bool v) noexcept {
            value = (value & ~(1ull << 2)) | (static_cast<std::uint64_t>(v) << 2);
        }

        constexpr bool debugging_extensions() const noexcept {
            return (value >> 3) & 1;
        }

        constexpr void debugging_extensions(const bool v) noexcept {
            value = (value & ~(1ull << 3)) | (static_cast<std::uint64_t>(v) << 3);
        }

        constexpr bool page_size_extensions() const noexcept {
            return (value >> 4) & 1;
        }

        constexpr void page_size_extensions(const bool v) noexcept {
            value = (value & ~(1ull << 4)) | (static_cast<std::uint64_t>(v) << 4);
        }

        constexpr bool physical_address_extensions() const noexcept {
            return (value >> 5) & 1;
        }

        constexpr void physical_address_extensions(const bool v) noexcept {
            value = (value & ~(1ull << 5)) | (static_cast<std::uint64_t>(v) << 5);
        }

        constexpr bool machine_check() const noexcept {
            return (value >> 6) & 1;
        }

        constexpr void machine_check(const bool v) noexcept {
            value = (value & ~(1ull << 6)) | (static_cast<std::uint64_t>(v) << 6);
        }

        constexpr bool page_global() const noexcept {
            return (value >> 7) & 1;
        }

        constexpr void page_global(const bool v) noexcept {
            value = (value & ~(1ull << 7)) | (static_cast<std::uint64_t>(v) << 7);
        }

        constexpr bool performance_monitoring_counter() const noexcept {
            return (value >> 8) & 1;
        }

        constexpr void performance_monitoring_counter(const bool v) noexcept {
            value = (value & ~(1ull << 8)) | (static_cast<std::uint64_t>(v) << 8);
        }

        constexpr bool os_fxsave_fxrstor() const noexcept {
            return (value >> 9) & 1;
        }

        constexpr void os_fxsave_fxrstor(const bool v) noexcept {
            value = (value & ~(1ull << 9)) | (static_cast<std::uint64_t>(v) << 9);
        }

        constexpr bool os_xmm_exception() const noexcept {
            return (value >> 10) & 1;
        }

        constexpr void os_xmm_exception(const bool v) noexcept {
            value = (value & ~(1ull << 10)) | (static_cast<std::uint64_t>(v) << 10);
        }

        constexpr bool usermode_instruction_prevention() const noexcept {
            return (value >> 11) & 1;
        }

        constexpr void usermode_instruction_prevention(const bool v) noexcept {
            value = (value & ~(1ull << 11)) | (static_cast<std::uint64_t>(v) << 11);
        }

        constexpr bool linear_address_57bits() const noexcept {
            return (value >> 12) & 1;
        }

        constexpr void linear_address_57bits(const bool v) noexcept {
            value = (value & ~(1ull << 12)) | (static_cast<std::uint64_t>(v) << 12);
        }

        constexpr bool virtual_machine_extensions() const noexcept {
            return (value >> 13) & 1;
        }

        constexpr void virtual_machine_extensions(const bool v) noexcept {
            value = (value & ~(1ull << 13)) | (static_cast<std::uint64_t>(v) << 13);
        }

        constexpr bool safer_mode_extensions() const noexcept {
            return (value >> 14) & 1;
        }

        constexpr void safer_mode_extensions(const bool v) noexcept {
            value = (value & ~(1ull << 14)) | (static_cast<std::uint64_t>(v) << 14);
        }

        constexpr bool reserved1() const noexcept {
            return (value >> 15) & 1;
        }

        constexpr void reserved1(const bool v) noexcept {
            value = (value & ~(1ull << 15)) | (static_cast<std::uint64_t>(v) << 15);
        }

        constexpr bool fs_gs_base() const noexcept {
            return (value >> 16) & 1;
        }

        constexpr void fs_gs_base(const bool v) noexcept {
            value = (value & ~(1ull << 16)) | (static_cast<std::uint64_t>(v) << 16);
        }

        constexpr bool process_context_identifier() const noexcept {
            return (value >> 17) & 1;
        }

        constexpr void process_context_identifier(const bool v) noexcept {
            value = (value & ~(1ull << 17)) | (static_cast<std::uint64_t>(v) << 17);
        }

        constexpr bool os_xsave() const noexcept {
            return (value >> 18) & 1;
        }

        constexpr void os_xsave(const bool v) noexcept {
            value = (value & ~(1ull << 18)) | (static_cast<std::uint64_t>(v) << 18);
        }

        constexpr bool keylocker() const noexcept {
            return (value >> 19) & 1;
        }

        constexpr void keylocker(const bool v) noexcept {
            value = (value & ~(1ull << 19)) | (static_cast<std::uint64_t>(v) << 19);
        }

        constexpr bool supervisor_execution_prevention() const noexcept {
            return (value >> 20) & 1;
        }

        constexpr void supervisor_execution_prevention(const bool v) noexcept {
            value = (value & ~(1ull << 20)) | (static_cast<std::uint64_t>(v) << 20);
        }

        constexpr bool supervisor_access_prevention() const noexcept {
            return (value >> 21) & 1;
        }

        constexpr void supervisor_access_prevention(const bool v) noexcept {
            value = (value & ~(1ull << 21)) | (static_cast<std::uint64_t>(v) << 21);
        }

        constexpr bool protection_key() const noexcept {
            return (value >> 22) & 1;
        }

        constexpr void protection_key(const bool v) noexcept {
            value = (value & ~(1ull << 22)) | (static_cast<std::uint64_t>(v) << 22);
        }

        constexpr bool control_flow_enforcement() const noexcept {
            return (value >> 23) & 1;
        }

        constexpr void control_flow_enforcement(const bool v) noexcept {
            value = (value & ~(1ull << 23)) | (static_cast<std::uint64_t>(v) << 23);
        }

        constexpr bool protection_key_for_supervisor() const noexcept {
            return (value >> 24) & 1;
        }

        constexpr void protection_key_for_supervisor(const bool v) noexcept {
            value = (value & ~(1ull << 24)) | (static_cast<std::uint64_t>(v) << 24);
        }

        constexpr std::uint64_t reserved3() const noexcept {
            return (value >> 25) & 0x7FFFFFFFFF;
        }

        constexpr void reserved3(const std::uint64_t v) noexcept {
            value = (value & ~(0x7FFFFFFFFFull << 25)) | ((v & 0x7FFFFFFFFFull) << 25);
        }
    };

    struct cr8 {
        std::uint64_t value{};

        constexpr cr8() = default;
        constexpr cr8(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        constexpr std::uint8_t task_priority() const noexcept {
            return value & 0xF;
        }

        constexpr void task_priority(const std::uint8_t v) noexcept {
            value = (value & ~0xFull) | (v & 0xFull);
        }

        constexpr std::uint64_t reserved() const noexcept {
            return (value >> 4) & 0xFFFFFFFFFFFFFFF;
        }

        constexpr void reserved(const std::uint64_t v) noexcept {
            value = (value & ~(0xFFFFFFFFFFFFFFFull << 4)) | ((v & 0xFFFFFFFFFFFFFFFull) << 4);
        }
    };

    enum class bp_type : std::uint8_t {
        execution = 0b00,
        write = 0b01,
        io = 0b10,
        read_write = 0b11
    };

    struct dr6 {
        std::uint64_t value{};

        constexpr dr6() = default;
        constexpr dr6(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        constexpr bool bp0_condition_detected() const noexcept {
            return value & 1;
        }

        constexpr void bp0_condition_detected(const bool v) noexcept {
            value = (value & ~1ull) | static_cast<std::uint64_t>(v);
        }

        constexpr bool bp1_condition_detected() const noexcept {
            return (value >> 1) & 1;
        }

        constexpr void bp1_condition_detected(const bool v) noexcept {
            value = (value & ~(1ull << 1)) | (static_cast<std::uint64_t>(v) << 1);
        }

        constexpr bool bp2_condition_detected() const noexcept {
            return (value >> 2) & 1;
        }

        constexpr void bp2_condition_detected(const bool v) noexcept {
            value = (value & ~(1ull << 2)) | (static_cast<std::uint64_t>(v) << 2);
        }

        constexpr bool bp3_condition_detected() const noexcept {
            return (value >> 3) & 1;
        }

        constexpr void bp3_condition_detected(const bool v) noexcept {
            value = (value & ~(1ull << 3)) | (static_cast<std::uint64_t>(v) << 3);
        }

        constexpr std::uint8_t reserved1() const noexcept {
            return (value >> 4) & 0x7F;
        }

        constexpr void reserved1(const std::uint8_t v) noexcept {
            value = (value & ~(0x7Full << 4)) | ((v & 0x7Full) << 4);
        }

        constexpr bool bus_lock_detected() const noexcept {
            return (value >> 11) & 1;
        }

        constexpr void bus_lock_detected(const bool v) noexcept {
            value = (value & ~(1ull << 11)) | (static_cast<std::uint64_t>(v) << 11);
        }

        constexpr bool reserved2() const noexcept {
            return (value >> 12) & 1;
        }

        constexpr void reserved2(const bool v) noexcept {
            value = (value & ~(1ull << 12)) | (static_cast<std::uint64_t>(v) << 12);
        }

        constexpr bool bp_debug_access_detected() const noexcept {
            return (value >> 13) & 1;
        }

        constexpr void bp_debug_access_detected(const bool v) noexcept {
            value = (value & ~(1ull << 13)) | (static_cast<std::uint64_t>(v) << 13);
        }

        constexpr bool bp_single_step() const noexcept {
            return (value >> 14) & 1;
        }

        constexpr void bp_single_step(const bool v) noexcept {
            value = (value & ~(1ull << 14)) | (static_cast<std::uint64_t>(v) << 14);
        }

        constexpr bool bp_task_switch() const noexcept {
            return (value >> 15) & 1;
        }

        constexpr void bp_task_switch(const bool v) noexcept {
            value = (value & ~(1ull << 15)) | (static_cast<std::uint64_t>(v) << 15);
        }

        constexpr bool restricted_transactional_memory() const noexcept {
            return (value >> 16) & 1;
        }

        constexpr void restricted_transactional_memory(const bool v) noexcept {
            value = (value & ~(1ull << 16)) | (static_cast<std::uint64_t>(v) << 16);
        }

        constexpr std::uint16_t reserved3() const noexcept {
            return (value >> 17) & 0x7FFF;
        }

        constexpr void reserved3(const std::uint16_t v) noexcept {
            value = (value & ~(0x7FFFull << 17)) | ((v & 0x7FFFull) << 17);
        }

        constexpr std::uint32_t reserved4() const noexcept {
            return (value >> 32) & 0xFFFFFFFF;
        }

        constexpr void reserved4(const std::uint32_t v) noexcept {
            value = (value & ~(0xFFFFFFFFull << 32)) | ((v & 0xFFFFFFFFull) << 32);
        }
    };

    struct dr7 {
        std::uint64_t value{};

        constexpr dr7() = default;
        constexpr dr7(const std::uint64_t from) noexcept : value(from) {
        }

        constexpr operator std::uint64_t() const noexcept {
            return value;
        }

        constexpr bool local_bp0() const noexcept {
            return value & 1;
        }

        constexpr void local_bp0(const bool v) noexcept {
            value = (value & ~1ull) | static_cast<std::uint64_t>(v);
        }

        constexpr bool global_bp0() const noexcept {
            return (value >> 1) & 1;
        }

        constexpr void global_bp0(const bool v) noexcept {
            value = (value & ~(1ull << 1)) | (static_cast<std::uint64_t>(v) << 1);
        }

        constexpr bool local_bp1() const noexcept {
            return (value >> 2) & 1;
        }

        constexpr void local_bp1(const bool v) noexcept {
            value = (value & ~(1ull << 2)) | (static_cast<std::uint64_t>(v) << 2);
        }

        constexpr bool global_bp1() const noexcept {
            return (value >> 3) & 1;
        }

        constexpr void global_bp1(const bool v) noexcept {
            value = (value & ~(1ull << 3)) | (static_cast<std::uint64_t>(v) << 3);
        }

        constexpr bool local_bp2() const noexcept {
            return (value >> 4) & 1;
        }

        constexpr void local_bp2(const bool v) noexcept {
            value = (value & ~(1ull << 4)) | (static_cast<std::uint64_t>(v) << 4);
        }

        constexpr bool global_bp2() const noexcept {
            return (value >> 5) & 1;
        }

        constexpr void global_bp2(const bool v) noexcept {
            value = (value & ~(1ull << 5)) | (static_cast<std::uint64_t>(v) << 5);
        }

        constexpr bool local_bp3() const noexcept {
            return (value >> 6) & 1;
        }

        constexpr void local_bp3(const bool v) noexcept {
            value = (value & ~(1ull << 6)) | (static_cast<std::uint64_t>(v) << 6);
        }

        constexpr bool global_bp3() const noexcept {
            return (value >> 7) & 1;
        }

        constexpr void global_bp3(const bool v) noexcept {
            value = (value & ~(1ull << 7)) | (static_cast<std::uint64_t>(v) << 7);
        }

        constexpr bool local_bp() const noexcept {
            return (value >> 8) & 1;
        }

        constexpr void local_bp(const bool v) noexcept {
            value = (value & ~(1ull << 8)) | (static_cast<std::uint64_t>(v) << 8);
        }

        constexpr bool global_bp() const noexcept {
            return (value >> 9) & 1;
        }

        constexpr void global_bp(const bool v) noexcept {
            value = (value & ~(1ull << 9)) | (static_cast<std::uint64_t>(v) << 9);
        }

        constexpr bool reserved1() const noexcept {
            return (value >> 10) & 1;
        }

        constexpr void reserved1(const bool v) noexcept {
            value = (value & ~(1ull << 10)) | (static_cast<std::uint64_t>(v) << 10);
        }

        constexpr bool restricted_transactional_memory() const noexcept {
            return (value >> 11) & 1;
        }

        constexpr void restricted_transactional_memory(const bool v) noexcept {
            value = (value & ~(1ull << 11)) | (static_cast<std::uint64_t>(v) << 11);
        }

        constexpr bool reserved2() const noexcept {
            return (value >> 12) & 1;
        }

        constexpr void reserved2(const bool v) noexcept {
            value = (value & ~(1ull << 12)) | (static_cast<std::uint64_t>(v) << 12);
        }

        constexpr bool general_detect() const noexcept {
            return (value >> 13) & 1;
        }

        constexpr void general_detect(const bool v) noexcept {
            value = (value & ~(1ull << 13)) | (static_cast<std::uint64_t>(v) << 13);
        }

        constexpr std::uint8_t reserved3() const noexcept {
            return (value >> 14) & 0x3;
        }

        constexpr void reserved3(const std::uint8_t v) noexcept {
            value = (value & ~(0x3ull << 14)) | ((v & 0x3ull) << 14);
        }

        constexpr bp_type bp0_type() const noexcept {
            return static_cast<bp_type>((value >> 16) & 0x3);
        }

        constexpr void bp0_type(const bp_type v) noexcept {
            value = (value & ~(0x3ull << 16)) | ((static_cast<std::uint64_t>(v) & 0x3) << 16);
        }

        constexpr std::uint8_t bp0_length() const noexcept {
            return (value >> 18) & 0x3;
        }

        constexpr void bp0_length(const std::uint8_t v) noexcept {
            value = (value & ~(0x3ull << 18)) | ((v & 0x3ull) << 18);
        }

        constexpr bp_type bp1_type() const noexcept {
            return static_cast<bp_type>((value >> 20) & 0x3);
        }

        constexpr void bp1_type(const bp_type v) noexcept {
            value = (value & ~(0x3ull << 20)) | ((static_cast<std::uint64_t>(v) & 0x3) << 20);
        }

        constexpr std::uint8_t bp1_length() const noexcept {
            return (value >> 22) & 0x3;
        }

        constexpr void bp1_length(const std::uint8_t v) noexcept {
            value = (value & ~(0x3ull << 22)) | ((v & 0x3ull) << 22);
        }

        constexpr bp_type bp2_type() const noexcept {
            return static_cast<bp_type>((value >> 24) & 0x3);
        }

        constexpr void bp2_type(const bp_type v) noexcept {
            value = (value & ~(0x3ull << 24)) | ((static_cast<std::uint64_t>(v) & 0x3) << 24);
        }

        constexpr std::uint8_t bp2_length() const noexcept {
            return (value >> 26) & 0x3;
        }

        constexpr void bp2_length(const std::uint8_t v) noexcept {
            value = (value & ~(0x3ull << 26)) | ((v & 0x3ull) << 26);
        }

        constexpr bp_type bp3_type() const noexcept {
            return static_cast<bp_type>((value >> 28) & 0x3);
        }

        constexpr void bp3_type(const bp_type v) noexcept {
            value = (value & ~(0x3ull << 28)) | ((static_cast<std::uint64_t>(v) & 0x3) << 28);
        }

        constexpr std::uint8_t bp3_length() const noexcept {
            return (value >> 30) & 0x3;
        }

        constexpr void bp3_length(const std::uint8_t v) noexcept {
            value = (value & ~(0x3ull << 30)) | ((v & 0x3ull) << 30);
        }

        constexpr std::uint32_t reserved4() const noexcept {
            return (value >> 32) & 0xFFFFFFFF;
        }

        constexpr void reserved4(const std::uint32_t v) noexcept {
            value = (value & ~(0xFFFFFFFFull << 32)) | ((v & 0xFFFFFFFFull) << 32);
        }
    };

} // namespace arch
