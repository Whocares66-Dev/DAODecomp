#pragma once
#include "Messages/Observable.h"
namespace SmartData {
class ObserverNotification : public Messages::Observable {
public:
    ObserverNotification() { observers = 0; }
};
}
