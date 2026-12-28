PowerPCAmiga
===========

> **This fork** (https://github.com/geosone/powerpc.library) is kept by the SpeedUP PPC 1200 project, an A1200
> accelerator with a 68060 core and a PowerPC 750GL: the WarpOS `powerpc.library` gets support for that card
> here. Work in progress, tried only in an emulator; see the commit history for what has been added.
> Licence unchanged (MIT, as upstream).
>
> Build for the card, on Linux with vbcc, vasm and vlink (`CMakeLists.txt`):
> `cmake -S . -B build -DWARPOS_INCLUDE=<include directory of the WarpOS developer files> && cmake --build build`.
> The WarpOS developer files are not part of this repository. `buildsupport/` holds what the build needs
> besides the tools: a vbcc front-end configuration, two small C headers and the generator of the inline
> call header (written by the SpeedUP project, MIT like the rest of this repository).
>
> The kernel in this library is being moved into `ppccore.library` (https://github.com/geosone/ppccore.library),
> so that this library and a PowerUP `ppc.library` can use the PowerPC at the same time. First step
> (2026-12-28): on this card the library no longer opens `ppc.library` itself, and the kernel publishes
> the processor version and HID1 in its page for the 68k side of that library.
> The rest of this file is the upstream description.

This project is a reimplementation of WarpOS for various PPC PCI cards for
the Zorro 3 big box Amigas.

It is a rewrite from assembly to (mostly) C of the SonnetAmiga project.

# Current State

Currently, the library is in a beta stage.
Refer to the issues tracker for the actual state.
