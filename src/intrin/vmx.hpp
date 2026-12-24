#pragma once

#include <cstdint>

namespace intrin::vmx {
    enum class result : std::uint8_t {
        success = 0,
        fail_valid = 1,
        fail_invalid = 2
    };

    enum class invept_type : std::uint64_t {
        single_context = 1,
        all_contexts = 2
    };

    enum class invvpid_type : std::uint64_t {
        individual_address = 0,
        single_context = 1,
        all_contexts = 2,
        single_context_retaining_globals = 3
    };

    struct invept_descriptor {
        std::uint64_t ept_pointer;
        std::uint64_t reserved;
    };

    struct invvpid_descriptor {
        std::uint64_t vpid;
        std::uint64_t linear_address;
    };

    [[gnu::always_inline]] constexpr result make_result(const bool carry, const bool zero) noexcept {
        return carry ? result::fail_invalid : zero ? result::fail_valid : result::success;
    }

    [[gnu::always_inline]] inline result vmxon(const std::uint64_t region_physical_address) noexcept {
        bool carry, zero;
        asm volatile("vmxon %[region]"
                     : "=@ccc"(carry), "=@ccz"(zero)
                     : [region] "m"(region_physical_address)
                     : "memory");
        return make_result(carry, zero);
    }

    [[gnu::always_inline]] inline result vmxoff() noexcept {
        bool carry, zero;
        asm volatile("vmxoff" : "=@ccc"(carry), "=@ccz"(zero) : : "memory");
        return make_result(carry, zero);
    }

    [[gnu::always_inline]] inline result vmclear(const std::uint64_t vmcs_physical_address) noexcept {
        bool carry, zero;
        asm volatile("vmclear %[vmcs]"
                     : "=@ccc"(carry), "=@ccz"(zero)
                     : [vmcs] "m"(vmcs_physical_address)
                     : "memory");
        return make_result(carry, zero);
    }

    [[gnu::always_inline]] inline result vmptrld(const std::uint64_t vmcs_physical_address) noexcept {
        bool carry, zero;
        asm volatile("vmptrld %[vmcs]"
                     : "=@ccc"(carry), "=@ccz"(zero)
                     : [vmcs] "m"(vmcs_physical_address)
                     : "memory");
        return make_result(carry, zero);
    }

    [[gnu::always_inline]] inline std::uint64_t vmptrst() noexcept {
        std::uint64_t vmcs_physical_address;
        asm volatile("vmptrst %[vmcs]" : [vmcs] "=m"(vmcs_physical_address) : : "cc", "memory");
        return vmcs_physical_address;
    }

    [[gnu::always_inline]] inline result vmread(const std::uint64_t field, std::uint64_t& value) noexcept {
        bool carry, zero;
        asm volatile("vmread %[field], %[value]"
                     : [value] "+r"(value), "=@ccc"(carry), "=@ccz"(zero)
                     : [field] "r"(field)
                     : "memory");
        return make_result(carry, zero);
    }

    [[gnu::always_inline]] inline result vmwrite(const std::uint64_t field, const std::uint64_t value) noexcept {
        bool carry, zero;
        asm volatile("vmwrite %[value], %[field]"
                     : "=@ccc"(carry), "=@ccz"(zero)
                     : [field] "r"(field), [value] "r"(value)
                     : "memory");
        return make_result(carry, zero);
    }

    [[gnu::always_inline]] inline result vmlaunch() noexcept {
        bool carry, zero;
        asm volatile("vmlaunch" : "=@ccc"(carry), "=@ccz"(zero) : : "memory");
        return make_result(carry, zero);
    }

    [[gnu::always_inline]] inline result vmresume() noexcept {
        bool carry, zero;
        asm volatile("vmresume" : "=@ccc"(carry), "=@ccz"(zero) : : "memory");
        return make_result(carry, zero);
    }

    [[gnu::always_inline]] inline result invept(const invept_type type, const invept_descriptor& descriptor) noexcept {
        bool carry, zero;
        asm volatile("invept %[descriptor], %[type]"
                     : "=@ccc"(carry), "=@ccz"(zero)
                     : [descriptor] "m"(descriptor), [type] "r"(static_cast<std::uint64_t>(type))
                     : "memory");
        return make_result(carry, zero);
    }

    [[gnu::always_inline]] inline result invvpid(const invvpid_type type, const invvpid_descriptor& descriptor) noexcept {
        bool carry, zero;
        asm volatile("invvpid %[descriptor], %[type]"
                     : "=@ccc"(carry), "=@ccz"(zero)
                     : [descriptor] "m"(descriptor), [type] "r"(static_cast<std::uint64_t>(type))
                     : "memory");
        return make_result(carry, zero);
    }

    [[gnu::always_inline]] inline void vmfunc(const std::uint32_t function, const std::uint32_t index) noexcept {
        asm volatile("vmfunc" : : "a"(function), "c"(index) : "cc", "memory");
    }

    [[gnu::always_inline]] inline std::uint64_t vmcall(
            std::uint64_t arg1, std::uint64_t arg2 = 0, const std::uint64_t arg3 = 0, const std::uint64_t arg4 = 0
    ) noexcept {
        std::uint64_t result;
        register std::uint64_t r8 asm("r8") = arg3;
        register std::uint64_t r9 asm("r9") = arg4;
        asm volatile("vmcall"
                     : "=a"(result), "+c"(arg1), "+d"(arg2), "+r"(r8), "+r"(r9)
                     :
                     : "r10", "r11", "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "cc", "memory");
        return result;
    }
} // namespace intrin::vmx
