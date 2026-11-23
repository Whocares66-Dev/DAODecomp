#pragma once
#include "Messages/IObservable.h"

namespace Core { struct Vector; }

namespace Messages {
class Observable : public IObservable {
public:
    virtual ~Observable();
    virtual void AddObserver(void* observer);
    virtual void RemoveObserver(void* observer);
    virtual void NotifyObservers(void* arg);
    Core::Vector* observers;
};
}

