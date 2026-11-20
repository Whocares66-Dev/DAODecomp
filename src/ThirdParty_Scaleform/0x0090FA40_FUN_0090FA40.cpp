#include <windows.h>

typedef struct { int unk0; int unk4; LONG unk8; } RefData;
typedef struct {
    RefData* data;
    void FUN_0090F970(const char* text);
} Value;

// Copies the reference and initializes the destination with the supplied text.
// FUNCTION: 0x0090FA40
Value* __fastcall FUN_0090FA40(Value* source, void*, Value* destination, const char* text)
{
    if (!text) text = "";
    destination->data = source->data;
    InterlockedExchangeAdd(&destination->data->unk8, 1);
    destination->FUN_0090F970(text);
    return destination;
}
