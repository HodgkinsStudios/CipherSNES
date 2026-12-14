cmake_minimum_required(VERSION 3.20)
project(CipherSNES VERSION 0.3.2 LANGUAGES CXX)
include(GNUInstallDirs)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
    message(FATAL_ERROR "CipherSNES NEXT supports native Linux (Ubuntu) only")
endif()
option(CIPHERSNES_BUILD_GTK "Build Linux GTK3/SDL2 launcher" OFF)
option(CIPHERSNES_BUILD_DESKTOP "Build CipherNES-style native Linux desktop" ON)
option(CIPHERSNES_BUILD_X11 "Build legacy Linux X11 launcher" OFF)
option(CIPHERSNES_BUILD_SHARED "Build shared core in addition to static core" OFF)

find_package(LibArchive REQUIRED)
file(GLOB CORE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/backend/core/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/backend/util/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/core/*.cpp")

add_library(CipherSNESCore STATIC ${CORE_SOURCES})
target_include_directories(CipherSNESCore PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_link_libraries(CipherSNESCore PUBLIC LibArchive::LibArchive)
set_target_properties(CipherSNESCore PROPERTIES POSITION_INDEPENDENT_CODE ON)

if(CIPHERSNES_BUILD_SHARED)
    add_library(CipherSNESCoreShared SHARED ${CORE_SOURCES})
    target_include_directories(CipherSNESCoreShared PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
    target_link_libraries(CipherSNESCoreShared PRIVATE LibArchive::LibArchive)
    set_target_properties(CipherSNESCoreShared PROPERTIES OUTPUT_NAME CipherSNESCore)
    install(TARGETS CipherSNESCoreShared LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()

if(CIPHERSNES_BUILD_DESKTOP)
    add_executable(CipherSNES src/desktop/main.cpp)
    target_link_libraries(CipherSNES PRIVATE CipherSNESCore ${CMAKE_DL_LIBS})
    install(TARGETS CipherSNES RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()

if(CIPHERSNES_BUILD_X11)
    find_package(X11 REQUIRED)
    add_executable(CipherSNES-X11 src/frontend_x11.cpp)
    target_include_directories(CipherSNES-X11 PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
    target_link_libraries(CipherSNES-X11 PRIVATE CipherSNESCore X11::X11 ${CMAKE_DL_LIBS})
    add_executable(CipherSNES-NativePicker src/frontend_native_picker.cpp)
    target_link_libraries(CipherSNES-NativePicker PRIVATE ${CMAKE_DL_LIBS})
    install(TARGETS CipherSNES-X11 CipherSNES-NativePicker RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()

if(CIPHERSNES_BUILD_GTK)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(GTK3 REQUIRED IMPORTED_TARGET gtk+-3.0)
    pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
    file(GLOB GTK_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/frontend/*.cpp")
    add_executable(CipherSNES-GTK ${GTK_SOURCES})
    target_include_directories(CipherSNES-GTK PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
    target_link_libraries(CipherSNES-GTK PRIVATE CipherSNESCore PkgConfig::GTK3 PkgConfig::SDL2)
    install(TARGETS CipherSNES-GTK RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()

install(TARGETS CipherSNESCore ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(FILES assets/CipherSNES_icon.png assets/CipherSNES_about.ppm
    DESTINATION ${CMAKE_INSTALL_DATADIR}/ciphersnes)
install(FILES assets/CipherSNES_icon_256.png
    DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/256x256/apps
    RENAME io.github.HodgkinsStudios.CipherSNES.png)
install(FILES packaging/io.github.HodgkinsStudios.CipherSNES.desktop
    DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
install(FILES packaging/io.github.HodgkinsStudios.CipherSNES.metainfo.xml
    DESTINATION ${CMAKE_INSTALL_DATADIR}/metainfo)

# Minimal Linux synthetic ROM regression. Generates its own test data.
include(CTest)
if(BUILD_TESTING)
    add_executable(CipherSNES-PortableSmoke tests/portable_smoke.cpp)
    target_link_libraries(CipherSNES-PortableSmoke PRIVATE CipherSNESCore)
    add_test(NAME CipherSNES-portable-rom-and-zip COMMAND CipherSNES-PortableSmoke)
    set_tests_properties(CipherSNES-portable-rom-and-zip PROPERTIES TIMEOUT 90)
endif()

if(BUILD_TESTING)
    add_executable(CipherSNES-DesktopFeatures tests/desktop_features.cpp)
    target_link_libraries(CipherSNES-DesktopFeatures PRIVATE CipherSNESCore ${CMAKE_DL_LIBS})
    add_test(NAME CipherSNES-desktop-features COMMAND CipherSNES-DesktopFeatures)
    set_tests_properties(CipherSNES-desktop-features PROPERTIES TIMEOUT 90)
    add_executable(CipherSNES-DiagnosticProbe tools/diagnostic_probe.cpp)
    target_link_libraries(CipherSNES-DiagnosticProbe PRIVATE CipherSNESCore)
endif()

if(BUILD_TESTING)
    add_executable(CipherSNES-CoreTimingLoader tests/core_timing_loader.cpp)
    target_link_libraries(CipherSNES-CoreTimingLoader PRIVATE CipherSNESCore)
    add_test(NAME CipherSNES-core-timing-loader COMMAND CipherSNES-CoreTimingLoader)
endif()

if(BUILD_TESTING)
    add_executable(CipherSNES-Cx4Execution tests/cx4_execution.cpp)
    target_link_libraries(CipherSNES-Cx4Execution PRIVATE CipherSNESCore)
    add_test(NAME CipherSNES-cx4-execution COMMAND CipherSNES-Cx4Execution)
endif()

if(BUILD_TESTING)
    add_executable(CipherSNES-ControllerAutoread tests/controller_autoread.cpp)
    target_link_libraries(CipherSNES-ControllerAutoread PRIVATE CipherSNESCore)
    add_test(NAME CipherSNES-controller-autoread COMMAND CipherSNES-ControllerAutoread)
endif()

if(BUILD_TESTING)
    add_executable(CipherSNES-Upd96050Execution tests/upd96050_execution.cpp)
    target_link_libraries(CipherSNES-Upd96050Execution PRIVATE CipherSNESCore)
    add_test(NAME CipherSNES-upd96050-execution COMMAND CipherSNES-Upd96050Execution)
endif()

if(BUILD_TESTING)
    add_executable(CipherSNES-PowerFestBoard tests/powerfest_board.cpp)
    target_link_libraries(CipherSNES-PowerFestBoard PRIVATE CipherSNESCore)
    add_test(NAME CipherSNES-powerfest-board COMMAND CipherSNES-PowerFestBoard)
endif()

if(BUILD_TESTING)
    add_executable(CipherSNES-ST010Board tests/st010_board.cpp)
    target_link_libraries(CipherSNES-ST010Board PRIVATE CipherSNESCore)
    add_test(NAME CipherSNES-st010-board COMMAND CipherSNES-ST010Board)
endif()

if(BUILD_TESTING)
    add_executable(CipherSNES-XBandBoard tests/xband_board.cpp)
    target_link_libraries(CipherSNES-XBandBoard PRIVATE CipherSNESCore)
    add_test(NAME CipherSNES-xband-board COMMAND CipherSNES-XBandBoard)
endif()

if(BUILD_TESTING)
    add_executable(CipherSNES-StatePpuBrightness tests/state_ppu_brightness.cpp)
    target_link_libraries(CipherSNES-StatePpuBrightness PRIVATE CipherSNESCore)
    add_test(NAME CipherSNES-state-ppu-brightness COMMAND CipherSNES-StatePpuBrightness)
endif()

if(BUILD_TESTING)
    add_executable(CipherSNES-SpcBusOrder tests/spc_bus_order.cpp)
    target_link_libraries(CipherSNES-SpcBusOrder PRIVATE CipherSNESCore)
    add_test(NAME CipherSNES-spc-bus-order COMMAND CipherSNES-SpcBusOrder)
endif()

if(BUILD_TESTING)
    add_executable(CipherSNES-FrontendRewind tests/frontend_rewind.cpp)
    add_test(NAME CipherSNES-frontend-rewind COMMAND CipherSNES-FrontendRewind)
endif()

if(BUILD_TESTING)
    add_executable(CipherSNES-SpcAccessTiming tests/spc_access_timing.cpp)
    target_link_libraries(CipherSNES-SpcAccessTiming PRIVATE CipherSNESCore)
    add_test(NAME CipherSNES-spc-access-timing COMMAND CipherSNES-SpcAccessTiming)
endif()

if(BUILD_TESTING)
    add_executable(CipherSNES-SpcControlTiming tests/spc_control_timing.cpp)
    target_link_libraries(CipherSNES-SpcControlTiming PRIVATE CipherSNESCore)
    add_test(NAME CipherSNES-spc-control-timing COMMAND CipherSNES-SpcControlTiming)
endif()

if(BUILD_TESTING)
    add_executable(CipherSNES-DspEchoMath tests/dsp_echo_math.cpp)
    target_link_libraries(CipherSNES-DspEchoMath PRIVATE CipherSNESCore)
    add_test(NAME CipherSNES-dsp-echo-math COMMAND CipherSNES-DspEchoMath)
endif()

if(BUILD_TESTING)
    add_executable(CipherSNES-DspEnvelopeModes tests/dsp_envelope_modes.cpp)
    target_link_libraries(CipherSNES-DspEnvelopeModes PRIVATE CipherSNESCore)
    add_test(NAME CipherSNES-dsp-envelope-modes COMMAND CipherSNES-DspEnvelopeModes)
endif()

if(BUILD_TESTING)
    add_executable(CipherSNES-DspEnvelopeLatch tests/dsp_envelope_latch.cpp)
    target_link_libraries(CipherSNES-DspEnvelopeLatch PRIVATE CipherSNESCore)
    add_test(NAME CipherSNES-dsp-envelope-latch COMMAND CipherSNES-DspEnvelopeLatch)
endif()

if(BUILD_TESTING)
    add_executable(CipherSNES-Sa1HostOpenBus tests/sa1_host_open_bus.cpp)
    target_link_libraries(CipherSNES-Sa1HostOpenBus PRIVATE CipherSNESCore)
    add_test(NAME CipherSNES-sa1-host-open-bus COMMAND CipherSNES-Sa1HostOpenBus)
endif()

if(BUILD_TESTING)
    add_executable(CipherSNES-DspEnvelopeState tests/dsp_envelope_state.cpp)
    target_link_libraries(CipherSNES-DspEnvelopeState PRIVATE CipherSNESCore)
    add_test(NAME CipherSNES-dsp-envelope-state COMMAND CipherSNES-DspEnvelopeState)
endif()

if(BUILD_TESTING)
    add_executable(CipherSNES-CpuMemoryPhases tests/cpu_memory_phases.cpp)
    target_link_libraries(CipherSNES-CpuMemoryPhases PRIVATE CipherSNESCore)
    add_test(NAME CipherSNES-cpu-memory-phases COMMAND CipherSNES-CpuMemoryPhases)
endif()

if(BUILD_TESTING)
    add_executable(CipherSNES-CpuIrqMask tests/cpu_irq_mask.cpp)
    target_link_libraries(CipherSNES-CpuIrqMask PRIVATE CipherSNESCore)
    add_test(NAME CipherSNES-cpu-irq-mask COMMAND CipherSNES-CpuIrqMask)
endif()

if(BUILD_TESTING)
    add_executable(CipherSNES-CpuInterruptEntry tests/cpu_interrupt_entry.cpp)
    target_link_libraries(CipherSNES-CpuInterruptEntry PRIVATE CipherSNESCore)
    add_test(NAME CipherSNES-cpu-interrupt-entry COMMAND CipherSNES-CpuInterruptEntry)
endif()
