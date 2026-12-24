#pragma once

#include "../arch/control_regs.hpp"
#include "../arch/descriptors.hpp"
#include "../arch/memory.hpp"
#include "../arch/msrs.hpp"
#include "../arch/segments.hpp"

#include <cstdint>

namespace intrin {
    [[gnu::always_inline]] inline void halt() noexcept {
        asm volatile("hlt" : : : "memory");
    }

    [[gnu::always_inline]] inline void cli() noexcept {
        asm volatile("cli" : : : "memory");
    }

    [[gnu::always_inline]] inline void sti() noexcept {
        asm volatile("sti" : : : "memory");
    }

    [[gnu::always_inline]] inline void stac() noexcept {
        asm volatile("stac" : : : "memory");
    }

    [[gnu::always_inline]] inline void clac() noexcept {
        asm volatile("clac" : : : "memory");
    }

    [[gnu::always_inline]] inline void nop() noexcept {
        asm volatile("nop");
    }

    [[gnu::always_inline]] inline void pause() noexcept {
        asm volatile("pause");
    }

    [[gnu::always_inline]] inline void int3() noexcept {
        asm volatile("int3" : : : "memory");
    }

    [[gnu::always_inline]] inline void ud2() noexcept {
        asm volatile("ud2");
    }

    [[gnu::always_inline]] inline void swapgs() noexcept {
        asm volatile("swapgs" : : : "memory");
    }

    [[gnu::always_inline]] inline void lfence() noexcept {
        asm volatile("lfence" : : : "memory");
    }

    [[gnu::always_inline]] inline void sfence() noexcept {
        asm volatile("sfence" : : : "memory");
    }

    [[gnu::always_inline]] inline void mfence() noexcept {
        asm volatile("mfence" : : : "memory");
    }

    [[gnu::always_inline]] inline void wbinvd() noexcept {
        asm volatile("wbinvd" : : : "memory");
    }

    [[gnu::always_inline]] inline void wbnoinvd() noexcept {
        asm volatile("wbnoinvd" : : : "memory");
    }

    [[gnu::always_inline]] inline void invd() noexcept {
        asm volatile("invd" : : : "memory");
    }

    template <std::uint8_t vector>
    [[gnu::always_inline]] inline void software_interrupt() noexcept {
        asm volatile("int %[vector]" : : [vector] "i"(vector) : "memory");
    }

    [[gnu::always_inline]] inline std::uint64_t rdmsr(const std::uint32_t msr) noexcept {
        std::uint32_t low, high;
        asm volatile("rdmsr" : "=a"(low), "=d"(high) : "c"(msr));
        return (static_cast<std::uint64_t>(high) << 32) | low;
    }

    template <arch::is_msr T>
    [[gnu::always_inline]] inline T rdmsr() noexcept {
        return rdmsr(T::number);
    }

    [[gnu::always_inline]] inline void wrmsr(const std::uint32_t msr, const std::uint64_t value) noexcept {
        asm volatile("wrmsr"
                     :
                     : "c"(msr), "a"(static_cast<std::uint32_t>(value)), "d"(static_cast<std::uint32_t>(value >> 32))
                     : "memory");
    }

    template <arch::is_msr T>
    [[gnu::always_inline]] inline void wrmsr(const T& msr) noexcept {
        wrmsr(T::number, msr.value);
    }

    [[gnu::always_inline]] inline std::uint64_t xgetbv(const std::uint32_t index) noexcept {
        std::uint32_t low, high;
        asm volatile("xgetbv" : "=a"(low), "=d"(high) : "c"(index));
        return (static_cast<std::uint64_t>(high) << 32) | low;
    }

    [[gnu::always_inline]] inline void xsetbv(const std::uint32_t index, const std::uint64_t value) noexcept {
        asm volatile("xsetbv"
                     :
                     : "c"(index), "a"(static_cast<std::uint32_t>(value)), "d"(static_cast<std::uint32_t>(value >> 32))
                     : "memory");
    }

    [[gnu::always_inline]] inline std::uint64_t rdpmc(const std::uint32_t counter) noexcept {
        std::uint32_t low, high;
        asm volatile("rdpmc" : "=a"(low), "=d"(high) : "c"(counter));
        return (static_cast<std::uint64_t>(high) << 32) | low;
    }

    [[gnu::always_inline]] inline std::uint64_t rdtsc() noexcept {
        std::uint32_t low, high;
        asm volatile("rdtsc" : "=a"(low), "=d"(high));
        return (static_cast<std::uint64_t>(high) << 32) | low;
    }

    [[gnu::always_inline]] inline std::uint64_t rdtscp(std::uint32_t& processor) noexcept {
        std::uint32_t low, high;
        asm volatile("rdtscp" : "=a"(low), "=d"(high), "=c"(processor));
        return (static_cast<std::uint64_t>(high) << 32) | low;
    }

    struct cpuid_result {
        std::uint32_t eax;
        std::uint32_t ebx;
        std::uint32_t ecx;
        std::uint32_t edx;
    };

    [[gnu::always_inline]] inline cpuid_result cpuid(const std::uint32_t leaf, const std::uint32_t subleaf = 0) noexcept {
        cpuid_result result;
        asm volatile("cpuid"
                     : "=a"(result.eax), "=b"(result.ebx), "=c"(result.ecx), "=d"(result.edx)
                     : "a"(leaf), "c"(subleaf));
        return result;
    }

    [[gnu::always_inline]] inline std::uint64_t read_rflags() noexcept {
        return __builtin_ia32_readeflags_u64();
    }

    [[gnu::always_inline]] inline void write_rflags(const std::uint64_t value) noexcept {
        __builtin_ia32_writeeflags_u64(value);
    }

    [[gnu::always_inline]] inline void clflush(const void* address) noexcept {
        asm volatile("clflush (%[address])" : : [address] "r"(address) : "memory");
    }

    [[gnu::always_inline]] inline void clflushopt(const void* address) noexcept {
        asm volatile("clflushopt (%[address])" : : [address] "r"(address) : "memory");
    }

    [[gnu::always_inline]] inline void invlpg(const arch::address address) noexcept {
        asm volatile("invlpg (%[address])" : : [address] "r"(address.value) : "memory");
    }

    enum class invpcid_type : std::uint64_t {
        individual_address = 0,
        single_context = 1,
        all_contexts = 2,
        all_contexts_retaining_globals = 3
    };

    struct invpcid_descriptor {
        std::uint64_t pcid;
        std::uint64_t linear_address;
    };

    [[gnu::always_inline]] inline void invpcid(const invpcid_type type, const invpcid_descriptor& descriptor) noexcept {
        asm volatile("invpcid %[descriptor], %[type]"
                     :
                     : [descriptor] "m"(descriptor), [type] "r"(static_cast<std::uint64_t>(type))
                     : "memory");
    }

    [[gnu::always_inline]] inline arch::cr0 read_cr0() noexcept {
        std::uint64_t value;
        asm volatile("mov %%cr0, %[value]" : [value] "=r"(value) : : "memory");
        return value;
    }

    [[gnu::always_inline]] inline void write_cr0(const arch::cr0 cr0) noexcept {
        asm volatile("mov %[value], %%cr0" : : [value] "r"(cr0.value) : "memory");
    }

    [[gnu::always_inline]] inline arch::cr2 read_cr2() noexcept {
        std::uint64_t value;
        asm volatile("mov %%cr2, %[value]" : [value] "=r"(value) : : "memory");
        return value;
    }

    [[gnu::always_inline]] inline void write_cr2(const arch::cr2 cr2) noexcept {
        asm volatile("mov %[value], %%cr2" : : [value] "r"(cr2.value) : "memory");
    }

    [[gnu::always_inline]] inline arch::cr3 read_cr3() noexcept {
        std::uint64_t value;
        asm volatile("mov %%cr3, %[value]" : [value] "=r"(value) : : "memory");
        return value;
    }

    [[gnu::always_inline]] inline void write_cr3(const arch::cr3 cr3) noexcept {
        asm volatile("mov %[value], %%cr3" : : [value] "r"(cr3.value) : "memory");
    }

    [[gnu::always_inline]] inline arch::cr4 read_cr4() noexcept {
        std::uint64_t value;
        asm volatile("mov %%cr4, %[value]" : [value] "=r"(value) : : "memory");
        return value;
    }

    [[gnu::always_inline]] inline void write_cr4(const arch::cr4 cr4) noexcept {
        asm volatile("mov %[value], %%cr4" : : [value] "r"(cr4.value) : "memory");
    }

    [[gnu::always_inline]] inline arch::cr8 read_cr8() noexcept {
        std::uint64_t value;
        asm volatile("mov %%cr8, %[value]" : [value] "=r"(value) : : "memory");
        return value;
    }

    [[gnu::always_inline]] inline void write_cr8(const arch::cr8 cr8) noexcept {
        asm volatile("mov %[value], %%cr8" : : [value] "r"(cr8.value) : "memory");
    }

    [[gnu::always_inline]] inline arch::address read_dr0() noexcept {
        std::uint64_t value;
        asm volatile("mov %%dr0, %[value]" : [value] "=r"(value));
        return value;
    }

    [[gnu::always_inline]] inline void write_dr0(const arch::address dr0) noexcept {
        asm volatile("mov %[value], %%dr0" : : [value] "r"(dr0.value) : "memory");
    }

    [[gnu::always_inline]] inline arch::address read_dr1() noexcept {
        std::uint64_t value;
        asm volatile("mov %%dr1, %[value]" : [value] "=r"(value));
        return value;
    }

    [[gnu::always_inline]] inline void write_dr1(const arch::address dr1) noexcept {
        asm volatile("mov %[value], %%dr1" : : [value] "r"(dr1.value) : "memory");
    }

    [[gnu::always_inline]] inline arch::address read_dr2() noexcept {
        std::uint64_t value;
        asm volatile("mov %%dr2, %[value]" : [value] "=r"(value));
        return value;
    }

    [[gnu::always_inline]] inline void write_dr2(const arch::address dr2) noexcept {
        asm volatile("mov %[value], %%dr2" : : [value] "r"(dr2.value) : "memory");
    }

    [[gnu::always_inline]] inline arch::address read_dr3() noexcept {
        std::uint64_t value;
        asm volatile("mov %%dr3, %[value]" : [value] "=r"(value));
        return value;
    }

    [[gnu::always_inline]] inline void write_dr3(const arch::address dr3) noexcept {
        asm volatile("mov %[value], %%dr3" : : [value] "r"(dr3.value) : "memory");
    }

    [[gnu::always_inline]] inline arch::dr6 read_dr6() noexcept {
        std::uint64_t value;
        asm volatile("mov %%dr6, %[value]" : [value] "=r"(value));
        return value;
    }

    [[gnu::always_inline]] inline void write_dr6(const arch::dr6 dr6) noexcept {
        asm volatile("mov %[value], %%dr6" : : [value] "r"(dr6.value) : "memory");
    }

    [[gnu::always_inline]] inline arch::dr7 read_dr7() noexcept {
        std::uint64_t value;
        asm volatile("mov %%dr7, %[value]" : [value] "=r"(value));
        return value;
    }

    [[gnu::always_inline]] inline void write_dr7(const arch::dr7 dr7) noexcept {
        asm volatile("mov %[value], %%dr7" : : [value] "r"(dr7.value) : "memory");
    }

    [[gnu::always_inline]] inline arch::interrupt_descriptor_table sidt() noexcept {
        arch::interrupt_descriptor_table idt{};
        asm volatile("sidt %[idt]" : [idt] "=m"(idt));
        return idt;
    }

    [[gnu::always_inline]] inline void lidt(const arch::interrupt_descriptor_table& idt) noexcept {
        asm volatile("lidt %[idt]" : : [idt] "m"(idt) : "memory");
    }

    [[gnu::always_inline]] inline arch::global_descriptor_table sgdt() noexcept {
        arch::global_descriptor_table gdt{};
        asm volatile("sgdt %[gdt]" : [gdt] "=m"(gdt));
        return gdt;
    }

    [[gnu::always_inline]] inline void lgdt(const arch::global_descriptor_table& gdt) noexcept {
        asm volatile("lgdt %[gdt]" : : [gdt] "m"(gdt) : "memory");
    }

    [[gnu::always_inline]] inline arch::segment_selector sldt() noexcept {
        std::uint16_t selector;
        asm volatile("sldt %[selector]" : [selector] "=r"(selector));
        return selector;
    }

    [[gnu::always_inline]] inline void lldt(const arch::segment_selector selector) noexcept {
        asm volatile("lldt %[selector]" : : [selector] "r"(selector.value) : "memory");
    }

    [[gnu::always_inline]] inline arch::segment_selector str() noexcept {
        std::uint16_t selector;
        asm volatile("str %[selector]" : [selector] "=r"(selector));
        return selector;
    }

    [[gnu::always_inline]] inline void ltr(const arch::segment_selector selector) noexcept {
        asm volatile("ltr %[selector]" : : [selector] "r"(selector.value) : "memory");
    }

    [[gnu::always_inline]] inline arch::segment_selector read_cs() noexcept {
        std::uint16_t selector;
        asm volatile("mov %%cs, %[selector]" : [selector] "=r"(selector));
        return selector;
    }

    [[gnu::always_inline]] inline arch::segment_selector read_ss() noexcept {
        std::uint16_t selector;
        asm volatile("mov %%ss, %[selector]" : [selector] "=r"(selector));
        return selector;
    }

    [[gnu::always_inline]] inline arch::segment_selector read_ds() noexcept {
        std::uint16_t selector;
        asm volatile("mov %%ds, %[selector]" : [selector] "=r"(selector));
        return selector;
    }

    [[gnu::always_inline]] inline arch::segment_selector read_es() noexcept {
        std::uint16_t selector;
        asm volatile("mov %%es, %[selector]" : [selector] "=r"(selector));
        return selector;
    }

    [[gnu::always_inline]] inline arch::segment_selector read_fs() noexcept {
        std::uint16_t selector;
        asm volatile("mov %%fs, %[selector]" : [selector] "=r"(selector));
        return selector;
    }

    [[gnu::always_inline]] inline arch::segment_selector read_gs() noexcept {
        std::uint16_t selector;
        asm volatile("mov %%gs, %[selector]" : [selector] "=r"(selector));
        return selector;
    }

    [[gnu::always_inline]] inline bool lar(const arch::segment_selector selector, std::uint32_t& access_rights) noexcept {
        bool valid;
        asm volatile("lar %[selector], %[access_rights]"
                     : [access_rights] "+r"(access_rights), "=@ccz"(valid)
                     : [selector] "r"(static_cast<std::uint32_t>(selector.value)));
        return valid;
    }

    [[gnu::always_inline]] inline bool lsl(const arch::segment_selector selector, std::uint32_t& limit) noexcept {
        bool valid;
        asm volatile("lsl %[selector], %[limit]"
                     : [limit] "+r"(limit), "=@ccz"(valid)
                     : [selector] "r"(static_cast<std::uint32_t>(selector.value)));
        return valid;
    }

    [[gnu::always_inline]] inline std::uint32_t stmxcsr() noexcept {
        std::uint32_t value;
        asm volatile("stmxcsr %[value]" : [value] "=m"(value));
        return value;
    }

    [[gnu::always_inline]] inline void ldmxcsr(const std::uint32_t value) noexcept {
        asm volatile("ldmxcsr %[value]" : : [value] "m"(value));
    }

    [[gnu::always_inline]] inline std::uint8_t inb(const std::uint16_t port) noexcept {
        std::uint8_t value;
        asm volatile("inb %[port], %[value]" : [value] "=a"(value) : [port] "Nd"(port) : "memory");
        return value;
    }

    [[gnu::always_inline]] inline void outb(const std::uint16_t port, const std::uint8_t value) noexcept {
        asm volatile("outb %[value], %[port]" : : [value] "a"(value), [port] "Nd"(port) : "memory");
    }

    [[gnu::always_inline]] inline std::uint16_t inw(const std::uint16_t port) noexcept {
        std::uint16_t value;
        asm volatile("inw %[port], %[value]" : [value] "=a"(value) : [port] "Nd"(port) : "memory");
        return value;
    }

    [[gnu::always_inline]] inline void outw(const std::uint16_t port, const std::uint16_t value) noexcept {
        asm volatile("outw %[value], %[port]" : : [value] "a"(value), [port] "Nd"(port) : "memory");
    }

    [[gnu::always_inline]] inline std::uint32_t inl(const std::uint16_t port) noexcept {
        std::uint32_t value;
        asm volatile("inl %[port], %[value]" : [value] "=a"(value) : [port] "Nd"(port) : "memory");
        return value;
    }

    [[gnu::always_inline]] inline void outl(const std::uint16_t port, const std::uint32_t value) noexcept {
        asm volatile("outl %[value], %[port]" : : [value] "a"(value), [port] "Nd"(port) : "memory");
    }
} // namespace intrin
