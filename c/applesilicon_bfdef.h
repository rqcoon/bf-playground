#pragma once

#include <stdio.h>

// https://github.com/sconstable/applesilicon-brainfuck
// todo: write my own assembly.

#define BF_INC "ldr x7, [x1]\nadd x7, x7, #%d\nstr x7, [x1]\n"
#define BF_DEC "ldr x7, [x1]\nsub x7, x7, #%d\nstr x7, [x1]\n"
#define BF_MVR "add x1, x1, #%d\n"
#define BF_MVL "sub x1, x1, #%d\n"
#define BF_OUT "mov x6, x1\nmov x0, #1\nmov x2, #1\nmov x16, #4\nsvc #0x80\nmov x1, x6\n"
#define BF_INP "mov x6, x1\nmov x0, #0\nmov x2, #1\nmov x16, #3\nsvc #0x80\nmov x1, x6\n"
#define BF_LPS "LS%d:\nldr x7, [x1]\ncbz x7, LC%d\n"
#define BF_LPE "LC%d:\nldr x7, [x1]\ncbnz x7, LS%d\n"