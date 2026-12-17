#pragma once
#include "ECBase/ECDynArray.h"

namespace Messages
{
class Observable;

class Observer
{
  public:
    Observer();
    Observer(const Observer &source) : observed(source.observed)
    {
    }
    virtual void OnNotify(void *message) = 0;
    virtual void OnNotifierDestroyed(Observable *observable);
    virtual ~Observer();
    void StopObserving(Observable *observable);       // 0x004E96B0
    void ObservableDestroyed(Observable *observable); // 0x004E96E0
    void Observe(Observable *observable);             // 0x004E9730
    void StopObservingAll();

  private:
    ECBase::ECDynArray<Observable *> observed;
};
} // namespace Messages
