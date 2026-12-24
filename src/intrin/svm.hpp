#pragma once

#include "../arch/memory.hpp"

#include <cstddef>
#include <cstdint>

namespace intrin::svm {
    struct guest_registers {
        std::uint64_t rbx;
        std::uint64_t rcx;
        std::uint64_t rdx;
        std::uint64_t rsi;
        std::uint64_t rdi;
        std::uint64_t rbp;
        std::uint64_t r8;
        std::uint64_t r9;
        std::uint64_t r10;
        std::uint64_t r11;
        std::uint64_t r12;
        std::uint64_t r13;
        std::uint64_t r14;
        std::uint64_t r15;
        std::uint64_t xmm[16][2];
    };

    static_assert(offsetof(guest_registers, rdx) == 0x10);
    static_assert(offsetof(guest_registers, rbp) == 0x28);
    static_assert(offsetof(guest_registers, r15) == 0x68);
    static_assert(offsetof(guest_registers, xmm) == 0x70);

    [[gnu::always_inline]] inline void vmrun(std::uint64_t vmcb_physical_address, guest_registers& registers) noexcept {
        auto* pointer = &registers;
        asm volatile("push %%rbp;"
                     "push %%rdx;"
                     "mov 0x00(%%rdx), %%rbx;"
                     "mov 0x08(%%rdx), %%rcx;"
                     "mov 0x18(%%rdx), %%rsi;"
                     "mov 0x20(%%rdx), %%rdi;"
                     "mov 0x28(%%rdx), %%rbp;"
                     "mov 0x30(%%rdx), %%r8;"
                     "mov 0x38(%%rdx), %%r9;"
                     "mov 0x40(%%rdx), %%r10;"
                     "mov 0x48(%%rdx), %%r11;"
                     "mov 0x50(%%rdx), %%r12;"
                     "mov 0x58(%%rdx), %%r13;"
                     "mov 0x60(%%rdx), %%r14;"
                     "mov 0x68(%%rdx), %%r15;"
                     "movups 0x70(%%rdx), %%xmm0;"
                     "movups 0x80(%%rdx), %%xmm1;"
                     "movups 0x90(%%rdx), %%xmm2;"
                     "movups 0xA0(%%rdx), %%xmm3;"
                     "movups 0xB0(%%rdx), %%xmm4;"
                     "movups 0xC0(%%rdx), %%xmm5;"
                     "movups 0xD0(%%rdx), %%xmm6;"
                     "movups 0xE0(%%rdx), %%xmm7;"
                     "movups 0xF0(%%rdx), %%xmm8;"
                     "movups 0x100(%%rdx), %%xmm9;"
                     "movups 0x110(%%rdx), %%xmm10;"
                     "movups 0x120(%%rdx), %%xmm11;"
                     "movups 0x130(%%rdx), %%xmm12;"
                     "movups 0x140(%%rdx), %%xmm13;"
                     "movups 0x150(%%rdx), %%xmm14;"
                     "movups 0x160(%%rdx), %%xmm15;"
                     "mov 0x10(%%rdx), %%rdx;"
                     "vmrun %%rax;"
                     "xchg %%rdx, (%%rsp);"
                     "mov %%rbx, 0x00(%%rdx);"
                     "mov %%rcx, 0x08(%%rdx);"
                     "mov %%rsi, 0x18(%%rdx);"
                     "mov %%rdi, 0x20(%%rdx);"
                     "mov %%rbp, 0x28(%%rdx);"
                     "mov %%r8, 0x30(%%rdx);"
                     "mov %%r9, 0x38(%%rdx);"
                     "mov %%r10, 0x40(%%rdx);"
                     "mov %%r11, 0x48(%%rdx);"
                     "mov %%r12, 0x50(%%rdx);"
                     "mov %%r13, 0x58(%%rdx);"
                     "mov %%r14, 0x60(%%rdx);"
                     "mov %%r15, 0x68(%%rdx);"
                     "movups %%xmm0, 0x70(%%rdx);"
                     "movups %%xmm1, 0x80(%%rdx);"
                     "movups %%xmm2, 0x90(%%rdx);"
                     "movups %%xmm3, 0xA0(%%rdx);"
                     "movups %%xmm4, 0xB0(%%rdx);"
                     "movups %%xmm5, 0xC0(%%rdx);"
                     "movups %%xmm6, 0xD0(%%rdx);"
                     "movups %%xmm7, 0xE0(%%rdx);"
                     "movups %%xmm8, 0xF0(%%rdx);"
                     "movups %%xmm9, 0x100(%%rdx);"
                     "movups %%xmm10, 0x110(%%rdx);"
                     "movups %%xmm11, 0x120(%%rdx);"
                     "movups %%xmm12, 0x130(%%rdx);"
                     "movups %%xmm13, 0x140(%%rdx);"
                     "movups %%xmm14, 0x150(%%rdx);"
                     "movups %%xmm15, 0x160(%%rdx);"
                     "pop %%rbx;"
                     "mov %%rbx, 0x10(%%rdx);"
                     "pop %%rbp"
                     : "+a"(vmcb_physical_address), "+d"(pointer)
                     :
                     : "rbx", "rcx", "rsi", "rdi", "r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15", "xmm0", "xmm1",
                       "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7", "xmm8", "xmm9", "xmm10", "xmm11", "xmm12", "xmm13",
                       "xmm14", "xmm15", "cc", "memory");
    }

    [[gnu::always_inline]] inline void vmload(const std::uint64_t vmcb_physical_address) noexcept {
        asm volatile("vmload %%rax" : : "a"(vmcb_physical_address) : "memory");
    }

    [[gnu::always_inline]] inline void vmsave(const std::uint64_t vmcb_physical_address) noexcept {
        asm volatile("vmsave %%rax" : : "a"(vmcb_physical_address) : "memory");
    }

    [[gnu::always_inline]] inline void stgi() noexcept {
        asm volatile("stgi" : : : "memory");
    }

    [[gnu::always_inline]] inline void clgi() noexcept {
        asm volatile("clgi" : : : "memory");
    }

    [[gnu::always_inline]] inline void invlpga(const arch::address address, const std::uint32_t asid) noexcept {
        asm volatile("invlpga %%rax, %%ecx" : : "a"(address.value), "c"(asid) : "memory");
    }

    [[gnu::always_inline]] inline void invlpgb(
            const std::uint64_t address_and_flags, const std::uint32_t count_and_flags, const std::uint32_t asid_and_pcid
    ) noexcept {
        asm volatile("invlpgb" : : "a"(address_and_flags), "c"(count_and_flags), "d"(asid_and_pcid) : "memory");
    }

    [[gnu::always_inline]] inline void tlbsync() noexcept {
        asm volatile("tlbsync" : : : "memory");
    }

    [[gnu::always_inline]] inline void skinit(const std::uint32_t loader_block_physical_address) noexcept {
        asm volatile("skinit %%eax" : : "a"(loader_block_physical_address) : "cc", "memory");
    }

    [[gnu::always_inline]] inline std::uint64_t vmmcall(
            std::uint64_t arg1, std::uint64_t arg2 = 0, const std::uint64_t arg3 = 0, const std::uint64_t arg4 = 0
    ) noexcept {
        std::uint64_t result;
        register std::uint64_t r8 asm("r8") = arg3;
        register std::uint64_t r9 asm("r9") = arg4;
        asm volatile("vmmcall"
                     : "=a"(result), "+c"(arg1), "+d"(arg2), "+r"(r8), "+r"(r9)
                     :
                     : "r10", "r11", "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "cc", "memory");
        return result;
    }
} // namespace intrin::svm
