typedef int (__thiscall *GetTypeFn)(void*);
struct Data { int pad[4]; GetTypeFn* vtable; Data* parent; int pad18[8]; void* value; };

// Walks parent links until it finds a value or a nonmatching parent type.
// FUNCTION: 0x00922390
void* __fastcall FUN_00922390(Data* p)
{
    while (!p->value) {
        Data* parent = p->parent;
        if (!parent || parent->vtable[2](&parent->vtable) != 13)
            return 0;
        p = parent;
    }
    return p->value;
}
