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
    Observable()
    {
        observers = 0;
    }
    virtual ~Observable();
    virtual void AddObserver(Observer *observer);
    virtual void RemoveObserver(Observer *observer);
    virtual void NotifyObservers(void *arg);
    ECBase::ECDynArray<Observer *> *observers; // allocated on the first AddObserver
};
} // namespace Messages
