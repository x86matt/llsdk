#pragma once

#include "types.hpp"
#include "version.hpp"

#include <cstdint>

#if LLSDK_BUILD

namespace win {
    struct kgate;
    struct mmwsl_instance;

    namespace mmsupport_flags {
        enum : std::uint32_t {
#if LLSDK_BUILD >= 26100
            working_set_type_mask = 0xFu << 0,
#else
            working_set_type_mask = 0x7u << 0,
#endif
            working_set_type_shift = 0,
            maximum_working_set_hard = 1u << 6,
            minimum_working_set_hard = 1u << 7,
#if LLSDK_BUILD < 26100
            session_master = 1u << 8,
#endif
            trimmer_state_mask = 0x3u << 9,
            trimmer_state_shift = 9,
#if LLSDK_BUILD >= 26100
            linear_address_protected = 1u << 11,
#endif
            page_stealers_mask = 0xFu << 12,
            page_stealers_shift = 12,
            memory_priority_mask = 0xFFu << 16,
            memory_priority_shift = 16,
            wsle_deleted = 1u << 24,
            svm_enabled = 1u << 25,
            force_age = 1u << 26,
            force_trim = 1u << 27,
#if LLSDK_BUILD >= 26100
            commit_release_state_mask = 0x3u << 28,
            commit_release_state_shift = 28,
#else
            new_maximum = 1u << 28,
            commit_release_state_mask = 0x3u << 29,
            commit_release_state_shift = 29,
#endif
        };
    } // namespace mmsupport_flags

    struct mmsupport_instance {
        std::uint32_t next_page_color;
        volatile std::uint32_t page_fault_count;
        std::uint64_t trimmed_page_count;
        mmwsl_instance* vm_working_set_list;
        list_entry working_set_expansion_links;
        volatile std::uint64_t age_distribution[8];
        kgate* exit_outswap_gate;
        std::uint64_t minimum_working_set_size;
#if LLSDK_BUILD >= 22000
        std::uint64_t maximum_working_set_size;
#endif
        volatile std::uint64_t working_set_leaf_size;
        volatile std::uint64_t working_set_leaf_private_size;
        volatile std::uint64_t working_set_size;
        volatile std::uint64_t working_set_private_size;
#if LLSDK_BUILD < 22000
        std::uint64_t maximum_working_set_size;
#endif
        volatile std::uint64_t peak_working_set_size;
        std::uint32_t hard_fault_count;
        std::uint16_t last_trim_stamp;
        std::uint16_t partition_id;
        std::uint64_t selfmap_lock;
        volatile std::uint32_t flags;
#if LLSDK_BUILD >= 22000
        volatile std::uint32_t interlocked_flags;
#endif
    };

    struct alignas(64) mmsupport_shared {
#if LLSDK_BUILD >= 26100
        void* working_set_lock_array;
#else
        volatile std::int32_t working_set_lock;
        std::int32_t good_citizen_waiting;
#endif
        std::uint64_t released_commit_debt;
        std::uint64_t reset_pages_repurposed_count;
        void* ws_swap_support;
        void* commit_release_context;
        void* access_log;
        volatile std::uint64_t charged_wsle_pages;
        volatile std::uint64_t actual_wsle_pages;
#if LLSDK_BUILD >= 22000
        volatile std::int32_t working_set_core_lock;
#else
        std::uint64_t working_set_core_lock;
#endif
        void* shadow_mapping;
    };

    struct mmsupport_full {
        mmsupport_instance instance;
        mmsupport_shared shared;
    };

    static_assert(sizeof(mmsupport_instance) == 0xC0);
    static_assert(sizeof(mmsupport_shared) == 0x80);
    static_assert(sizeof(mmsupport_full) == 0x140);
} // namespace win

#endif
