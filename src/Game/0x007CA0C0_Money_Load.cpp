namespace SmartData {
class Attribute {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void Set(int value);
    int Get();
};
}

namespace Gff4 {
class BlockRef {
public:
    unsigned int GetRawDword(unsigned int id, unsigned int* out);
};
}

class Money {
public:
    void Load(void* blockRef);
    void UpdateDenominations();
private:
    int pad0[0x58 / 4];
    void* dirtyFlaggableVptr;
    unsigned char dirty;
    unsigned char pad1;
    unsigned char pad2;
    unsigned char pad3;
    int pad4[(0x90 - 0x60) / 4];
public:
    SmartData::Attribute total;
};

typedef void (__thiscall *AttrSetFn)(void* self, int value);

// FUNCTION: 0x007CA0C0
void Money::Load(void* blockRef)
{
    if (*(int*)blockRef != 0) {
        int v = total.Get();
        void** vt = *(void***)&total;
        unsigned int r = ((Gff4::BlockRef*)blockRef)->GetRawDword(0x3f54, (unsigned int*)&v);
        ((AttrSetFn)vt[21])(&total, (int)r);
        UpdateDenominations();
    }
}
