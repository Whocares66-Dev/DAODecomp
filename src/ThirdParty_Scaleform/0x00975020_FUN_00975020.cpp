struct Obj;
struct Node;
struct Guard { char pad0[6]; unsigned char unk6; char pad7[5]; Node* unkC; unsigned short unk10; char pad12[10]; };
struct Owner { bool Move(Guard*, Node*); };
struct Holder;
struct Data { char pad0[16]; Guard* unk10; unsigned unk14; char pad18[13]; char unk25; };
struct Input { char pad0[8]; Data* unk8; Holder* unkC; };
struct RefData { char pad0[20]; Obj* unk14; };
struct Ref { RefData* unk0; };
struct Holder { char pad0[0x38]; Owner owner; void Set(Obj*); unsigned FUN_00972670(unsigned); bool FUN_00975020(Input*, Ref*, float); };
// Sets the object and processes each associated guard.
// FUNCTION: 0x00975020
bool Holder::FUN_00975020(Input* input, Ref* ref, float value) {
    Set(ref->unk0->unk14);
    if (!input || input->unkC != this || !input->unk8 || input->unk8->unk25) return false;
    Data* data = input->unk8;
    bool positive = value != 0.0f;
    for (unsigned i = 0; i < data->unk14; ++i) {
        Guard* guard = &data->unk10[i];
        if (positive && guard->unkC) {
            unsigned expected = guard->unk6;
            if (expected && FUN_00972670((unsigned)(guard->unk10 * value + 0.5)) != expected) return false;
        }
        if (guard->unkC && !owner.Move(guard, guard->unkC)) return false;
    }
    return true;
}

