#pragma once

struct PfltContext;

struct PfltEntry
{
    unsigned char count;
    unsigned char active;
    short pad02;
    int value;
};

struct PfltEvent
{
    int value;
    int type;
    const char *text;
};

typedef int(__cdecl *PfltCallback)(PfltContext *, PfltEvent *, int);

struct PfltContext
{
    int memGroup;
    PfltCallback callback;
    int userData;
    char replacement[32];
    PfltEntry entries[2];
};

PfltContext *__cdecl FUN_00A1DFE0(); // 0x00A1DFE0
int __cdecl FUN_00A1E020(PfltContext *context, const char *text,
                         int *out); // 0x00A1E020
int __cdecl FUN_00A1E0B0(PfltContext *context,
                         unsigned int index);               // 0x00A1E0B0
void __cdecl FUN_00A1E150(PfltContext *context, int index); // 0x00A1E150
void __cdecl FUN_00A1E1D0(PfltContext *context, int mode,
                          char *text);           // 0x00A1E1D0
void __cdecl FUN_00A1E240(PfltContext *context); // 0x00A1E240
