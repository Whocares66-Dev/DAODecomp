#pragma once

namespace Messages
{
class IObservable
{
  public:
    virtual ~IObservable()
    {
    }
    virtual void AddObserver(void *observer) = 0;
    virtual void RemoveObserver(void *observer) = 0;
    virtual void NotifyObservers(void *arg) = 0;
};
} // namespace Messages
