struct ObjectData
{
    int unk0;
    int unk4;
};
class Object
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual bool vf28(int);
    int unk4[4];
    ObjectData *unk14;
    void FUN_009AE860();
    void FUN_009AE9C0(int, int, int);
};
// Calls the update helper when the virtual test succeeds and the stored value
// matches.

struct Data
{
    unsigned flags;
    int pad04[3];
    int unk10;
    short unk14;
    unsigned short unk16;
    int unk18;
    char pad1c;
    signed char unk1D;
    char pad1e[10];
    short unk28;
};
// Computes the distance outside the range described by the record.

// From src/ThirdParty_Scaleform/0x009AE9C0_FUN_009AE9C0.cpp
// FUNCTION: 0x009AE9C0
void Object::FUN_009AE9C0(int a, int b, int c)
{
    if (vf28(a) && unk14->unk4 && c == unk14->unk4)
        FUN_009AE860();
}

// From src/ThirdParty_Scaleform/0x009AF220_FUN_009AF220.cpp
// FUNCTION: 0x009AF220
int __stdcall FUN_009AF220(Data *p, float value)
{
    float start = (float)p->unk10;
    bool flag = (p->flags >> 31) != 0;
    if (value >= start)
    {
        int width;
        try
        {
            width = flag ? p->unk16 : p->unk18;
        }
        catch (...)
        {
            throw;
        }
        float extra = (float)(flag ? p->unk1D : p->unk28);
        if (value < (double)width + start + extra)
            return 0;
    }
    return (int)(start - value);
}
