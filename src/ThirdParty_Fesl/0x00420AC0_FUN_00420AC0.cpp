struct Obj { int pad[7]; unsigned flags; };
// FUNCTION: 0x00420AC0
unsigned __stdcall FUN_00420AC0(Obj* p) {
    unsigned value = p->flags;
    unsigned mask = (value & 0x40000000u) ? 0xffffffffu : 0u;
    mask = ~mask;
    return mask & value;
}
