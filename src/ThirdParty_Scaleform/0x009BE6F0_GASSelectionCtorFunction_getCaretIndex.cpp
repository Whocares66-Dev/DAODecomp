struct Item;
struct ItemOps { void (__thiscall *first)(Item*); void (__fastcall *second)(Item*, int); };
struct ItemVTable { void* pad0[37]; int (__thiscall *type)(Item*); void* pad98[36]; int (__thiscall *caret)(Item*); };
struct Item { ItemVTable* vtable; int unk4; ItemOps* unk8; };
struct Context { Item** FUN_009AE9F0(Item**); };
#pragma pack(push, 4)
struct GASValue { unsigned char type; char pad1[3]; double value; };
#pragma pack(pop)
struct GASFnCall { int unk0; GASValue* result; char pad8[16]; char* unk18; };
struct GASSelectionCtorFunction { static void getCaretIndex(GASFnCall*); };
Context* __fastcall FUN_00930D10(char*);
void __fastcall FUN_00983360(GASValue*);
// FUNCTION: 0x009BE6F0
void GASSelectionCtorFunction::getCaretIndex(GASFnCall* args) {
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
                int index = focused->vtable->caret(focused);
                GASValue* __restrict numericResult = args->result;
                *(volatile int*)&item = index;
                double value = (double)*(int*)&item;
                if (numericResult->type >= 5) FUN_00983360(numericResult);
                numericResult->type = 3;
                numericResult->value = value;
            }
            focused->unk8->second(focused, 0);
        }
    }
}

