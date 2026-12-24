#pragma once

#include "../arch/control_regs.hpp"
#include "../arch/memory.hpp"
#include "process_flags.hpp"
#include "types.hpp"
#include "version.hpp"

#include <cstddef>
#include <cstdint>

namespace win {
    struct kprocess;

#if LLSDK_BUILD
    struct kab_um_process_tree;
    struct ki_ideal_processor_assignment_block;
    struct kprocess_available_cpu_state;
    struct kscheduling_group;

    struct kaffinity_ex {
        std::uint16_t count;
        std::uint16_t size;
        std::uint32_t reserved;
#if LLSDK_BUILD >= 22000
        std::uint64_t bitmap[32];
#else
        std::uint64_t bitmap[20];
#endif
    };

    struct kstack_count {
        std::uint32_t value;

        constexpr std::uint32_t state() const noexcept {
            return value & 0x7;
        }

        constexpr std::uint32_t stack_count() const noexcept {
            return value >> 3;
        }
    };

    struct ke_process_concurrency_count {
        std::uint32_t value;

        constexpr std::uint32_t fraction() const noexcept {
            return value & 0xFFFFF;
        }

        constexpr std::uint32_t count() const noexcept {
            return value >> 20;
        }
    };

    struct ke_ideal_processor_set_breakpoints {
        ke_process_concurrency_count low;
        ke_process_concurrency_count high;
    };

    struct ke_ideal_processor_assignment_block {
        ke_process_concurrency_count expected_concurrency_count;
        ke_ideal_processor_set_breakpoints breakpoints;
        std::uint32_t assignment_flags;
        kaffinity_ex ideal_processor_sets;
    };

    struct kab_um_process_context {
        kab_um_process_tree* trees;
        std::uint32_t tree_count;
    };

    struct kprocess {
        dispatcher_header header;
        list_entry profile_list_head;
        arch::cr3 directory_table_base;
        list_entry thread_list_head;
        std::uint32_t process_lock;
        std::uint32_t process_timer_delay;
        std::uint64_t deep_freeze_start_time;
#if LLSDK_BUILD >= 26100
        kaffinity_ex* affinity;
        kab_um_process_context auto_boost_state;
        list_entry ready_list_head;
        single_list_entry swap_list_entry;
        kaffinity_ex* active_processors;
        volatile std::uint32_t process_flags;
        std::uint32_t spare0c;
#else
        kaffinity_ex affinity;
#if LLSDK_BUILD < 22000
        std::uint64_t affinity_padding[12];
#endif
        list_entry ready_list_head;
        single_list_entry swap_list_entry;
        kaffinity_ex active_processors;
#if LLSDK_BUILD < 22000
        std::uint64_t active_processors_padding[12];
#endif
        volatile std::uint32_t process_flags;
        std::uint32_t active_groups_mask;
#endif
        std::int8_t base_priority;
        std::int8_t quantum_reset;
        std::int8_t visited;
        std::uint8_t flags;
#if LLSDK_BUILD >= 26100
        std::uint64_t active_groups_mask[2];
        std::uint64_t active_group_padding[2];
        win::ki_ideal_processor_assignment_block* ideal_processor_assignment_block;
#if LLSDK_BUILD >= 26200
        std::uint64_t padding[6];
        std::uint32_t padding2;
        std::uint32_t scheduler_assist_yield_boost_count;
        std::int64_t scheduler_assist_yield_boost_allowed_time;
#else
        std::uint64_t padding[8];
#endif
        std::uint32_t spare0d;
#else
#if LLSDK_BUILD >= 22000
        std::uint16_t thread_seed[32];
        std::uint16_t ideal_processor[32];
        std::uint16_t ideal_node[32];
#else
        std::uint16_t thread_seed[20];
        std::uint16_t thread_seed_padding[12];
        std::uint16_t ideal_processor[20];
        std::uint16_t ideal_processor_padding[12];
        std::uint16_t ideal_node[20];
        std::uint16_t ideal_node_padding[12];
#endif
#endif
        std::uint16_t ideal_global_node;
        std::uint16_t spare1;
        kstack_count stack_count;
        list_entry process_list_entry;
        std::uint64_t cycle_time;
        std::uint64_t context_switches;
        kscheduling_group* scheduling_group;
#if LLSDK_BUILD >= 26100
        std::uint64_t kernel_time;
        std::uint64_t user_time;
        std::uint64_t ready_time;
        std::uint32_t freeze_count;
        std::uint32_t spare4;
#else
        std::uint32_t freeze_count;
        std::uint32_t kernel_time;
        std::uint32_t user_time;
        std::uint32_t ready_time;
#endif
        arch::cr3 user_directory_table_base;
        std::uint8_t address_policy;
#if LLSDK_BUILD >= 26100
        std::uint8_t spare2[7];
#else
        std::uint8_t spare2[71];
#endif
        arch::address instrumentation_callback;
        std::uint64_t secure_state;
        std::uint64_t kernel_wait_time;
        std::uint64_t user_wait_time;
#if LLSDK_BUILD >= 22000
        std::uint64_t last_rebalance_qpc;
        void* per_processor_cycle_times;
        std::uint64_t extended_feature_disable_mask;
        std::uint16_t primary_group;
        std::uint16_t spare3[3];
        void* user_cet_logging;
#endif
#if LLSDK_BUILD >= 26100
        list_entry cpu_partition_list;
        kprocess_available_cpu_state* available_cpu_state;
#elif LLSDK_BUILD >= 22621
        list_entry cpu_partition_list;
        std::uint64_t end_padding[1];
#elif LLSDK_BUILD >= 22000
        std::uint64_t end_padding[3];
#else
        std::uint64_t end_padding[8];
#endif
    };

    static_assert(offsetof(kprocess, directory_table_base) == 0x28);
#if LLSDK_BUILD >= 26100
    static_assert(offsetof(kprocess, user_directory_table_base) == 0x158);
    static_assert(sizeof(kprocess) == 0x1C8);
#else
    static_assert(offsetof(kprocess, user_directory_table_base) == 0x388);
    static_assert(sizeof(kprocess) == 0x438);
#endif
#endif
} // namespace win
