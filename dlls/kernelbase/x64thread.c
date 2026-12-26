/*
 * x86-64 only. ARM64EC callers retain Wine's original definitions.
 * Offsets verified against Wine's own TEB and PEB declarations below.
 */
#if 0
#pragma makedep arm64ec_x64
#endif
#ifdef __arm64ec_x64__
#include <stdarg.h>
#include "windef.h"
#include "winbase.h"
#include "winternl.h"
#include "wine/asm.h"
#include <stddef.h>
_Static_assert(offsetof(TEB,ClientId.UniqueThread)==0x48, "TEB ID");
_Static_assert(offsetof(TEB,LastErrorValue)==0x68, "TEB last error");
_Static_assert(offsetof(TEB,TlsSlots)==0x1480, "TLS inline");
_Static_assert(offsetof(TEB,TlsExpansionSlots)==0x1780, "TLS extended");
_Static_assert(TLS_MINIMUM_AVAILABLE==64, "inline count");
_Static_assert(sizeof(((PEB*)0)->TlsExpansionBitmapBits)*8==1024, "extended count");
_Static_assert(sizeof(void*)==8, "x64 only");
_Static_assert(ERROR_SUCCESS==0 && ERROR_INVALID_PARAMETER==87, "errors");
__ASM_GLOBAL_FUNC( "EXP+#TlsGetValue", "movl %ecx, %ecx\n\tmovl $0, %gs:0x68\n\tcmpl $64, %ecx\n\tjae 1f\n\tmovq %gs:0x1480(,%rcx,8), %rax\n\tret\n\t1:\n\tsubl $64, %ecx\n\tcmpl $1024, %ecx\n\tjae 2f\n\tmovq %gs:0x1780, %rax\n\ttestq %rax, %rax\n\tjz 3f\n\tmovq (%rax,%rcx,8), %rax\n\t3:\n\tret\n\t2:\n\tmovl $87, %gs:0x68\n\txorl %eax, %eax\n\tret" )
#endif
