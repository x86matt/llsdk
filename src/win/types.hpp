#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace win {
    struct list_entry {
        list_entry* flink;
        list_entry* blink;
    };

    struct single_list_entry {
        single_list_entry* next;
    };

    struct unicode_string {
        std::uint16_t length;
        std::uint16_t maximum_length;
        wchar_t* buffer;

        constexpr std::wstring_view view() const noexcept {
            return {buffer, length / sizeof(wchar_t)};
        }
    };

    struct rtl_balanced_node {
        rtl_balanced_node* left;
        rtl_balanced_node* right;
        std::uint64_t parent_value;

        rtl_balanced_node* parent() const noexcept {
            return reinterpret_cast<rtl_balanced_node*>(parent_value & ~0x7ull);
        }
    };

    struct rtl_avl_tree {
        rtl_balanced_node* root;
    };

    struct ex_push_lock {
        std::uint64_t value;

        constexpr bool locked() const noexcept {
            return value & 1;
        }

        constexpr bool waiting() const noexcept {
            return (value >> 1) & 1;
        }

        constexpr bool waking() const noexcept {
            return (value >> 2) & 1;
        }

        constexpr bool multiple_shared() const noexcept {
            return (value >> 3) & 1;
        }

        constexpr std::uint64_t shared() const noexcept {
            return value >> 4;
        }
    };

    struct ex_rundown_ref {
        std::uint64_t count;
    };

    struct ex_fast_ref {
        std::uint64_t value;

        template <typename T = void>
        T* object() const noexcept {
            return reinterpret_cast<T*>(value & ~0xFull);
        }

        constexpr std::uint8_t ref_count() const noexcept {
            return value & 0xF;
        }
    };

    struct dispatcher_header {
        union {
            std::uint8_t type;
            std::uint8_t timer_type;
            std::uint8_t timer2_type;
            std::uint8_t queue_type;
            std::uint8_t thread_type;
            std::uint8_t mutant_type;
        };

        union {
            std::uint8_t signalling;
            std::uint8_t timer_control_flags;
            std::uint8_t timer2_flags;
            std::uint8_t queue_control_flags;
            std::uint8_t thread_reserved;
            std::uint8_t mutant_size;
        };

        union {
            std::uint8_t size;
            std::uint8_t hand;
            std::uint8_t timer2_component_id;
            std::uint8_t queue_size;
            std::uint8_t thread_control_flags;
            std::uint8_t dpc_active;
        };

        union {
            std::uint8_t reserved1;
            std::uint8_t timer_misc_flags;
            std::uint8_t timer2_relative_id;
            std::uint8_t queue_reserved;
            std::uint8_t debug_active;
            std::uint8_t mutant_reserved;
        };

        std::int32_t signal_state;
        list_entry wait_list_head;
    };

    enum class pool_type : std::int32_t {
        non_paged_pool = 0,
        non_paged_pool_execute = non_paged_pool,
        paged_pool = 1,
        non_paged_pool_must_succeed = 2,
        dont_use_this_type = 3,
        non_paged_pool_cache_aligned = 4,
        paged_pool_cache_aligned = 5,
        non_paged_pool_cache_aligned_must_s = 6,
        max_pool_type = 7,
        non_paged_pool_base = 0,
        non_paged_pool_base_must_succeed = 2,
        non_paged_pool_base_cache_aligned = 4,
        non_paged_pool_base_cache_aligned_must_s = 6,
        non_paged_pool_session = 32,
        paged_pool_session = 33,
        non_paged_pool_must_succeed_session = 34,
        dont_use_this_type_session = 35,
        non_paged_pool_cache_aligned_session = 36,
        paged_pool_cache_aligned_session = 37,
        non_paged_pool_cache_aligned_must_s_session = 38,
        non_paged_pool_nx = 512,
        non_paged_pool_nx_cache_aligned = 516,
        non_paged_pool_session_nx = 544
    };

    constexpr pool_type operator|(const pool_type lhs, const pool_type rhs) noexcept {
        return static_cast<pool_type>(static_cast<std::int32_t>(lhs) | static_cast<std::int32_t>(rhs));
    }

    struct os_version_info {
        std::uint32_t os_version_info_size;
        std::uint32_t major_version;
        std::uint32_t minor_version;
        std::uint32_t build_number;
        std::uint32_t platform_id;
        wchar_t csd_version[128];
    };

    static_assert(sizeof(list_entry) == 0x10);
    static_assert(sizeof(unicode_string) == 0x10);
    static_assert(sizeof(rtl_balanced_node) == 0x18);
    static_assert(sizeof(dispatcher_header) == 0x18);
    static_assert(sizeof(os_version_info) == 0x114);
} // namespace win
