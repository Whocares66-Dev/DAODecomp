// Candidate for 0x00629870 Notifications::AddTacticsSlotAlert. Check: python tools/daocheck.py <this file>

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

class Alert {
public:
    int pad0[0x58 / 4];
    AlertIntSetter a58;    // +0x58
    int pad1[(0x68 - 0x5C) / 4];
    AlertIntSetter a68;    // +0x68
    int pad2[(0x160 - 0x6C) / 4];
    AlertIntSetter a160;   // +0x160
};

class AlertPool {
public:
    Alert* NewAlert();
};

namespace std {
template<class T> class vector {
public:
    void push_back(const T& value);
};
}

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
        alert->a58.Set(6);
        alert->a160.Set(numTactics);
        alert->a68.Set(follower);
        alerts.GetAddress_0xC()->push_back(a);
        alerts.Refresh();
    }
}
