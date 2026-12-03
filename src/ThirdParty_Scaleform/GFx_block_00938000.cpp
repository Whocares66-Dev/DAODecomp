#include "gfx/GFxObject.h"

struct GASEnumStack
{
    char *current;
    char *start;
    char *end;
    char *previous;
    void *blocksData;
};

struct GASEnumStackCursor
{
    char *end;
    int unused;
    void *limit;
};

void __fastcall FUN_00925520(GASEnumStack *s);
void FUN_00933C10(void *arg, int value, ...);
extern const char g_gfxKeyCodeTable[];

struct GASActionBuffer_EnumerateOpVisitor
{
    void *vtable;
    GASEnumStack *state;
    int log;
    void vfunction2(int *param_1, int, int);
};

// Pushes an enumerated value and optionally logs it.
// From src/ThirdParty_Scaleform/0x00938260_FUN_00938260.cpp
// FUNCTION: 0x00938260
void GASActionBuffer_EnumerateOpVisitor::vfunction2(int *param_1, int, int)
{
    GASEnumStack *s = state;
    GASEnumStackCursor *cursor = (GASEnumStackCursor *)((char *)s + 8);
    cursor->end += 0x10;
    if ((unsigned)cursor->end >= (unsigned)cursor->limit)
        FUN_00925520((GASEnumStack *)cursor);
    char *entry = cursor->end;
    if (entry)
    {
        *entry = 5;
        int value = *param_1;
        *(int *)(entry + 4) = value;
        ++*(int *)(value + 0xc);
    }
    int logger = log;
    if (logger)
    {
        int value = *param_1;
        FUN_00933C10((void *)logger, (int)g_gfxKeyCodeTable, *(int *)value);
    }
}

// From src/ThirdParty_Scaleform/0x00938700_FUN_00938700.cpp
// FUNCTION: 0x00938700 GASStringHash<GASMember>::find_CaseInsensitive
template GASStringHash<GASMember>::iterator GASStringHash<GASMember>::find_CaseInsensitive(const GASString &);

const char g_gfxKeyCodeTable[] = "---enumerate - Push: %s\n";
