#pragma once

#include "memory.hpp"

#include <cstddef>
#include <cstdint>
#include <iterator>

namespace arch {
    template <typename T>
    struct descriptor_table_first {
        std::uint16_t limit{};
        __attribute__((packed)) address base{};

        static constexpr std::size_t descriptor_size = sizeof(T); // long mode focused

        struct iterator {
            using iterator_category = std::forward_iterator_tag;
            using value_type = T;
            using difference_type = std::ptrdiff_t;
            using pointer = T*;
            using reference = T&;

            T* current;
            std::size_t index = 0;

            iterator(T* base, std::size_t idx) : current(base + idx), index(idx) {
            }

            T& operator*() const {
                return *current;
            }

            iterator& operator++() {
                ++index;
                ++current;
                return *this;
            }

            iterator operator++(int) {
                iterator temp = *this;
                ++(*this);
                return temp;
            }

            bool operator==(const iterator& other) const {
                return current == other.current;
            }
        };

        std::size_t size() const {
            return (limit + 1) / descriptor_size;
        }

        iterator begin() const {
            return iterator(static_cast<T*>(base), 0);
        }

        iterator end() const {
            return iterator(static_cast<T*>(base), size());
        }
    } __attribute__((packed));

    static_assert(sizeof(descriptor_table_first<address>) == 10, "arch::descriptor_table_first size is incorrect");
    // using global_descriptor_table = descriptor_table_first</*segment descriptors*/>
    using global_descriptor_table = descriptor_table_first<address>;
    using interrupt_descriptor_table = descriptor_table_first<struct interrupt_descriptor>;

    struct interrupt_descriptor {
    private:
        std::uint64_t low{};
        std::uint64_t high{};

    public:
        constexpr std::uint16_t offset_low16() const noexcept {
            return low & 0xFFFF;
        }

        constexpr void offset_low16(const std::uint16_t v) noexcept {
            low = (low & ~0xFFFFull) | (v & 0xFFFFull);
        }

        constexpr std::uint16_t selector() const noexcept {
            return (low >> 16) & 0xFFFF;
        }

        constexpr void selector(const std::uint16_t v) noexcept {
            low = (low & ~(0xFFFFull << 16)) | ((v & 0xFFFFull) << 16);
        }

        constexpr std::uint8_t interrupt_stack_table_index() const noexcept {
            return (low >> 32) & 0x7;
        }

        constexpr void interrupt_stack_table_index(const std::uint8_t v) noexcept {
            low = (low & ~(0x7ull << 32)) | ((v & 0x7ull) << 32);
        }

        constexpr std::uint8_t reserved1() const noexcept {
            return (low >> 35) & 0x1F;
        }

        constexpr void reserved1(const std::uint8_t v) noexcept {
            low = (low & ~(0x1Full << 35)) | ((v & 0x1Full) << 35);
        }

        constexpr std::uint8_t type() const noexcept {
            return (low >> 40) & 0xF;
        }

        constexpr void type(const std::uint8_t v) noexcept {
            low = (low & ~(0xFull << 40)) | ((v & 0xFull) << 40);
        }

        constexpr bool must_be_zero() const noexcept {
            return (low >> 44) & 1;
        }

        constexpr void must_be_zero(const bool v) noexcept {
            low = (low & ~(1ull << 44)) | (static_cast<std::uint64_t>(v) << 44);
        }

        constexpr std::uint8_t descriptor_privilege_level() const noexcept {
            return (low >> 45) & 0x3;
        }

        constexpr void descriptor_privilege_level(const std::uint8_t v) noexcept {
            low = (low & ~(0x3ull << 45)) | ((v & 0x3ull) << 45);
        }

        constexpr bool present() const noexcept {
            return (low >> 47) & 1;
        }

        constexpr void present(const bool v) noexcept {
            low = (low & ~(1ull << 47)) | (static_cast<std::uint64_t>(v) << 47);
        }

        constexpr std::uint16_t offset_mid16() const noexcept {
            return (low >> 48) & 0xFFFF;
        }

        constexpr void offset_mid16(const std::uint16_t v) noexcept {
            low = (low & ~(0xFFFFull << 48)) | ((v & 0xFFFFull) << 48);
        }

        constexpr std::uint32_t offset_high32() const noexcept {
            return high & 0xFFFFFFFF;
        }

        constexpr void offset_high32(const std::uint32_t v) noexcept {
            high = (high & ~0xFFFFFFFFull) | (v & 0xFFFFFFFFull);
        }

        constexpr std::uint32_t reserved2() const noexcept {
            return (high >> 32) & 0xFFFFFFFF;
        }

        constexpr void reserved2(const std::uint32_t v) noexcept {
            high = (high & ~(0xFFFFFFFFull << 32)) | ((v & 0xFFFFFFFFull) << 32);
        }

        constexpr address get_handler() const noexcept {
            return (high << 32) | ((low >> 32) & 0xFFFF0000) | (low & 0xFFFF);
        }

        constexpr void set_handler(const address handler) noexcept {
            const auto handler_u64 = static_cast<std::uint64_t>(handler);
            low = (low & 0x0000FFFFFFFF0000) | ((handler_u64 & 0xFFFF0000) << 32) | (handler_u64 & 0xFFFF);
            high = (high & 0xFFFFFFFF00000000) | (handler_u64 >> 32);
        }
    };

    enum class exception_vector {
        divide_error = 0,
        debug = 1,
        nmi = 2,
        breakpoint = 3,
        overflow = 4,
        bound_range_exceeded = 5,
        invalid_opcode = 6,
        device_not_available = 7,
        double_fault = 8,
        coprocessor_segment_overrun = 9,
        invalid_tss = 10,
        segment_not_present = 11,
        stack_segment_fault = 12,
        general_protection = 13,
        page_fault = 14,
        x87_floating_point_error = 16,
        alignment_check = 17,
        machine_check = 18,
        simd_floating_point_error = 19,
        virtualization_exception = 20,
        control_protection = 21,
        hypervisor_injection_exception = 28,
        vmm_communication_exception = 29,
        security_exception = 30
    };

    constexpr bool exception_pushes_error_code(const exception_vector v) {
        switch (v) {
            using enum exception_vector;

            case double_fault:
            case invalid_tss:
            case segment_not_present:
            case stack_segment_fault:
            case general_protection:
            case page_fault:
            case alignment_check:
            case control_protection:
            case vmm_communication_exception:
            case security_exception:
                return true;

            default:
                return false;
        }
    }
} // namespace arch
