class ScaleformTarget;
class ScaleformOwner { public: ScaleformTarget* Method(ScaleformTarget*); };
struct ScaleformTarget {
    void** unk0;
    int unk4;
    void** unk8;
};
class ScaleformCommand {
public:
    int unk0, unk4;
    ScaleformOwner* unk8;
    int unkC;
    int unk10[4];
    int unk20[3];
    int unk2C;
    int unk30[4];
    void FUN_0094E5F0(ScaleformTarget*);
};
typedef void (__fastcall *Begin)(ScaleformTarget*);
typedef void (__fastcall *End)(ScaleformTarget*, int);
typedef void (__thiscall *Call1)(ScaleformTarget*, int);
typedef void (__thiscall *Call2)(ScaleformTarget*, void*);
typedef void (__thiscall *Call3)(ScaleformTarget*, void*, void*);
typedef void (__thiscall *Call4)(ScaleformTarget*, int, void*);
// Dispatches the stored operation to the target returned by the owner.
// FUNCTION: 0x0094E5F0
void ScaleformCommand::FUN_0094E5F0(ScaleformTarget* p) {
    if (unk8) {
        ScaleformTarget* t = unk8->Method(p);
        if (t) {
            ((Begin)t->unk8[0])(t);
            switch (unk4) {
            case 1: ((Call1)t->unk0[68])(t, unkC); break;
            case 2: ((Call2)t->unk0[69])(t, unk10); break;
            case 3: ((Call3)t->unk0[70])(t, unk20, unk30); break;
            case 4: ((Call4)t->unk0[71])(t, unk2C, unk30); break;
            }
            ((End)t->unk8[1])(t, 0);
        }
    }
}
