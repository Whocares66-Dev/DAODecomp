#pragma once
#include "Messages/Observable.h"
namespace SmartData
{
class ObserverNotification : public Messages::Observable
{
  public:
    Messages::Observable *GetObservable()
    {
        return this;
    }
};
} // namespace SmartData
