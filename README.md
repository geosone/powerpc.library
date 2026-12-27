PowerPCAmiga
===========

> **This fork** (https://github.com/geosone/powerpc.library) is kept by the SpeedUP PPC 1200 project, an A1200
> accelerator with a 68060 core and a PowerPC 750GL: the WarpOS `powerpc.library` gets support for that card
> here. Work in progress, tried only in an emulator; see the commit history for what has been added.
> Licence unchanged (MIT, as upstream). The build for the card is driven from the SpeedUP project
> (`tools/build_powerpc_library.sh`, vbcc) and has not been moved into this repository yet.
> The rest of this file is the upstream description.

This project is a reimplementation of WarpOS for various PPC PCI cards for
the Zorro 3 big box Amigas.

It is a rewrite from assembly to (mostly) C of the SonnetAmiga project.

# Current State

Currently, the library is in a beta stage.
Refer to the issues tracker for the actual state.
