struct Obj;
struct Callback {
    int unk0;
    Obj* obj;
    void (__thiscall *fn)(Obj*, int, int);
};

// FUNCTION: 0x00437B40
void FUN_00437B40(Callback* cb, int a, int b)
{
    cb->fn(cb->obj, a, b);
}
