#include <windows.h>

class GThread
{
  public:
    virtual bool MSleep(unsigned int ms);
};

struct WaitHandle
{
    void FUN_004182E0();
};
class GWaitCondition
{
  public:
    int unk0;
    int unk4;
    ~GWaitCondition() throw();
};
namespace GMemory
{
void __stdcall Free(void *ptr);
}

class GWaitable
{
  public:
    class HandlerArray
    {
      public:
        void CallWaitHandlers();
        void Release();
    };
};
unsigned int __fastcall FUN_004188F0(volatile long *, void *, unsigned int);
long __fastcall FUN_00418920(volatile long *, void *, long);

// Updates the waitable state and calls its wait handlers.

class GLock
{
  public:
    int unk0;
    int unk4;
    HANDLE volatile unk8;
    int unkC;
    int unk10;
    void FUN_0041A860(unsigned int spinCount);
    GLock(unsigned int spinCount);
};

// From src/ThirdParty_Scaleform/0x00418670_MSleep_GThread_UAE_NI_Z.cpp
// FUNCTION: 0x00418670
bool GThread::MSleep(unsigned int ms)
{
    Sleep(ms);
    return true;
}

// From src/ThirdParty_Scaleform/0x00418710_GWaitCondition_GWaitCondition.cpp
// FUNCTION: 0x00418710
GWaitCondition::~GWaitCondition() throw()
{
    void *ptr = (void *)unk0;
    if (ptr)
    {
        ((WaitHandle *)ptr)->FUN_004182E0();
        GMemory::Free(ptr);
    }
}

// From src/ThirdParty_Scaleform/0x00418B40_FUN_00418B40.cpp
// FUNCTION: 0x00418B40
void __fastcall FUN_00418B40(int *p)
{
    GWaitable::HandlerArray *a = (GWaitable::HandlerArray *)p[4];
    GWaitable::HandlerArray *handlers = 0;
    if (a)
    {
        InterlockedExchangeAdd((volatile long *)a, 1);
        handlers = a;
    }
    ((unsigned int(__thiscall *)(volatile long *, unsigned int))FUN_004188F0)((volatile long *)(p + 6), -2);
    ((long(__thiscall *)(volatile long *, long))FUN_00418920)((volatile long *)(p + 6), 2);
    ((void(__fastcall *)(int *, int))((int *)p[2])[1])(p, 0);
    if (handlers)
    {
        handlers->CallWaitHandlers();
        handlers->Release();
    }
}

// From src/ThirdParty_Scaleform/0x0041A8E0_GLock_GLock.cpp
// FUNCTION: 0x0041A8E0
GLock::GLock(unsigned int spinCount)
{
    unk10 = 0;
    unk0 = 0;
    unk4 = 0;
    unk8 = 0;
    FUN_0041A860(spinCount);
}
