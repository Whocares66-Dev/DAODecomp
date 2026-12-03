#pragma once

namespace Messages
{
class Observer;

class IObservable
{
  public:
    virtual ~IObservable()
    {
    }
    virtual void AddObserver(Observer *observer) = 0;
    virtual void RemoveObserver(Observer *observer) = 0;
    virtual void NotifyObservers(void *arg) = 0;
};
} // namespace Messages
