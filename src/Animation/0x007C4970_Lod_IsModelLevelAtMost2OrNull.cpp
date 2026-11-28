// Stand-in for the subobject embedded at Lod+0x70 (vftable at its start).
class LodModelSub
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual int GetModelLevel();
};

class Lod
{
  public:
    int pad0[0x1c];
    LodModelSub model;
};

// FUNCTION: 0x007C4970
unsigned char __cdecl Lod_IsModelLevelAtMost2OrNull(void *object)
{
    if (object != 0)
    {
        if (((Lod *)object)->model.GetModelLevel() > 2)
        {
            return 0;
        }
    }
    return 1;
}
