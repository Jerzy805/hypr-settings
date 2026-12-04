find_package(Catch2 3 QUIET)

if(NOT Catch2_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG        v3.5.4
    )
    FetchContent_MakeAvailable(Catch2)
    list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
endif()

add_executable(hs_tests
    sysinfo/os_release_test.cpp
    sysinfo/memory_test.cpp
    detail/string_utils_test.cpp
    sysinfo/cpu_test.cpp
    detail/file_utils_test.cpp
    sysinfo/uptime_test.cpp
    sysinfo/host_test.cpp
    sysinfo/pci_ids_test.cpp
    sysinfo/gpu_name_test.cpp
    sysinfo/uevent_test.cpp
    sysinfo/drm_card_test.cpp
    sysinfo/drm_device_test.cpp
    sysinfo/vram_test.cpp
    sysinfo/gpu_test.cpp
    sysinfo/dmi_test.cpp
)
target_link_libraries(hs_tests PRIVATE hs_core hs_warnings Catch2::Catch2WithMain)

include(Catch)
catch_discover_tests(hs_tests)