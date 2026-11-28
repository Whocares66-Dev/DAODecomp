#pragma once
#include "Messages/IObservable.h"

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
    virtual void AddObserver(void *observer);
    virtual void RemoveObserver(void *observer);
    virtual void NotifyObservers(void *arg);
    void *observers; // a Core::Vector* (Observable.cpp: the observer array,
                     // allocated on the first AddObserver)
};
} // namespace Messages
