// Candidate for 0x006A0CE0 CCCreature::ReserveAreaSlot.

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

class CCArea {
public:
    virtual void vf00();
    virtual void vf04();
    virtual CCArea* vf08();
    unsigned int PlacePooledVfx(unsigned int owner, void* position, void* orientation);
};

class CCCreature {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();  virtual void vf4();
    virtual void vf5();  virtual void vf6();  virtual void vf7();  virtual void vf8();  virtual void vf9();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34();
    virtual void vf35(); virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual CCArea* GetArea();
    SmartData::Attribute attr;  // 0x004
    int pad1[(0xA14 - 0x8) / 4];
    int pooledVfxHandle;        // 0xA14
    void ReserveAreaSlot(int a, int b);
};

// FUNCTION: 0x006A0CE0
void CCCreature::ReserveAreaSlot(int a, int b)
{
    if (GetArea() != 0)
    {
        CCArea* area = GetArea()->vf08();
        if (area != 0)
        {
            unsigned int v = area->PlacePooledVfx(attr.Get(), (void*)a, (void*)b);
            pooledVfxHandle = v;
        }
    }
}
