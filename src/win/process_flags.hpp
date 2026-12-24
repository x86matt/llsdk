#pragma once

#include "version.hpp"

#include <cstdint>

#if LLSDK_BUILD

namespace win {
    namespace process_flags {
        enum : std::uint32_t {
            create_reported = 1u << 0,
            no_debug_inherit = 1u << 1,
            process_exiting = 1u << 2,
            process_delete = 1u << 3,
            manage_executable_memory_writes = 1u << 4,
            vm_deleted = 1u << 5,
            outswap_enabled = 1u << 6,
            outswapped = 1u << 7,
            fail_fast_on_commit_fail = 1u << 8,
            wow64_va_space_4gb = 1u << 9,
            address_space_initialized_mask = 0x3u << 10,
            address_space_initialized_shift = 10,
            set_timer_resolution = 1u << 12,
            break_on_termination = 1u << 13,
            deprioritize_views = 1u << 14,
            write_watch = 1u << 15,
            process_in_session = 1u << 16,
            override_address_space = 1u << 17,
            has_address_space = 1u << 18,
            launch_prefetched = 1u << 19,
#if LLSDK_BUILD < 22621
            background = 1u << 20,
#endif
            vm_top_down = 1u << 21,
            image_notify_done = 1u << 22,
            pde_update_needed = 1u << 23,
            vdm_allowed = 1u << 24,
            process_rundown = 1u << 25,
            process_inserted = 1u << 26,
            default_io_priority_mask = 0x7u << 27,
            default_io_priority_shift = 27,
            process_self_delete = 1u << 30,
            set_timer_resolution_link = 1u << 31,
        };
    } // namespace process_flags

    namespace process_flags2 {
        enum : std::uint32_t {
            job_not_really_active = 1u << 0,
            accounting_folded = 1u << 1,
            new_process_reported = 1u << 2,
            exit_process_reported = 1u << 3,
            report_commit_changes = 1u << 4,
            last_report_memory = 1u << 5,
            force_wake_charge = 1u << 6,
            cross_session_create = 1u << 7,
            needs_handle_rundown = 1u << 8,
            ref_trace_enabled = 1u << 9,
            pico_created = 1u << 10,
            empty_job_evaluated = 1u << 11,
            default_page_priority_mask = 0x7u << 12,
            default_page_priority_shift = 12,
            primary_token_frozen = 1u << 15,
            process_verifier_target = 1u << 16,
            restrict_set_thread_context = 1u << 17,
            affinity_permanent = 1u << 18,
            affinity_update_enable = 1u << 19,
            propagate_node = 1u << 20,
            explicit_affinity = 1u << 21,
#if LLSDK_BUILD < 26100
            process_execution_state_mask = 0x3u << 22,
            process_execution_state_shift = 22,
#endif
            enable_read_vm_logging = 1u << 24,
            enable_write_vm_logging = 1u << 25,
            fatal_access_termination_requested = 1u << 26,
            disable_system_allowed_cpu_set = 1u << 27,
#if LLSDK_BUILD < 26100
            process_state_change_request_mask = 0x3u << 28,
            process_state_change_request_shift = 28,
            process_state_change_in_progress = 1u << 30,
#endif
            in_private = 1u << 31,
        };
    } // namespace process_flags2

    namespace process_flags3 {
        enum : std::uint32_t {
            minimal = 1u << 0,
            replacing_page_root = 1u << 1,
            crashed = 1u << 2,
            job_vads_are_tracked = 1u << 3,
            vad_tracking_disabled = 1u << 4,
            auxiliary_process = 1u << 5,
            subsystem_process = 1u << 6,
            indirect_cpu_sets = 1u << 7,
            relinquished_commit = 1u << 8,
            high_graphics_priority = 1u << 9,
            commit_fail_logged = 1u << 10,
            reserve_fail_logged = 1u << 11,
            system_process = 1u << 12,
#if LLSDK_BUILD < 26100
            hide_image_base_addresses = 1u << 13,
#else
            all_images_at_base_pristine_base = 1u << 13,
#endif
            address_policy_frozen = 1u << 14,
            process_first_resume = 1u << 15,
            foreground_external = 1u << 16,
            foreground_system = 1u << 17,
            high_memory_priority = 1u << 18,
            enable_process_suspend_resume_logging = 1u << 19,
            enable_thread_suspend_resume_logging = 1u << 20,
            security_domain_changed = 1u << 21,
            security_freeze_complete = 1u << 22,
            vm_processor_host = 1u << 23,
            vm_processor_host_transition = 1u << 24,
            alt_syscall = 1u << 25,
            timer_resolution_ignore = 1u << 26,
            disallow_user_terminate = 1u << 27,
#if LLSDK_BUILD >= 22000
            enable_process_remote_exec_protect_vm_logging = 1u << 28,
            enable_process_local_exec_protect_vm_logging = 1u << 29,
#endif
#if LLSDK_BUILD >= 22621
            memory_compression_process = 1u << 30,
#endif
#if LLSDK_BUILD >= 26100
            enable_process_impersonation_logging = 1u << 31,
#endif
        };
    } // namespace process_flags3

#if LLSDK_BUILD >= 26100
    namespace process_flags4 {
        enum : std::uint32_t {
            thread_was_active = 1u << 0,
            minimal_terminate = 1u << 1,
            image_expansion_disable = 1u << 2,
            session_first_process = 1u << 3,
        };
    } // namespace process_flags4
#endif

    namespace mitigation_flags {
        enum : std::uint32_t {
            control_flow_guard_enabled = 1u << 0,
            control_flow_guard_export_suppression_enabled = 1u << 1,
            control_flow_guard_strict = 1u << 2,
            disallow_stripped_images = 1u << 3,
            force_relocate_images = 1u << 4,
            high_entropy_aslr_enabled = 1u << 5,
            stack_randomization_disabled = 1u << 6,
            extension_point_disable = 1u << 7,
            disable_dynamic_code = 1u << 8,
            disable_dynamic_code_allow_opt_out = 1u << 9,
            disable_dynamic_code_allow_remote_downgrade = 1u << 10,
            audit_disable_dynamic_code = 1u << 11,
            disallow_win32k_system_calls = 1u << 12,
            audit_disallow_win32k_system_calls = 1u << 13,
            enable_filtered_win32k_apis = 1u << 14,
            audit_filtered_win32k_apis = 1u << 15,
            disable_non_system_fonts = 1u << 16,
            audit_non_system_font_loading = 1u << 17,
            prefer_system32_images = 1u << 18,
            prohibit_remote_image_map = 1u << 19,
            audit_prohibit_remote_image_map = 1u << 20,
            prohibit_low_il_image_map = 1u << 21,
            audit_prohibit_low_il_image_map = 1u << 22,
            signature_mitigation_opt_in = 1u << 23,
            audit_block_non_microsoft_binaries = 1u << 24,
            audit_block_non_microsoft_binaries_allow_store = 1u << 25,
            loader_integrity_continuity_enabled = 1u << 26,
            audit_loader_integrity_continuity = 1u << 27,
            enable_module_tampering_protection = 1u << 28,
            enable_module_tampering_protection_no_inherit = 1u << 29,
            restrict_indirect_branch_prediction = 1u << 30,
            isolate_security_domain = 1u << 31,
        };
    } // namespace mitigation_flags

    namespace mitigation_flags2 {
        enum : std::uint32_t {
            enable_export_address_filter = 1u << 0,
            audit_export_address_filter = 1u << 1,
            enable_export_address_filter_plus = 1u << 2,
            audit_export_address_filter_plus = 1u << 3,
            enable_rop_stack_pivot = 1u << 4,
            audit_rop_stack_pivot = 1u << 5,
            enable_rop_caller_check = 1u << 6,
            audit_rop_caller_check = 1u << 7,
            enable_rop_sim_exec = 1u << 8,
            audit_rop_sim_exec = 1u << 9,
            enable_import_address_filter = 1u << 10,
            audit_import_address_filter = 1u << 11,
            disable_page_combine = 1u << 12,
            speculative_store_bypass_disable = 1u << 13,
            cet_user_shadow_stacks = 1u << 14,
            audit_cet_user_shadow_stacks = 1u << 15,
            audit_cet_user_shadow_stacks_logged = 1u << 16,
            user_cet_set_context_ip_validation = 1u << 17,
            audit_user_cet_set_context_ip_validation = 1u << 18,
            audit_user_cet_set_context_ip_validation_logged = 1u << 19,
            cet_user_shadow_stacks_strict_mode = 1u << 20,
            block_non_cet_binaries = 1u << 21,
            block_non_cet_binaries_non_ehcont = 1u << 22,
            audit_block_non_cet_binaries = 1u << 23,
            audit_block_non_cet_binaries_logged = 1u << 24,
#if LLSDK_BUILD >= 22000
            xtended_control_flow_guard = 1u << 25,
            audit_xtended_control_flow_guard = 1u << 26,
            pointer_auth_user_ip = 1u << 27,
            audit_pointer_auth_user_ip = 1u << 28,
            audit_pointer_auth_user_ip_logged = 1u << 29,
#endif
            cet_dynamic_apis_out_of_proc_only = 1u << 30,
            user_cet_set_context_ip_validation_relaxed_mode = 1u << 31,
        };
    } // namespace mitigation_flags2

#if LLSDK_BUILD >= 22621
    namespace mitigation_flags3 {
        enum : std::uint32_t {
            restrict_core_sharing = 1u << 0,
#if LLSDK_BUILD >= 22631
            disallow_fsctl_system_calls = 1u << 1,
            audit_disallow_fsctl_system_calls = 1u << 2,
#endif
        };
    } // namespace mitigation_flags3
#endif

#if LLSDK_BUILD >= 26100
    namespace syscall_usage {
        enum : std::uint32_t {
            system_module_information = 1u << 0,
            system_module_information_ex = 1u << 1,
            system_locks_information = 1u << 2,
            system_stack_trace_information = 1u << 3,
            system_handle_information = 1u << 4,
            system_extended_handle_information = 1u << 5,
            system_object_information = 1u << 6,
            system_big_pool_information = 1u << 7,
            system_extended_process_information = 1u << 8,
            system_session_process_information = 1u << 9,
            system_memory_topology_information = 1u << 10,
            system_memory_channel_information = 1u << 11,
            system_platform_binary_information = 1u << 13,
            system_firmware_table_information = 1u << 14,
            system_boot_metadata_information = 1u << 15,
            system_whea_ipmi_hardware_information = 1u << 16,
            system_superfetch_prefetch = 1u << 17,
            system_superfetch_pfn_query = 1u << 18,
            system_superfetch_priv_source_query = 1u << 19,
            system_superfetch_memory_list_query = 1u << 20,
            system_superfetch_memory_ranges_query = 1u << 21,
            system_superfetch_pfn_set_priority = 1u << 22,
            system_superfetch_move_pages = 1u << 23,
            system_superfetch_pfn_set_page_heat = 1u << 24,
            sys_dbg_get_triage_dump = 1u << 25,
            sys_dbg_get_live_kernel_dump = 1u << 26,
        };
    } // namespace syscall_usage
#endif

    namespace kprocess_flags {
        enum : std::uint32_t {
            auto_alignment = 1u << 0,
            disable_boost = 1u << 1,
            disable_quantum = 1u << 2,
            deep_freeze = 1u << 3,
            timer_virtualization = 1u << 4,
            check_stack_extents = 1u << 5,
            cache_isolation_enabled = 1u << 6,
#if LLSDK_BUILD < 22000
            ppm_policy_mask = 0x7u << 7,
            ppm_policy_shift = 7,
#else
            ppm_policy_mask = 0xFu << 7,
            ppm_policy_shift = 7,
#endif
#if LLSDK_BUILD < 22000
            va_space_deleted = 1u << 10,
#else
            va_space_deleted = 1u << 11,
            multi_group = 1u << 12,
#endif
#if LLSDK_BUILD >= 26100
            foreground_process = 1u << 13,
#endif
        };
    } // namespace kprocess_flags

    namespace secure_state {
        enum : std::uint32_t {
            secure_process = 1u << 0,
#if LLSDK_BUILD >= 26100
            trusted_app = 1u << 1,
#endif
        };
    } // namespace secure_state

    namespace execute_options {
        enum : std::uint32_t {
            execute_disable = 1u << 0,
            execute_enable = 1u << 1,
            disable_thunk_emulation = 1u << 2,
            permanent = 1u << 3,
            execute_dispatch_enable = 1u << 4,
            image_dispatch_enable = 1u << 5,
            disable_exception_chain_validation = 1u << 6,
        };
    } // namespace execute_options

#if LLSDK_BUILD >= 26100
    namespace process_execution {
        enum : std::uint32_t {
            transition_in_progress = 1u << 0,
            current_frozen = 1u << 16,
            current_swapped = 1u << 17,
            current_graphics_freeze_optimized = 1u << 18,
            requested_frozen = 1u << 24,
            requested_swapped = 1u << 25,
            requested_graphics_freeze_optimized = 1u << 26,
        };
    } // namespace process_execution
#endif
} // namespace win

#endif
