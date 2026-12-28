# SPDX-License-Identifier: MIT
# Copyright (C) 2026 SpeedUP PPC 1200 project
#
# powerpc.library for the SpeedUP PPC cards: the WarpOS front end of ppccore.library
# (frontend/powerpc_frontend.c), built with m68k-amigaos-gcc.
#
#   cmake -S . -B build && cmake --build build
#
# Cache variables:
#   M68K_BIN     directory with m68k-amigaos-gcc (default /opt/amiga/bin)
#   PPCLIB_OUT   where powerpc.library goes (default <build directory>/out)
#
# The kernel sources in the top directory of this repository are the upstream ones with the changes made
# for this card up to 2026-12-28; they are no longer built from here - the kernel for the card lives in
# ppccore.library (https://github.com/geosone/ppccore.library). The upstream makefile is left as it is.
# Can be used with add_subdirectory().
cmake_minimum_required(VERSION 3.16)
project(powerpc.library NONE)

set(M68K_BIN "/opt/amiga/bin" CACHE PATH "Directory with the m68k-amigaos GCC")
set(PPCLIB_OUT "${CMAKE_CURRENT_BINARY_DIR}/out" CACHE PATH "Directory for powerpc.library")

find_program(PPCLIB_CC m68k-amigaos-gcc HINTS "${M68K_BIN}")
if(NOT PPCLIB_CC)
    message(FATAL_ERROR "m68k-amigaos-gcc is needed (set M68K_BIN)")
endif()
set(S "${CMAKE_CURRENT_SOURCE_DIR}")
add_custom_command(
    OUTPUT "${PPCLIB_OUT}/powerpc.library"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${PPCLIB_OUT}"
    COMMAND ${CMAKE_COMMAND} -E env "PATH=${M68K_BIN}:$ENV{PATH}" "${PPCLIB_CC}" -m68020-60 -O1 -Wall -Wno-pointer-sign
            -fno-toplevel-reorder -nostartfiles -nostdlib -o "${PPCLIB_OUT}/powerpc.library"
            "${S}/frontend/powerpc_frontend.c" -lgcc
    DEPENDS "${S}/frontend/powerpc_frontend.c"
    COMMENT "powerpc.library (WarpOS front end)"
    VERBATIM)
add_custom_target(powerpc_library ALL DEPENDS "${PPCLIB_OUT}/powerpc.library")
