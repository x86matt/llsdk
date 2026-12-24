#pragma once

#include "ntstatus.hpp"
#include "types.hpp"

#include <cstdint>

namespace win {
    struct device_object;
    struct driver_object;
    struct fast_io_dispatch;
    struct irp;

    using driver_add_device = ntstatus(driver_object* driver, device_object* physical_device);
    using driver_dispatch = ntstatus(device_object* device, irp* request);
    using driver_initialize = ntstatus(driver_object* driver, unicode_string* registry_path);
    using driver_start_io = void(device_object* device, irp* request);
    using driver_unload = void(driver_object* driver);

    struct driver_extension {
        win::driver_object* driver_object;
        driver_add_device* add_device;
        std::uint32_t count;
        unicode_string service_key_name;
    };

    struct driver_object {
        std::int16_t type;
        std::int16_t size;
        win::device_object* device_object;
        std::uint32_t flags;
        void* driver_start;
        std::uint32_t driver_size;
        void* driver_section;
        win::driver_extension* driver_extension;
        unicode_string driver_name;
        unicode_string* hardware_database;
        win::fast_io_dispatch* fast_io_dispatch;
        driver_initialize* driver_init;
        win::driver_start_io* driver_start_io;
        win::driver_unload* driver_unload;
        driver_dispatch* major_function[28];
    };

    static_assert(sizeof(driver_extension) == 0x28);
    static_assert(sizeof(driver_object) == 0x150);
} // namespace win
