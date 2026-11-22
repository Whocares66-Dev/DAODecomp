#include "OC3Ent/Face/FxString.h"  // verified class header (tools/adopt.py)
namespace OC3Ent { namespace Face {
struct FxNameEntry { int unk0; int unk4; FxString string; };
struct FxName { FxNameEntry* entry; static FxName* NullName; };
void* __cdecl FxAlloc(unsigned int);
void __cdecl FxFree(void*, unsigned int);
}}
// Gets or initializes the FxName entry and ensures its string buffer is allocated.
// FUNCTION: 0x00A09010
void* __fastcall FUN_00A09010(OC3Ent::Face::FxName** param_1) {
    if (*param_1 == 0) *param_1 = OC3Ent::Face::FxName::NullName;
    OC3Ent::Face::FxName* name = *param_1;
    OC3Ent::Face::FxString* s = &name->entry->string;
    if (s->buf.data == 0) {
        void* fresh = OC3Ent::Face::FxAlloc(0x10);
        void* old = s->buf.data;
        s->buf.data = (char*)fresh;
        unsigned int size = s->buf.size;
        s->buf.size = 0x10;
        *(volatile unsigned int*)&s->buf.length = 0;
        OC3Ent::Face::FxFree(old, size);
    }
    char* data = s->buf.data;
    data[*(volatile unsigned int*)&s->buf.length] = 0;
    return s->buf.data;
}

