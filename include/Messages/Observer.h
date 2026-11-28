#pragma once
#include <vector>

namespace Messages
{
class Observable;

class Observer
{
  public:
    Observer();
    Observer(const Observer &source);
    virtual void OnNotify(void *message) = 0;
    virtual void OnNotifierDestroyed(void *attribute);
    virtual ~Observer();
    void StopObserving(void *observable);
    void ObservableDestroyed(void *observable);
    void Observe(void *observable);
    void StopObservingAll();

  private:
    class ObservedList : public std::vector<Observable *>
    {
      public:
        explicit ObservedList(unsigned count);
        unsigned count() const;
        Observable *&atOrDefault(unsigned index);
    } observed;
};
} // namespace Messages
