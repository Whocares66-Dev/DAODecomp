#include <new>
#include "../../include/GFxTextDocView/DocumentText.h"

// FUNCTION: 0x00990A90
int GFxTextDocView::DocumentText::Start(void* a, void* b)
{
    return target->Slot2(a, b);
}

// FUNCTION: 0x00990AA0
void GFxTextDocView::DocumentText::FUN_00990AA0(int, int, int)
{
    unk2C->vtable->slot1(unk2C, 2);
}

// FUNCTION: 0x00990AB0
void GFxTextDocView::DocumentText::FUN_00990AB0(int, int)
{
    unk2C->vtable->slot1(unk2C, 2);
}

void GFxTextDocView::DocumentText::vf08(int, int, int)
{
    unk2C->vtable->slot1(unk2C, 2);
}

void ConstructDocumentText(void* p)
{
    new (p) GFxTextDocView::DocumentText;
}
