
class GThread
{
  public:
    char pad0[0x18];
    unsigned int unk18;

    bool GetExitFlag() const;
};

class GMutex
{
  public:
    int unk0[7];
    void Lock();
    void Unlock();
};
class GWaitCondition
{
  public:
    int unk0[4];
    void Notify();
};
class State
{
  public:
    void *value;
    GMutex mutex;
    GWaitCondition condition;
    void FUN_00972C50(void **value);
};
extern State *DAT_00C1D3E4;

extern void *PTR_PTR_00bf0de0;
extern int PTR_vftable_00bf0de8;
class GMemory
{
  public:
    static void __stdcall SetDebugAllocator(void *allocator);
};

class GLock
{
  public:
    int unk0;
    int unk4;
    void *volatile unk8;
    int unkC;
    int unk10;
    void Unlock();
};
void __fastcall FUN_0041A900(long *p);

// From src/ThirdParty_Scaleform/0x00418760_GetExitFlag_GThread_QBE_NXZ.cpp
// FUNCTION: 0x00418760
bool GThread::GetExitFlag() const
{
    return ((this->unk18 >> 4) & 1) != 0;
}

// From src/ThirdParty_Scaleform/0x00418C90_FUN_00418C90.cpp
// FUNCTION: 0x00418C90
void FUN_00418C90(void *input)
{
    void *value = input;
    State *state = DAT_00C1D3E4;
    GMutex *mutex = &state->mutex;
    mutex->Lock();
    state->FUN_00972C50(&value);
    if (state->value == 0 || *(int *)state->value == 0)
        state->condition.Notify();
    mutex->Unlock();
}

// From src/ThirdParty_Scaleform/0x004191D0_GMemory_SetDebugAllocator.cpp
// FUNCTION: 0x004191D0
void __stdcall GMemory::SetDebugAllocator(void *allocator)
{
    PTR_PTR_00bf0de0 = allocator;
    if (allocator == 0)
        PTR_PTR_00bf0de0 = &PTR_vftable_00bf0de8;
}

// From src/ThirdParty_Scaleform/0x0041A9C0_GLock_Unlock.cpp
// FUNCTION: 0x0041A9C0
void GLock::Unlock()
{
    if (--unk10 == 0)
        FUN_0041A900((long *)this);
}
