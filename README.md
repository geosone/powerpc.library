PowerPCAmiga
===========

> **This fork** (https://github.com/geosone/powerpc.library) is kept by the SpeedUP PPC 1200 project, an A1200
> accelerator with a 68060 core and a PowerPC 750GL: the WarpOS `powerpc.library` gets support for that card
> here. Work in progress, tried only in an emulator; see the commit history for what has been added.
> Licence unchanged (MIT, as upstream).
>
> **Since 2026-12-28 the kernel for this card lives in `ppccore.library`**
> (https://github.com/geosone/ppccore.library), so that this library and a PowerUP `ppc.library` can use the
> PowerPC at the same time and either can be unloaded while the other goes on. What is built here for the
> card is the WarpOS front end only (`frontend/powerpc_frontend.c`): it opens `ppccore.library` and has the
> WarpOS library base entered into the library list.
> Build: `cmake -S . -B build && cmake --build build` (needs `m68k-amigaos-gcc`).
> The kernel sources that this fork took over from upstream were removed here on 2026-12-28 (they are in
> the history and, with this card's changes, in `ppccore.library/kernel`); fixes go there.
> The rest of this file is the upstream description of PowerPCAmiga, kept for reference.

This project is a reimplementation of WarpOS for various PPC PCI cards for
the Zorro 3 big box Amigas.

It is a rewrite from assembly to (mostly) C of the SonnetAmiga project.

# Current State

Currently, the library is in a beta stage.
Refer to the issues tracker for the actual state.
