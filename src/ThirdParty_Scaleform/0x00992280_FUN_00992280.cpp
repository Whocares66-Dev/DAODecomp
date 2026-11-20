struct Object;
struct Methods { void* unk0; void (__fastcall *unk4)(Object*, int); };
struct Object { int unk0; int unk4; Methods* unk8; };
void __fastcall FUN_00924950(Object*);
struct State { int unk0; Object* unk4; int pad8[5]; Object* unk1C; int pad20[11]; Object* unk4C; int pad50[7]; Object* unk6C; };
// Releases the objects held at offsets 0x6c, 0x4c, 0x1c, and 4.
// FUNCTION: 0x00992280
void __fastcall FUN_00992280(State* state) {
    Object* p = state->unk6C; if (p) p->unk8->unk4(p, 0);
    p = state->unk4C; if (p) p->unk8->unk4(p, 0);
    p = state->unk1C; if (p) p->unk8->unk4(p, 0);
    if (state->unk4) FUN_00924950(state->unk4);
}

