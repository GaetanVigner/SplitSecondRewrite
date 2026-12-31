# splitsecond - ReXGlue Recompiled Project
#
# SDK boilerplate lives in generated/rexglue.cmake.

cmake_minimum_required(VERSION 3.25)
project(splitsecond LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(generated/rexglue.cmake)


# Sources
set(SPLITSECOND_SOURCES
    src/main.cpp
    src/any360_graphics.cpp
    src/any360_system.cpp
    src/glyph_pages_bridge.cpp
)

if(WIN32)
    add_executable(splitsecond WIN32 ${SPLITSECOND_SOURCES})
else()
    add_executable(splitsecond ${SPLITSECOND_SOURCES})
endif()

rexglue_setup_target(splitsecond)

# Any360 (github.com/GaetanVigner/Any360): its layers built from its checkout with this toolchain; the GPU goes
# through them with --any360_gpu=true (src/any360_graphics.cpp), the system calls with --any360_sys_groups=...
# (src/any360_system.cpp).
set(SPLITSECOND_ANY360_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../Any360" CACHE PATH "Any360 checkout")
add_subdirectory("${SPLITSECOND_ANY360_DIR}/layer/sys" any360 EXCLUDE_FROM_ALL)
target_link_libraries(splitsecond PRIVATE any360_host_rexglue)
# SKIPPER.DLL and SPLITSECOND1.DLL (their targets come from generated/rexglue.cmake) call the system as the executable
# does: their imports forward to its overrides.
any360_bind_module_targets(splitsecond)
# The C runtime functions Any360 has natives for, found in each module's generated code by their instructions (Any360's
# tools/xdk_crt.py) and bound at build time. No module has fibers, so no any360_bind_xapi_fibers.
any360_bind_xdk_crt(splitsecond "${CMAKE_CURRENT_SOURCE_DIR}/generated/default")
any360_bind_xdk_crt(splitsecond_skipper "${CMAKE_CURRENT_SOURCE_DIR}/generated/skipper" MODULE)
any360_bind_xdk_crt(splitsecond_splitsecond1 "${CMAKE_CURRENT_SOURCE_DIR}/generated/splitsecond1" MODULE)
# The D3D GPU wait step of both modules (SPLITSECOND1.DLL 0x888E0A70, SKIPPER.DLL 0x9804B778; the executable has none)
# on Any360's native: it sleeps until the GPU moves on instead of spinning (--any360_d3d_wait_sleep).
any360_bind_d3d_gpu_wait(splitsecond_splitsecond1 "${CMAKE_CURRENT_SOURCE_DIR}/generated/splitsecond1" MODULE)
any360_bind_d3d_gpu_wait(splitsecond_skipper "${CMAKE_CURRENT_SOURCE_DIR}/generated/skipper" MODULE)
# The game module's other XDK library functions, and its D3D device layout, which the build writes from Any360's
# titles/splitsecond/d3d_layout.json (tools/d3d_layout_header.py).
target_sources(splitsecond_splitsecond1 PRIVATE src/splitsecond1_xdk_natives.cpp src/splitsecond1_glyph_trace.cpp src/splitsecond1_frame_trace.cpp
    src/splitsecond1_glyphs.cpp)
# The adapter hands its glyph pages to the executable (src/glyph_pages_bridge.cpp): a module reaches only what Any360's
# module bridge forwards.
any360_d3d_layout(splitsecond_splitsecond1 splitsecond "${CMAKE_CURRENT_SOURCE_DIR}/generated/splitsecond1")
set_source_files_properties(src/splitsecond1_xdk_natives.cpp TARGET_DIRECTORY splitsecond_splitsecond1
                            PROPERTIES SKIP_PRECOMPILE_HEADERS ON)

# -DSPLITSECOND_ASAN=ON: AddressSanitizer over Any360's layers and this glue (not the recompiled title), to catch heap
# corruption where it happens.
option(SPLITSECOND_ASAN "AddressSanitizer over Any360 and the glue" OFF)
if(SPLITSECOND_ASAN)
  foreach(_asan_target splitsecond any360_gfx any360_gfx_vulkan any360_host_rexglue any360_sys any360_sys_ppc any360_xenos_shader)
    if(TARGET ${_asan_target})
      target_compile_options(${_asan_target} PRIVATE -fsanitize=address)
      # Mixed with uninstrumented objects (the title, the runtime): no STL container annotations.
      target_compile_definitions(${_asan_target} PRIVATE _DISABLE_STL_ANNOTATION _DISABLE_STRING_ANNOTATION _DISABLE_VECTOR_ANNOTATION)
    endif()
  endforeach()
  target_link_options(splitsecond PRIVATE -fsanitize=address)
endif()

# Line tables for Any360's code and a PDB for the executable (the recompiled title's line tables come from
# REXGLUE_RECOMP_DEBUG_INFO): profiles (any360_gpu_profile) symbolized with llvm-symbolizer.
foreach(_any360_target any360_gfx any360_gfx_vulkan any360_host_rexglue any360_sys any360_xenos_shader)
  if(TARGET ${_any360_target})
    # CodeView and the PDB are the Windows (COFF) link's; line tables everywhere.
    target_compile_options(${_any360_target} PRIVATE -gline-tables-only $<$<PLATFORM_ID:Windows>:-gcodeview>)
  endif()
endforeach()
if(WIN32)
  target_link_options(splitsecond PRIVATE "-Wl,/DEBUG")
endif()

# The runtime next to the executable (its RUNPATH is $ORIGIN); build.ps1 does it on Windows.
if(NOT WIN32)
  # SPLITSECOND1.DLL's adapter finds the glyph pages bridge in the executable by name (dlsym).
  set_target_properties(splitsecond PROPERTIES ENABLE_EXPORTS ON)
  target_link_libraries(splitsecond_splitsecond1 PRIVATE ${CMAKE_DL_LIBS})
  foreach(_rex_lib rex::runtime rex::gpu-xenos)
    if(TARGET ${_rex_lib})
      add_custom_command(TARGET splitsecond POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:${_rex_lib}> $<TARGET_FILE_DIR:splitsecond>
        VERBATIM)
    endif()
  endforeach()
endif()

# The pad prompts on Any360's glyph sets (src/splitsecond1_glyphs.cpp, --splitsecond_glyphs): the sets copied beside the
# executable.
any360_copy_glyphs(splitsecond)

# The executable's export the game module looks up by name (src/glyph_pages_bridge.h) is in its export table. Reads the
# file only: no launch, no GPU.
enable_testing()
if(WIN32)
  get_filename_component(_compiler_dir "${CMAKE_CXX_COMPILER}" DIRECTORY)
  find_program(SPLITSECOND_SYMBOL_TOOL llvm-readobj HINTS "${_compiler_dir}" REQUIRED)
else()
  set(SPLITSECOND_SYMBOL_TOOL "${CMAKE_NM}")
endif()
add_test(NAME splitsecond_glyph_pages_export
  COMMAND ${CMAKE_COMMAND} "-DTOOL=${SPLITSECOND_SYMBOL_TOOL}" "-DBINARY=$<TARGET_FILE:splitsecond>"
    -P "${CMAKE_CURRENT_SOURCE_DIR}/tools/check_export.cmake")
