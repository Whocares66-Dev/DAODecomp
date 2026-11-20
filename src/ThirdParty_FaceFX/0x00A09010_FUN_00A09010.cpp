namespace OC3Ent { namespace Face {
struct FxString { char* data; unsigned int size; volatile unsigned int length; };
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
    if (s->data == 0) {
        void* fresh = OC3Ent::Face::FxAlloc(0x10);
        void* old = s->data;
        s->data = (char*)fresh;
        unsigned int size = s->size;
        s->size = 0x10;
        s->length = 0;
        OC3Ent::Face::FxFree(old, size);
    }
    char* data = s->data;
    data[s->length] = 0;
    return s->data;
}

