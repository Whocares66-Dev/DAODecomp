class FeslBlob
{
  public:
    void FUN_004311F0(const FeslBlob &other);
    int pad[0x4a8 / 4];
};
class FeslObject
{
  public:
    int unk0;
    FeslBlob blob;
    int unk4ac;
    unsigned char unk4b0, unk4b1, unk4b2, unk4b3, unk4b4;
    unsigned char pad4b5[3];
    int unk4b8;
    FeslObject *FUN_00431D70(const FeslObject &other);
};

struct FeslTarget
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void Forward(int arg);
};
struct FeslInner
{
    char pad[0x24];
    FeslTarget *target;
};
struct FeslHolder
{
    int unk0;
    FeslInner *inner;
    void FUN_004325E0(int arg);
};

namespace Fesl
{
class Debug
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Print(const char *);
    static Debug *GetInstance();
};
} // namespace Fesl
struct ConnData
{
    char pad[0xe0];
    int unkE0;
    char padE4[0x10];
    int unkF4;
};
struct Callback
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
};
class FUN_00433B10_Class
{
  public:
    char pad[0x54];
    ConnData *unk54;
    char pad58[0xa4];
    bool unkFC, unkFD;
    void FUN_00433B10(int, int, int, const char *);
    void FUN_00433C50(int, int, int *);
};

// From src/ThirdParty_Fesl/0x00431D70_FUN_00431D70.cpp
// FUNCTION: 0x00431D70
FeslObject *FeslObject::FUN_00431D70(const FeslObject &other)
{
    unk0 = other.unk0;
    blob.FUN_004311F0(other.blob);
    unk4ac = other.unk4ac;
    unk4b0 = other.unk4b0;
    unk4b1 = other.unk4b1;
    unk4b2 = other.unk4b2;
    unk4b3 = other.unk4b3;
    unk4b4 = other.unk4b4;
    unk4b8 = other.unk4b8;
    return this;
}

// From src/ThirdParty_Fesl/0x004325E0_FUN_004325E0.cpp
// Forwards the argument to virtual slot 16 of the inner object's target, if
// present.
// FUNCTION: 0x004325E0
void FeslHolder::FUN_004325E0(int arg)
{
    FeslInner *i = inner;
    if (i != 0)
        i->target->Forward(arg);
}

// From src/ThirdParty_Fesl/0x00433C50_FUN_00433C50.cpp
// Handles connection state notifications and reports connection errors.
// FUNCTION: 0x00433C50
void FUN_00433B10_Class::FUN_00433C50(int a, int b, int *error)
{
    if (a != 0)
    {
        if (a == 4 && b == unk54->unkE0)
        {
            unkFD = true;
            (*(Callback **)((char *)this - 8))->v8();
        }
        return;
    }
    if (unkFC)
        return;
    if (error)
    {
        int e = *error;
        if (e == -205)
            return;
        int severity = 4;
        if (e == -201 || e == -203 || e == -202)
            severity = 2;
        if (b == unk54->unkE0)
            Fesl::Debug::GetInstance()->Print("FeslConn broken\n");
        else if (b == unk54->unkF4)
            Fesl::Debug::GetInstance()->Print("TheaterConn broken\n");
        ((FUN_00433B10_Class *)((char *)this - 0x2c))->FUN_00433B10(e, severity, 5, "");
    }
    else
    {
        ((FUN_00433B10_Class *)((char *)this - 0x2c))->FUN_00433B10(-205, 4, 5, "");
    }
}
