#pragma once

#include "../arch/memory.hpp"
#include "kprocess.hpp"
#include "mmsupport.hpp"
#include "ntstatus.hpp"
#include "process_flags.hpp"
#include "types.hpp"
#include "version.hpp"

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace win {
    struct eprocess;

#if LLSDK_BUILD
    struct alpc_port;
    struct debug_object;
    struct device_map;
    struct ejob;
    struct epartition;
    struct eprocess_quota_block;
    struct ethread;
    struct ewow64process;
    struct file_object;
    struct handle_table;
    struct inverted_function_table;
    struct inverted_function_table_kernel_mode;
    struct mm_session_space;
    struct object_name_information;
    struct pagefault_history;
    struct peb;
    struct po_diag_stack_record;
    struct po_process_energy_context;
    struct process_disk_counters;
    struct process_network_counters;
    struct ps_syscall_provider;
    struct psp_session_space;
    struct section;

    enum class process_priority_class : std::uint8_t {
        unknown,
        idle,
        normal,
        high,
        realtime,
        below_normal,
        above_normal
    };

    enum class ps_protected_type : std::uint8_t {
        none,
        protected_light,
        protected_full
    };

    enum class ps_protected_signer : std::uint8_t {
        none,
        authenticode,
        code_gen,
        antimalware,
        lsa,
        windows,
        win_tcb,
        win_system,
        app
    };

    struct ps_protection {
        std::uint8_t level;

        constexpr ps_protected_type type() const noexcept {
            return static_cast<ps_protected_type>(level & 0x7);
        }

        constexpr bool audit() const noexcept {
            return (level >> 3) & 1;
        }

        constexpr ps_protected_signer signer() const noexcept {
            return static_cast<ps_protected_signer>(level >> 4);
        }
    };

    struct se_audit_process_creation_info {
        object_name_information* image_file_name;
    };

    struct alpc_process_context {
        ex_push_lock lock;
        list_entry view_list_head;
        volatile std::uint64_t paged_pool_quota_cache;
    };

    struct ps_interlocked_timer_delay_values {
        std::uint64_t value;

        constexpr std::uint32_t delay_ms() const noexcept {
            return value & 0x3FFFFFFF;
        }

        constexpr std::uint32_t coalescing_window_ms() const noexcept {
            return (value >> 30) & 0x3FFFFFFF;
        }

        constexpr bool new_timer_wheel() const noexcept {
            return (value >> 61) & 1;
        }

        constexpr bool retry() const noexcept {
            return (value >> 62) & 1;
        }

        constexpr bool locked() const noexcept {
            return (value >> 63) & 1;
        }
    };

    struct wnf_state_name {
        std::uint32_t data[2];
    };

    struct jobobject_wake_filter {
        std::uint32_t high_edge_filter;
        std::uint32_t low_edge_filter;
    };

    struct ps_process_wake_information {
        std::uint64_t notification_channel;
        std::uint32_t wake_counters[7];
        jobobject_wake_filter wake_filter;
        std::uint32_t no_wake_counter;
    };

    struct ps_dynamic_enforced_address_ranges {
        rtl_avl_tree tree;
        ex_push_lock lock;
    };

    struct psp_syscall_provider_dispatch_context {
        std::uint32_t level;
        std::uint32_t slot;
    };

    struct eprocess {
        kprocess pcb;
        ex_push_lock process_lock;
        std::uint64_t unique_process_id;
        list_entry active_process_links;
        ex_rundown_ref rundown_protect;
        volatile std::uint32_t flags2;
        volatile std::uint32_t flags;
        std::int64_t create_time;
        std::uint64_t process_quota_usage[2];
        std::uint64_t process_quota_peak[2];
        std::uint64_t peak_virtual_size;
        std::uint64_t virtual_size;
        list_entry session_process_links;
        std::uint64_t exception_port_value;
        ex_fast_ref token;
        std::uint64_t mm_reserved;
        ex_push_lock address_creation_lock;
        ex_push_lock page_table_commitment_lock;
        ethread* rotate_in_progress;
        ethread* fork_in_progress;
        ejob* volatile commit_charge_job;
        rtl_avl_tree clone_root;
        volatile std::uint64_t number_of_private_pages;
#if LLSDK_BUILD >= 26300
        volatile std::uint64_t mm_reserved2;
#else
        volatile std::uint64_t number_of_locked_pages;
#endif
        void* win32_process;
        ejob* volatile job;
        section* section_object;
        arch::address section_base_address;
        std::uint32_t cookie;
        pagefault_history* working_set_watch;
        void* win32_window_station;
        std::uint64_t inherited_from_unique_process_id;
        volatile std::uint64_t owner_process_id;
        win::peb* peb;
#if LLSDK_BUILD >= 26100
        psp_session_space* session;
#else
        mm_session_space* session;
#endif
        void* spare1;
        eprocess_quota_block* quota_block;
        handle_table* object_table;
        debug_object* debug_port;
        ewow64process* wow64_process;
#if LLSDK_BUILD >= 22000
        ex_fast_ref device_map;
#else
        win::device_map* device_map;
#endif
        void* etw_data_source;
        arch::pte page_directory_pte;
        file_object* image_file_pointer;
        char image_file_name[15];
        process_priority_class priority_class;
        void* security_port;
        win::se_audit_process_creation_info se_audit_process_creation_info;
        list_entry job_links;
        arch::address highest_user_address;
        list_entry thread_list_head;
        volatile std::uint32_t active_threads;
        std::uint32_t image_path_hash;
        std::uint32_t default_hard_error_processing;
        ntstatus last_thread_exit_status;
        ex_fast_ref prefetch_trace;
        void* locked_pages_list;
        std::uint64_t read_operation_count;
        std::uint64_t write_operation_count;
        std::uint64_t other_operation_count;
        std::uint64_t read_transfer_count;
        std::uint64_t write_transfer_count;
        std::uint64_t other_transfer_count;
        std::uint64_t commit_charge_limit;
        volatile std::uint64_t commit_charge;
        volatile std::uint64_t commit_charge_peak;
        mmsupport_full vm;
        list_entry mm_process_links;
        volatile std::uint32_t modified_page_count;
        ntstatus exit_status;
        rtl_avl_tree vad_root;
        void* vad_hint;
        std::uint64_t vad_count;
        volatile std::uint64_t vad_physical_pages;
        std::uint64_t vad_physical_pages_limit;
        alpc_process_context alpc_context;
        list_entry timer_resolution_link;
        po_diag_stack_record* timer_resolution_stack_record;
        std::uint32_t requested_timer_resolution;
        std::uint32_t smallest_timer_resolution;
        std::int64_t exit_time;
#if LLSDK_BUILD >= 22621
        inverted_function_table_kernel_mode* inverted_function_table;
#else
        win::inverted_function_table* inverted_function_table;
#endif
        ex_push_lock inverted_function_table_lock;
        std::uint32_t active_threads_high_watermark;
        std::uint32_t large_private_vad_count;
        ex_push_lock thread_list_lock;
        void* wnf_context;
        ejob* server_silo;
        std::uint8_t signature_level;
        std::uint8_t section_signature_level;
        ps_protection protection;
        std::uint8_t hang_count : 3;
        std::uint8_t ghost_count : 3;
        std::uint8_t prefilter_exception : 1;
        volatile std::uint32_t flags3;
        std::int32_t device_asid;
        void* svm_data;
        ex_push_lock svm_process_lock;
        std::uint64_t svm_lock;
        list_entry svm_process_device_list_head;
        std::uint64_t last_freeze_interrupt_time;
        process_disk_counters* disk_counters;
        void* pico_context;
        void* enclave_table;
        std::uint64_t enclave_number;
        ex_push_lock enclave_lock;
        std::uint32_t high_priority_faults_allowed;
        po_process_energy_context* energy_context;
        void* vm_context;
        std::uint64_t sequence_number;
        std::uint64_t create_interrupt_time;
        std::uint64_t create_unbiased_interrupt_time;
        std::uint64_t total_unbiased_frozen_time;
        std::uint64_t last_app_state_update_time;
        std::uint64_t last_app_state_uptime : 61;
        std::uint64_t last_app_state : 3;
        volatile std::uint64_t shared_commit_charge;
        ex_push_lock shared_commit_lock;
        list_entry shared_commit_links;

        union {
            std::uint64_t allowed_cpu_sets;
            std::uint64_t* allowed_cpu_sets_indirect;
        };

        union {
            std::uint64_t default_cpu_sets;
            std::uint64_t* default_cpu_sets_indirect;
        };

        void* disk_io_attribution;
        void* dxg_process;
        std::uint32_t win32k_filter_set;
#if LLSDK_BUILD >= 26100
        std::uint16_t machine;
        std::uint8_t mm_slab_identity;
        std::uint8_t spare0;
#elif LLSDK_BUILD >= 22000
        std::uint16_t machine;
        std::uint16_t spare0;
#endif
        ps_interlocked_timer_delay_values process_timer_delay;
        volatile std::uint32_t ktimer_sets;
        volatile std::uint32_t ktimer2_sets;
        volatile std::uint32_t thread_timer_sets;
        std::uint64_t virtual_timer_list_lock;
        list_entry virtual_timer_list_head;

        union {
            wnf_state_name wake_channel;
            ps_process_wake_information wake_info;
        };

        volatile std::uint32_t mitigation_flags;
        volatile std::uint32_t mitigation_flags2;
        epartition* partition_object;
        std::uint64_t security_domain;
        std::uint64_t parent_security_domain;
        void* coverage_sampler_context;
        void* mm_hot_patch_context;
#if LLSDK_BUILD >= 22000 && LLSDK_BUILD < 26100
        ke_ideal_processor_assignment_block ideal_processor_assignment_block;
#endif
        rtl_avl_tree dynamic_eh_continuation_targets_tree;
        ex_push_lock dynamic_eh_continuation_targets_lock;
        ps_dynamic_enforced_address_ranges dynamic_enforced_cet_compatible_ranges;
        std::uint32_t disabled_component_flags;
#if LLSDK_BUILD >= 22000
        volatile std::int32_t page_combine_sequence;
        ex_push_lock enable_optional_xstate_features_lock;
#endif
#if LLSDK_BUILD < 22000 || LLSDK_BUILD >= 22621
        std::uint32_t* volatile path_redirection_hashes;
#endif
#if LLSDK_BUILD >= 22621
        ps_syscall_provider* syscall_provider;
        list_entry syscall_provider_process_links;
        psp_syscall_provider_dispatch_context syscall_provider_dispatch_context;
        volatile std::uint32_t mitigation_flags3;
#endif
#if LLSDK_BUILD >= 26100
        volatile std::uint32_t flags4;
        volatile std::uint32_t syscall_usage;
        std::int32_t supervisor_device_asid;
        void* supervisor_svm_data;
        process_network_counters* network_counters;
        volatile std::uint32_t execution;
        void* thread_index_table;
#endif
#if LLSDK_BUILD >= 26200
        list_entry freeze_work_links;
#endif
#if LLSDK_BUILD >= 26300
        ex_push_lock ppm_policy_lock;
        std::uint32_t bam_ppm_policy;
#endif

        constexpr std::string_view image_name() const noexcept {
            std::size_t length = 0;
            while (length < sizeof(image_file_name) && image_file_name[length] != '\0') {
                ++length;
            }
            return {image_file_name, length};
        }

        alpc_port* exception_port() const noexcept {
            return reinterpret_cast<alpc_port*>(exception_port_value & ~0x7ull);
        }
    };

#if LLSDK_BUILD >= 26100
    static_assert(offsetof(eprocess, unique_process_id) == 0x1D0);
    static_assert(offsetof(eprocess, active_process_links) == 0x1D8);
    static_assert(offsetof(eprocess, token) == 0x248);
    static_assert(offsetof(eprocess, peb) == 0x2E0);
    static_assert(offsetof(eprocess, image_file_name) == 0x338);
    static_assert(offsetof(eprocess, vm) == 0x400);
    static_assert(offsetof(eprocess, protection) == 0x5FA);
    static_assert(offsetof(eprocess, mitigation_flags) == 0x750);
    static_assert(offsetof(eprocess, thread_index_table) == 0x800);
    static_assert(sizeof(eprocess) == 0x840);
#else
    static_assert(offsetof(eprocess, unique_process_id) == 0x440);
    static_assert(offsetof(eprocess, active_process_links) == 0x448);
    static_assert(offsetof(eprocess, token) == 0x4B8);
    static_assert(offsetof(eprocess, peb) == 0x550);
    static_assert(offsetof(eprocess, image_file_name) == 0x5A8);
    static_assert(offsetof(eprocess, vm) == 0x680);
    static_assert(offsetof(eprocess, protection) == 0x87A);
    static_assert(offsetof(eprocess, mitigation_flags) == 0x9D0);
#if LLSDK_BUILD >= 22000
    static_assert(sizeof(eprocess) == 0xB80);
#else
    static_assert(sizeof(eprocess) == 0xA40);
#endif
#endif
#endif
} // namespace win
