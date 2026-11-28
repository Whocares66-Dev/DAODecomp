#include <intrin.h>
#include <memory>
void *operator_new(unsigned int size);

void operator_delete(void *);
__forceinline void operator delete(void *p) throw()
{
    if (p)
        operator_delete(p);
}
class CLCDBase
{
  public:
    virtual void v0();
    virtual void ReturnZero();
    virtual void v2();
    virtual void SetOrigin(int x, int y);
    virtual void v4();
    virtual void v5();
    virtual void SetSize(int w, int h);
};

class CLCDBitmap : public CLCDBase
{
  public:
    CLCDBitmap();
    char pad[0x3c - 4];
};

__forceinline void *operator new(unsigned int, CLCDBitmap *p)
{
    return p;
}
class CLCDCollection
{
  public:
    void AddObject(CLCDBase *obj);
    CLCDBitmap *FUN_008980A0(int w, int h);
};

// Creates a CLCDBitmap of the given size at origin 0,0 and adds it to the
// collection.
// From src/ThirdParty_LogitechLCD/0x008980A0_FUN_008980A0.cpp
// FUNCTION: 0x008980A0
CLCDBitmap *CLCDCollection::FUN_008980A0(int w, int h)
{
    CLCDBitmap *bmp;
    {
        std::auto_ptr<char> storage((char *)operator_new(sizeof(CLCDBitmap)));
        _ReadWriteBarrier();
        bmp = new ((CLCDBitmap *)storage.get()) CLCDBitmap();
        storage.release();
    }
    _ReadWriteBarrier();
    bmp->ReturnZero();
    bmp->SetOrigin(0, 0);
    bmp->SetSize(w, h);
    AddObject(bmp);
    return bmp;
}

// Candidate for 0x0089A000 FUN_0089A000. Check: python tools/daocheck.py <this
// file>

class CLCDStreamingText
{
  public:
    char pad0[0x40];
    int field40;
    char pad1[0xC];
    int field50;
    void vfunction27(int param_1);
};

// From src/ThirdParty_LogitechLCD/0x0089A000_FUN_0089A000.cpp
// FUNCTION: 0x0089A000
void CLCDStreamingText::vfunction27(int param_1)
{
    field40 = param_1 - field50;
}

#pragma optimize("s", on)

struct lgLcdConnectContextW;

struct LcdFunctions
{
    void *unk0[4];
    unsigned long(__stdcall *connectW)(lgLcdConnectContextW *);
};

extern int DAT_00C3FAD4;
extern LcdFunctions *DAT_00C4DAE4;

// Forwards a wide-character LCD connection request when the library is
// initialized.
// From src/ThirdParty_LogitechLCD/0x00908FC5_FUN_00908FC5.cpp
// FUNCTION: 0x00908FC5
unsigned long __stdcall lgLcdConnectW(lgLcdConnectContextW *context)
{
    if (!DAT_00C3FAD4)
        return 0x426;

    LcdFunctions *table = DAT_00C4DAE4;
    return table->connectW(context);
}
