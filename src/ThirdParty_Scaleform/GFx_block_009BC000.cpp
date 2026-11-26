#include "Graphics/ISceneSubManager.h"  // verified class header (tools/adopt.py)
#include <string.h>

extern void* const DAT_00B5263C[];

struct ScaleformValue {
    virtual void vf00();
    virtual void vf04();
    virtual int vf08();
    virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18();
    virtual void vf1C(); virtual void vf20(); virtual void vf24(); virtual void vf28();
    virtual void vf2C(); virtual void vf30(); virtual void vf34(); virtual void vf38();
    virtual void vf3C(); virtual void vf40(); virtual void vf44(); virtual bool vf48();
};
struct ScaleformTarget {
    char unk0;
    void FUN_00983360();
    void FUN_00984200(void*);
};
struct ScaleformArgs { int unk0; ScaleformTarget* unk4; ScaleformValue* unk8; };
// Updates the destination from a qualifying type 27 value, or clears it.

struct Node {
    int unk0, unk4;
    void* unk8;
    int unkC;
    void FUN_009808A0();
    void FUN_009802B0();
};
struct Manager { Node* FUN_00980310(const char*, unsigned, int); };
struct Root { char pad0[0x10]; char unk10[0x22c]; Manager manager; };
struct Wrapper {
    Root* root;
    bool FUN_009BD2B0(Node** other, const char* text);
};
__forceinline Node* lookup(char* base, const char* text) { return ((Manager*)(base + 0x22c))->FUN_00980310(text, strlen(text), 0); }
// Compares the interned string for text with the supplied string node.

template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASStageObject { public: int pad[4]; };
class GASEnvironment;
extern int DAT_00B52914;
class GASStageProto : public GASPrototype<GASStageObject, GASEnvironment> {
public:
    static int vftable;
    static int vftable_at_10;
    GASStageProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};

struct Inner {
    unsigned char flag;
    void FUN_00983360();
};

struct Outer {
    int pad;
    Inner* ptr;
};

struct RefThingCtor { int FUN_00982CA0(char* param); };
struct Ent { float FUN_00983A20(char* param); };
struct Mgr { void FUN_00951460(int a, int b); };

struct State {
    char pad0[0x18];
    char* field18;
    char* FUN_00983430(unsigned offset);
};

Mgr* __fastcall FUN_00930D10(char* object);

// Looks up entries relative to the state's position and passes them on to the manager.

// From src/ThirdParty_Scaleform/0x009BC410_FUN_009BC410.cpp
// FUNCTION: 0x009BC410
void FUN_009BC410(ScaleformArgs* args) {
    if (args->unk8 && args->unk8->vf08() == 27 && !args->unk8->vf48()) {
        args->unk4->FUN_00984200(args->unk8 ? (char*)args->unk8 - 16 : 0);
    } else {
        ScaleformTarget* target = args->unk4;
        target->FUN_00983360();
        target->unk0 = 1;
    }
}

// From src/ThirdParty_Scaleform/0x009BC4E0_FUN_009BC4E0.cpp
// FUNCTION: 0x009BC4E0
Graphics::ISceneSubManager::ISceneSubManager(int type, void* scene)
{
    *reinterpret_cast<void* const**>(this) = DAT_00B5263C;
    ISceneSubManager_data.kind = type;
    ISceneSubManager_data.scene = (ISceneInstance*)scene;
}

// From src/ThirdParty_Scaleform/0x009BD2B0_FUN_009BD2B0.cpp
// FUNCTION: 0x009BD2B0
bool Wrapper::FUN_009BD2B0(Node** other, const char* text) {
    Node* node = lookup(root->unk10, text);
    ++node->unkC;
    if (!node->unk8) node->FUN_009808A0();
    if (!(*other)->unk8) (*other)->FUN_009808A0();
    bool result = node->unk8 == (*other)->unk8;
    if (--node->unkC == 0) node->FUN_009802B0();
    return result;
}

// From src/ThirdParty_Scaleform/0x009BE070_GASStageProto_GASStageProto.cpp
// FUNCTION: 0x009BE070
GASStageProto::GASStageProto(int* a, int b, int c)
    : GASPrototype<GASStageObject, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASStageProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASStageProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B52914, b);
}

// From src/ThirdParty_Scaleform/0x009BE240_FUN_009BE240.cpp
// FUNCTION: 0x009BE240
void FUN_009BE240(Outer* o)
{
    Inner* p = o->ptr;
    p->FUN_00983360();
    p->flag = 0;
}

// From src/ThirdParty_Scaleform/0x009BE3E0_FUN_009BE3E0.cpp
// FUNCTION: 0x009BE3E0
void FUN_009BE3E0(State* param_1)
{
    Mgr* m = FUN_00930D10(param_1->field18);
    m->FUN_00951460(((RefThingCtor*)param_1->FUN_00983430(0))->FUN_00982CA0(param_1->field18),
                    (int)((Ent*)param_1->FUN_00983430(1))->FUN_00983A20(param_1->field18));
}
