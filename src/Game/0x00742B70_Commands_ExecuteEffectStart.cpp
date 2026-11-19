class CDataArrays {
public:
    char pad0[0x20];
    CDataArrays(const CDataArrays& other);
    void SetInteger(int a, int b);
};

class CCCreature;

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCCreature* GetCreature();
    void AddSubAction(int a, int b, int front, unsigned char c, int d);
};

struct EffectArg {
    int unk0;
    CDataArrays* data;
};

class Commands {
public:
    static int __stdcall ExecuteEffectStart(int param_1, CCObject* object);
};

__forceinline CDataArrays* EffectDataOf(int p)
{
    return ((EffectArg*)p)->data;
}

// FUNCTION: 0x00742B70
int __stdcall Commands::ExecuteEffectStart(int param_1, CCObject* object)
{
    if (object->GetCreature() != 0 && param_1 != 0) {
        CDataArrays* q = new CDataArrays(*EffectDataOf(param_1));
        q->SetInteger(0, 0);
        object->AddSubAction(0x33, (int)q, 0, 0, 0);
        return 1;
    }
    return 0;
}
