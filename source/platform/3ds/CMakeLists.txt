# Hybrid Heaven: Recompiled for the Nintendo 3DS (rt64-3ds).
cmake_minimum_required(VERSION 3.20)
project(HybridHeaven3DS LANGUAGES C CXX ASM)

set(HH_ROOT "${CMAKE_CURRENT_LIST_DIR}/../..")
set(RT64_3DS_DIR "${HH_ROOT}/lib/rt64-3ds" CACHE PATH "rt64-3ds checkout")
set(RT64_3DS_NMR_DIR "${HH_ROOT}/lib/N64ModernRuntime")
option(HH_GPR32 "32-bit N64 registers" ON)
if(HH_GPR32)
    add_compile_definitions(RECOMP_GPR32=1)
endif()
add_subdirectory("${RT64_3DS_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/rt64-3ds")
if(HH_GPR32)
    rt64_3ds_check_gpr32("${HH_ROOT}/RecompiledFuncs" "${HH_ROOT}/RecompiledFuncs")
endif()

file(GLOB FUNC_SOURCES CONFIGURE_DEPENDS "${HH_ROOT}/RecompiledFuncs/*.c")
add_library(RecompiledFuncs STATIC ${FUNC_SOURCES})
target_include_directories(RecompiledFuncs PRIVATE
    "${HH_ROOT}/RecompiledFuncs" "${CMAKE_CURRENT_LIST_DIR}"
    "${RT64_3DS_NMR_DIR}/N64Recomp/include" "${RT64_3DS_NMR_DIR}/ultramodern/include" "${RT64_3DS_NMR_DIR}/librecomp/include")
target_compile_options(RecompiledFuncs PRIVATE
    -O2 -fno-strict-aliasing -w -Wno-implicit-function-declaration -Wno-error=implicit-function-declaration
    -include "${CMAKE_CURRENT_LIST_DIR}/hh_host_protos.h")

add_executable(HybridHeaven3DS
    main_3ds.cpp
    recomp_api_3ds.cpp
    sections.cpp
    si_pak.cpp
    controller_pak.cpp
    spin_yield.cpp
    libultra_stubs.cpp
    "${HH_ROOT}/RecompiledFuncs/aspMain_rsp.cpp")
target_include_directories(HybridHeaven3DS PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}" "${HH_ROOT}/RecompiledFuncs"
    "${RT64_3DS_NMR_DIR}/N64Recomp/include" "${RT64_3DS_NMR_DIR}/thirdparty")
target_compile_options(HybridHeaven3DS PRIVATE -O2 -Wno-unused-parameter)
set_source_files_properties("${HH_ROOT}/RecompiledFuncs/aspMain_rsp.cpp" PROPERTIES COMPILE_OPTIONS "-O3;-fno-strict-aliasing")
target_link_libraries(HybridHeaven3DS PRIVATE
    recomp_3ds rt64_3ds RecompiledFuncs ultramodern librecomp citro3d ctru m)
target_link_options(HybridHeaven3DS PRIVATE "-Wl,-Map,${CMAKE_CURRENT_BINARY_DIR}/HybridHeaven3DS.map")

set(HH_TITLE "Hybrid Heaven")
set(HH_DESCRIPTION "Hybrid Heaven for 3DS - native port")
add_3dsx(HybridHeaven3DS TITLE "${HH_TITLE}" DESCRIPTION "${HH_DESCRIPTION}"
         ICON "${CMAKE_CURRENT_LIST_DIR}/icon.png")
include("${RT64_3DS_DIR}/cmake/Cia.cmake")
add_cia(HybridHeaven3DS RSF "${RT64_3DS_DIR}/cia/template.rsf" TITLE "${HH_TITLE}" PRODUCT "HYBRIDHVN-3DS" UNIQUEID 0xF4848
        ICON "${CMAKE_CURRENT_LIST_DIR}/icon.png" DESCRIPTION "${HH_DESCRIPTION}"
        BANNER_CGFX "${CMAKE_CURRENT_LIST_DIR}/banner.cgfx" BANNER_WAV "${CMAKE_CURRENT_LIST_DIR}/banner.wav"
        OLD3DS_MODE 80MB)
