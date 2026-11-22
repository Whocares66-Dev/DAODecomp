struct ScaleformValue {
    int FUN_00983C00(int*);
};

struct ScaleformThing {
    char pad0[0x64];
    volatile unsigned char flags;

    __forceinline bool Flag0() const {
        union { unsigned char bits; bool value; } flag;
        flag.bits = flags & 1;
        return flag.value;
    }

    __forceinline bool Flag1() const {
        union { unsigned char bits; bool value; } flag;
        flag.bits = (flags >> 1) & 1;
        return flag.value;
    }

    bool FUN_00998910(int, unsigned char*);
    void FUN_00999F50(unsigned);
    void FUN_0099A2D0(int, unsigned char*);
};

struct State {
    char pad0[8];
    char* unk8;
    char padC[12];
    int* unk18;

    ScaleformValue* FUN_00983430(unsigned);
};

struct ScaleformContext {
    char pad0[0x11c];
    ScaleformThing* unk11C;
};

struct ScaleformOwner {
    char pad0[0x9c];
    ScaleformContext* unk9C;
};

static __forceinline void DispatchOne(ScaleformOwner* owner, int value, unsigned char flags) {
    owner->unk9C->unk11C->FUN_00998910(value & 0xffff, &flags);
}

// Dispatches the first argument's action code using the ID and flags packed in the second argument.
// FUNCTION: 0x0092B280
void FUN_0092B280(State* state) {
    State* s = state;
    ScaleformOwner* owner = s->unk8 ? (ScaleformOwner*)(s->unk8 - 0x6c) : 0;
    ScaleformThing* thing = owner->unk9C->unk11C;
    if (thing && (!thing->Flag0() || thing->Flag1())) {
        int action = s->FUN_00983430(0)->FUN_00983C00(s->unk18);
        switch (action) {
        case 0: {
            int value = s->FUN_00983430(1)->FUN_00983C00(s->unk18);
            unsigned char flags = (value >> 16) | 0x80;
            owner->unk9C->unk11C->FUN_0099A2D0(value & 0xffff, &flags);
            break;
        }
        case 1: {
            int value = s->FUN_00983430(1)->FUN_00983C00(s->unk18);
            DispatchOne(owner, value, (value >> 16) | 0x80);
            break;
        }
        case 2: {
            ScaleformThing* target = owner->unk9C->unk11C;
            int value = s->FUN_00983430(1)->FUN_00983C00(s->unk18);
            target->FUN_00999F50((unsigned short)value);
            break;
        }
        }
    }
}
