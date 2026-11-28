#include <windows.h>
class GMutex
{
  public:
    void Lock();
    void Unlock();
    char pad[0x1c];
};
class GWaitCondition
{
  public:
    void Notify();
};
class GThread
{
  public:
    char pad[0x2c];
    DWORD_PTR unk2C;
    int FUN_00418BA0();
};
void __fastcall FUN_00418B40(GThread *);
class State
{
  public:
    int *unk0;
    GMutex mutex;
    GWaitCondition condition;
    void FUN_00972C50(GThread **);
};
extern State *DAT_00C1D3E4;
// Runs a thread, removes it from the thread list, and notifies waiters when
// empty.
// FUNCTION: 0x00418D50
DWORD WINAPI FUN_00418D50(GThread *thread)
{
    GThread *current = thread;
    if (current->unk2C != (DWORD_PTR)-1)
        SetThreadAffinityMask(GetCurrentThread(), current->unk2C);
    int result = current->FUN_00418BA0();
    FUN_00418B40(current);
    thread = current;
    State *list = DAT_00C1D3E4;
    list->mutex.Lock();
    list->FUN_00972C50(&thread);
    if (!list->unk0 || !*list->unk0)
        list->condition.Notify();
    list->mutex.Unlock();
    return result;
}
