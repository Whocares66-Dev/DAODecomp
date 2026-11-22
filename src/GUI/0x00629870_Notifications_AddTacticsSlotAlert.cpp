// Candidate for 0x00629870 Notifications::AddTacticsSlotAlert. Check: python tools/daocheck.py <this file>

#include "AlertPool.h"  // verified class header (tools/adopt.py)
class AlertIntSetter {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void vf8();  virtual void vf9();  virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20();
    virtual void Set(int value);
};

class NotifList {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void vf8();
    virtual void Refresh();
    std::vector<Alert*>* GetAddress_0xC();
};

class Notifications {
public:
    int pad0[0x68 / 4];
    NotifList alerts;   // +0x68
    int pad1[(0xA0 - 0x6C) / 4];
    AlertPool pool;     // +0xA0
    int FindByType(int type);
    void AddTacticsSlotAlert(int follower, int numTactics);
};

// FUNCTION: 0x00629870
void Notifications::AddTacticsSlotAlert(int follower, int numTactics)
{
    if (FindByType(6) == -1) {
        Alert* __restrict alert = pool.NewAlert();
        Alert* a = alert;
        reinterpret_cast<AlertIntSetter*>(reinterpret_cast<char*>(alert) + 0x58)->Set(6);
        reinterpret_cast<AlertIntSetter*>(reinterpret_cast<char*>(alert) + 0x160)->Set(numTactics);
        reinterpret_cast<AlertIntSetter*>(reinterpret_cast<char*>(alert) + 0x68)->Set(follower);
        alerts.GetAddress_0xC()->push_back(a);
        alerts.Refresh();
    }
}
