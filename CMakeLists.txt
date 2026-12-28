# SPDX-License-Identifier: MIT
# Copyright (C) 2026 SpeedUP PPC 1200 project
#
# powerpc.library (WarpOS interface) for the SpeedUP PPC 1200 card, built on Linux with vbcc, vasm and vlink.
#
#   cmake -S . -B build -DWARPOS_INCLUDE=<include directory of the WarpOS developer files>
#   cmake --build build
#
# Cache variables:
#   WARPOS_INCLUDE  include directory of the WarpOS developer material (WarpUP 5.1: fd/powerpc_lib.fd,
#                   clib/powerpc_protos.h, powerpc/). Not part of this repository. Required.
#   NDK_INCLUDE     AmigaOS NDK include directory (default: the one of /opt/amiga)
#   PPCLIB_OUT      where powerpc.library goes (default <build directory>/out)
#   PPCLIB_DEBUG    ON: progress messages on the serial port
#
# Needs in PATH: vc, vbccm68k, vbccppc, vasmm68k_mot, vasmppc_std, vlink; python3.
# The upstream makefile (makefiles/makefile, for a native Amiga build of the other cards) is left as it is.
# Can be used with add_subdirectory().
cmake_minimum_required(VERSION 3.16)
project(powerpc.library NONE)

set(WARPOS_INCLUDE "" CACHE PATH "Include directory of the WarpOS developer files")
set(NDK_INCLUDE "/opt/amiga/m68k-amigaos/ndk-include" CACHE PATH "AmigaOS NDK include directory")
set(PPCLIB_OUT "${CMAKE_CURRENT_BINARY_DIR}/out" CACHE PATH "Directory for powerpc.library")
option(PPCLIB_DEBUG "Progress messages on the serial port" OFF)

if(NOT EXISTS "${WARPOS_INCLUDE}/fd/powerpc_lib.fd")
    message(FATAL_ERROR "WarpOS developer files not found - set WARPOS_INCLUDE (needs fd/powerpc_lib.fd)")
endif()
foreach(tool vc vasmm68k_mot vasmppc_std vlink python3)
    find_program(PPCLIB_${tool} ${tool})
    if(NOT PPCLIB_${tool})
        message(FATAL_ERROR "${tool} not found in PATH")
    endif()
endforeach()

set(S "${CMAKE_CURRENT_SOURCE_DIR}")
set(B "${CMAKE_CURRENT_BINARY_DIR}")
set(O "${B}/o")
set(GEN "${B}/inc")
set(VBCC_DIR "${S}/buildsupport/vbcc")
set(ENV_VBCC ${CMAKE_COMMAND} -E env "VBCC=${VBCC_DIR}")
set(INC "-I${GEN}" "-I${VBCC_DIR}/include" "-I${NDK_INCLUDE}" "-I${WARPOS_INCLUDE}")
set(DEF -DSUP1200)
if(PPCLIB_DEBUG)
    list(APPEND DEF -DDEBUG)
endif()
file(GLOB HEADERS "${S}/*.h" "${S}/*.i")

# inline call headers that the vbcc target archive used to provide, made from the developer files
add_custom_command(
    OUTPUT "${GEN}/inline/powerpc_protos.h" "${GEN}/proto/powerpc.h"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${GEN}/inline" "${GEN}/proto" "${O}"
    COMMAND "${PPCLIB_python3}" -I "${S}/buildsupport/gen_vbcc_inline.py" "${WARPOS_INCLUDE}/fd/powerpc_lib.fd"
            "${WARPOS_INCLUDE}/clib/powerpc_protos.h" PowerPCBase "${GEN}/inline/powerpc_protos.h"
    COMMAND ${CMAKE_COMMAND} -E copy "${S}/buildsupport/proto_powerpc.h" "${GEN}/proto/powerpc.h"
    DEPENDS "${S}/buildsupport/gen_vbcc_inline.py" "${S}/buildsupport/proto_powerpc.h"
    VERBATIM)
set(GENERATED "${GEN}/inline/powerpc_protos.h" "${GEN}/proto/powerpc.h")

set(OBJECTS)
function(ppclib_object name source)
    add_custom_command(OUTPUT "${O}/${name}.o" COMMAND ${ARGN} -o "${O}/${name}.o" "${source}"
        WORKING_DIRECTORY "${S}" DEPENDS "${S}/${source}" ${HEADERS} ${GENERATED} VERBATIM)
endfunction()
foreach(f setupppc kernel supportppc)
    ppclib_object(${f}asm ${f}.s "${PPCLIB_vasmppc_std}" -quiet -many -mppc32 -mavec -Fhunk -DSUP1200=1)
    ppclib_object(${f} ${f}.c ${ENV_VBCC} "${PPCLIB_vc}" +warpos ${DEF} -c99 ${INC} -O2 -speed -c)
endforeach()
ppclib_object(functions68kasm functions68k.s "${PPCLIB_vasmm68k_mot}" -quiet "-I${NDK_INCLUDE}" "-I${WARPOS_INCLUDE}"
              -m68020up -Fhunk)
# vbcc 0.9g stops with an internal error on this file at -O2
ppclib_object(functionsppc functionsppc.c ${ENV_VBCC} "${PPCLIB_vc}" +warpos ${DEF} -c99 ${INC} -O1 -c)
foreach(f support68k functions68k libinit)
    ppclib_object(${f} ${f}.c ${ENV_VBCC} "${PPCLIB_vc}" ${DEF} -cpu=68030 -sc -cpp-comments -c99 ${INC} -nostdlib
                  -O2 -speed -c)
endforeach()

# The order is fixed: the start code walks the segment list 68k code -> PowerPC set-up -> kernel -> functions.
set(ORDER libinit functions68kasm functions68k support68k setupppcasm setupppc kernelasm kernel functionsppc
          supportppcasm supportppc)
set(OBJECT_FILES)
set(OBJECT_NAMES)
foreach(o ${ORDER})
    list(APPEND OBJECT_FILES "${O}/${o}.o")
    list(APPEND OBJECT_NAMES "${o}.o")
endforeach()
add_custom_command(
    OUTPUT "${PPCLIB_OUT}/powerpc.library"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${PPCLIB_OUT}"
    COMMAND ${ENV_VBCC} "${PPCLIB_vc}" -cpu=68030 -sc -nostdlib -o "${PPCLIB_OUT}/powerpc.library" ${OBJECT_NAMES}
    WORKING_DIRECTORY "${O}"
    DEPENDS ${OBJECT_FILES}
    COMMENT "powerpc.library"
    VERBATIM)
add_custom_target(powerpc_library ALL DEPENDS "${PPCLIB_OUT}/powerpc.library")
