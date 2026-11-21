struct Item;
struct ItemOps { void (__thiscall *first)(Item*); void (__fastcall *second)(Item*, int); };
struct ItemVTable { void* pad0[37]; int (__thiscall *type)(Item*); void* pad98[38]; unsigned (__thiscall *end)(Item*); };
struct Item { ItemVTable* vtable; int unk4; ItemOps* unk8; };
struct Context { Item** FUN_009AE9F0(Item**); };
#pragma pack(push, 4)
struct GASValue { unsigned char type; char pad1[3]; double value; };
#pragma pack(pop)
struct GASFnCall { int unk0; GASValue* result; char pad8[16]; char* unk18; };
struct GASSelectionCtorFunction { static void getEndIndex(GASFnCall*); };
Context* __fastcall FUN_00930D10(char*);
void __fastcall FUN_00983360(GASValue*);
// FUNCTION: 0x009BE8E0
void GASSelectionCtorFunction::getEndIndex(GASFnCall* args) {
    GASValue* result = args->result;
    if (result->type >= 5) FUN_00983360(result);
    result->type = 3;
    result->value = -1.0;
    if (args->unk18) {
        Item* item;
        FUN_00930D10(args->unk18)->FUN_009AE9F0(&item);
        Item* focused = *(Item* volatile*)&item;
        if (focused) {
            if (focused->vtable->type(focused) == 4) {
                unsigned index = focused->vtable->end(focused);
                bool negative = (int)index < 0; *(volatile int*)&item = (int)index; double value = negative ? (double)*(int*)&item + 4294967296.0 : (double)*(int*)&item;
                GASValue* __restrict numericResult = args->result;
                if (numericResult->type >= 5) FUN_00983360(numericResult);
                numericResult->type = 3;
                numericResult->value = value;
            }
            focused->unk8->second(focused, 0);
        }
    }
}


