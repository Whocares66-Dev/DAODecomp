class CCCreature;

namespace Math {
struct Vector4f { float x, y, z, w; };
}

struct Vector3 {
    float x, y, z;
};

class CDataArrays {
public:
    int pad0[8];
    CDataArrays();
    CDataArrays(const CDataArrays& other);
    Vector3* GetVector(unsigned int index);
    void SetVector(unsigned int index, Math::Vector4f* value);
};

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCCreature* GetCreature();
    void AddSubAction(int a, int b, int front, unsigned char c, int d);
};

class CCommandData {
public:
    int unk0;
    CDataArrays* data;
};

class Commands {
public:
    char pad0[0x50];
    int unk50;
    int PickupItemStart(void* command, void* object);
};

__forceinline CDataArrays* DataOf(void* c) { return ((CCommandData*)c)->data; }

// FUNCTION: 0x007423C0
int Commands::PickupItemStart(void* command, void* object)
{
    CCObject* o = (CCObject*)((CCObject*)object)->GetCreature();
    if (o != 0) {
        CDataArrays* d = new CDataArrays();
        CCommandData* cmd = (CCommandData*)command;
        CDataArrays* src = cmd->data;
        d->SetVector(0, (Math::Vector4f*)&src->GetVector(0)->x);
        o->AddSubAction(0xe, (int)d, 0, 0, 0);

        d = new CDataArrays();
        src = cmd->data;
        d->SetVector(0, (Math::Vector4f*)&src->GetVector(0)->x);
        o->AddSubAction(0x28, (int)d, 0, 0, 0);

        CDataArrays* b = new CDataArrays(*DataOf(command));
        o->AddSubAction(0x12, (int)b, 0, 0, 0);
    }
    return 1;
}
