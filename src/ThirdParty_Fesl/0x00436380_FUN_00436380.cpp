// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR

typedef void (*FeslCallback)();
void FUN_00432090();

struct FeslCallbackList {
    void FUN_00438090(FeslCallback callback, int arg);
};

struct FeslSubInfo {
    char pad0[0x0C];
    int unkC;
};

struct FeslOwner {
    char pad0[0x30];
    FeslCallbackList unk30;
    char pad31[0x70 - 0x31];
    FeslCallbackList* unk70;
    char pad74[8];
    FeslSubInfo* unk7C;
};

struct FeslInitNode {
    int kind;
    int unk4;
    char unk8;
    unsigned char unk9;
};

class FeslUnknown_00436020 {
public:
    int unk0;
    FeslOwner* unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    char unk18;
    void FUN_00436020(int arg, unsigned char flag);
    void FUN_00436380(FeslInitNode* node);
};

// Initialises from an optional kind-5 node, either starting a request or deferring via callback list.
// FUNCTION: 0x00436380
void FeslUnknown_00436020::FUN_00436380(FeslInitNode* node)
{
    unk10 = 0;
    unk18 = 0;
    FeslInitNode* p = node ? (node->kind == 5 ? node : 0) : 0;
    FeslOwner* owner = unk4;
    int arg = owner->unk7C->unkC;
    if (p) {
        unk14 = p->unk4;
        if (p->unk8) {
            FUN_00436020(arg, p->unk9);
            return;
        }
    } else {
        unk14 = 0;
    }
    (owner->unk70 ? owner->unk70 : &owner->unk30)->FUN_00438090(FUN_00432090, arg);
}
