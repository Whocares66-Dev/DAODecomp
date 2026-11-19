#include <new>

class Alert {
public:
    Alert();
};

class AlertPool {
public:
    Alert* Acquire();
    Alert* NewAlert();
};

// FUNCTION: 0x006294C0
Alert* AlertPool::NewAlert()
{
    Alert* p = Acquire();
    if (p) {
        new (p) Alert();
    }
    return p;
}
