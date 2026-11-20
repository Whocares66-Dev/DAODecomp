struct GASValue {
    unsigned char type;
    unsigned char pad1, pad2, pad3; int data1, data2, data3;
    GASValue* FUN_00983020(GASValue*, unsigned int);
    void FUN_00983360();
};
void __fastcall FUN_00980BA0(char*, void*, void*, unsigned char);
struct Context;
struct VTable { void* pad[13]; bool (__thiscall *get)(void*, void*, void*, GASValue*); };
struct Interface { VTable* vtable; };
struct Manager { char pad[16]; Interface iface; };
struct Context { char pad[16]; int entries[160]; Manager* manager; };
struct Owner { char pad[0x78]; Context* context; };
// Reads a value from the context and converts or clears the result.
// FUNCTION: 0x00933A40
GASValue* __fastcall FUN_00933A40(Owner* self, void*, GASValue* result, int index) {
    GASValue value;
    value.type = 0;
    Context* ctx = self->context;
    Manager* manager = ctx->manager;
    
    if (manager->iface.vtable->get(&manager->iface, &self->context, &ctx->entries[index], &value) && (value.type == 8 || value.type == 11))
    { value.FUN_00983020(result, (unsigned int)self); }
    else
    { ((void (__thiscall *)(char*, void*, unsigned char))FUN_00980BA0)((char*)result, 0, 0); }
    if (value.type >= 5) value.FUN_00983360();
    return result;
}






