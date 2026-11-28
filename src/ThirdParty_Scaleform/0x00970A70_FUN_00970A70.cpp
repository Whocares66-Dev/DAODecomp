struct LogData
{
    char pad[0x294];
    char unk294;
};
struct Log
{
    char pad[0x78];
    LogData *unk78;
    unsigned char unk7C;
};
struct State
{
    char pad[0x9ca];
    char unk9CA;
};
struct Argument
{
};
struct Data
{
    float x, y, w, h;
};
class GMemory
{
  public:
    static void __stdcall Free(void *);
};
float FUN_00920110(float);
class GFxASCharacter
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
    virtual void vfunction16();
    virtual State *vfunction17();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual Log *vfunction24();
    char pad[0x66];
    unsigned char unk6A;
    char pad6B[0x31];
    void *unk9C;
    bool vfunction61(int, class Value *, int);
};
class FUN_009A6860_Class
{
  public:
    char pad[0x10];
    virtual int dummy();
    void FUN_009A6860(Log *, double *);
};
class Value
{
  public:
    char FUN_00982F20(Log *);
    FUN_009A6860_Class *FUN_00983120(Log *);
};
class GFxButtonCharacter : public GFxASCharacter
{
  public:
    bool FUN_00970A70(int, Value *, int);
    void FUN_0092A680(char);
    void FUN_0096EBF0(Data *);
};
// Handles button properties and updates its bounds.
// FUNCTION: 0x00970A70
bool GFxButtonCharacter::FUN_00970A70(int id, Value *value, int arg)
{
    if (GFxASCharacter::vfunction61(id, value, arg))
        goto success;
    if (id != 0x24)
    {
        if (id == 0x45 && vfunction24()->unk78->unk294 == 1)
        {
            FUN_0092A680(value->FUN_00982F20(vfunction24()));
            return true;
        }
        return false;
    }
    else
    {
        if (vfunction24()->unk7C >= 8)
        {
            Log *log = vfunction24();
            FUN_009A6860_Class *obj = value->FUN_00983120(log);
            if (obj && (*(int(__thiscall **)(void *))(*(int *)((char *)obj + 0x10) + 8))((char *)obj + 0x10) == 0x11)
            {
                double rect[4];
                Data data;
                obj->FUN_009A6860(log, rect);
                data.x = FUN_00920110((float)rect[0]);
                data.y = FUN_00920110((float)rect[1]);
                data.w = FUN_00920110((float)(rect[2] - rect[0]));
                data.h = FUN_00920110((float)(rect[3] - rect[1]));
                FUN_0096EBF0(&data);
                return true;
            }
            bool old = unk9C != 0;
            GMemory::Free(unk9C);
            unk6A &= 0xfe;
            unk9C = 0;
            vfunction17()->unk9CA = 1;
            if (old)
                vfunction16();
            goto success;
        }
    }
    return false;
success:
    return true;
}
