/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 SpeedUP PPC 1200 project
 *
 * powerpc.library for the SpeedUP PPC cards: the WarpOS front end of the shared PowerPC kernel.
 *
 * The kernel (ppccore.library) owns the PowerPC and keeps the WarpOS library base with its function table
 * ready. This file is what the system loads under the name powerpc.library: it opens ppccore.library and
 * has it enter that base into the library list. When the system unloads this library again, the kernel
 * takes the base out of the list and takes the WarpOS loader patches back; the kernel itself, its tasks
 * and other front ends (ppc.library) go on.
 */
#include <exec/types.h>
#include <exec/execbase.h>
#include <exec/resident.h>
#include <exec/libraries.h>
#include <dos/dos.h>
#include <proto/exec.h>

#define REG(r, decl) register decl __asm(#r)

int powerpc_frontend_not_a_program(void)
{
    return -1;
}

#define LIB_VERSION 17
static const char lib_name[] = "powerpc.library";
static const char lib_id[] = "powerpc.library 17.15 (WarpOS front end of ppccore.library)\r\n";

#define CORE_FRONTEND_WARPOS 1

struct Library *core_attach(struct Library *core, ULONG front_end, BPTR segments);
__asm(".text\n.even\n_core_attach:\n\tmove.l a6,-(sp)\n\tmove.l 8(sp),a6\n\tmove.l 12(sp),d0\n\tmove.l 16(sp),a0\n"
      "\tjsr -42(a6)\n\tmove.l (sp)+,a6\n\trts\n");

/* not RTF_AUTOINIT: the library base is the kernel's, this only has it entered into the list */
static struct Library *L_Init(REG(a0, BPTR segments), REG(a6, struct ExecBase *SysBase))
{
    struct Library *core = OpenLibrary((STRPTR)"ppccore.library", 1);
    struct Library *base;

    if (!core)
        return 0;
    base = core_attach(core, CORE_FRONTEND_WARPOS, segments);
    CloseLibrary(core);                 /* while attached, the kernel counts this front end as an opener itself */
    return base;
}

extern const struct Resident powerpc_frontend_resident;
const struct Resident powerpc_frontend_resident __attribute__((aligned(4))) = {
    RTC_MATCHWORD, (struct Resident *)&powerpc_frontend_resident, (APTR)(&powerpc_frontend_resident + 1),
    0, LIB_VERSION, NT_LIBRARY, 0,
    (char *)lib_name, (char *)lib_id, (APTR)L_Init
};
