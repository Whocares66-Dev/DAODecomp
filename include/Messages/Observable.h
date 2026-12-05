#pragma once
#include "Messages/IObservable.h"

namespace ECBase
{
template <class T> class ECDynArray;
}

namespace Messages
{
class Observable : public IObservable
{
  public:
    __forceinline Observable()
    {
        observers = 0;
    }
    virtual ~Observable();
    virtual void AddObserver(Observer *observer);
    virtual void RemoveObserver(Observer *observer);
    virtual void NotifyObservers(void *arg);
    // Non-virtual tail-call thunk to vftable slot 3 (0x00868040: mov eax,[ecx]; mov eax,[eax+0xc]; jmp eax).
    inline __declspec(noinline) void TailCallNotifyObservers(void *arg)
    {
        NotifyObservers(arg);
    }
    ECBase::ECDynArray<Observer *> *observers; // allocated on the first AddObserver
};
} // namespace Messages
