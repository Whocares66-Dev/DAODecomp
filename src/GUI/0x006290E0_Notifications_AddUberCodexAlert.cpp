namespace std {
template<class T> struct vector {
    void push_back(const T& v);
};
}

class AlertTypeSetter {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void vf8();  virtual void vf9();  virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20();
    virtual void SetType(int type);
};

class Alert {
public:
    Alert();
    int pad0[0x58 / 4];
    AlertTypeSetter typeSetter;  // +0x58
    int pad1[(0xA0 - 0x5C) / 4];
    AlertTypeSetter setter2;     // +0xA0
    int pad2[(0xC8 - 0xA4) / 4];
    AlertTypeSetter setter3;     // +0xC8
    int pad3[(0xF0 - 0xCC) / 4];
    AlertTypeSetter setter4;     // +0xF0
    int pad4[(0x180 - 0xF4) / 4];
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
    int pad0[0x84 / 4];
    NotifList uberAlerts;  // +0x84
    void AddUberCodexAlert(void* resref, void* name);
    __forceinline void SetupAndPush(Alert* __restrict alert, Alert* a, void* resref, void* name)
    {
        alert->typeSetter.SetType(2);
        alert->setter2.SetType((int)resref);
        alert->setter3.SetType((int)name);
        alert->setter4.SetType(0);
        uberAlerts.GetAddress_0xC()->push_back(a);
        uberAlerts.Refresh();
    }
};

// FUNCTION: 0x006290E0
void Notifications::AddUberCodexAlert(void* resref, void* name)
{
    Alert* __restrict alert = new Alert();
    SetupAndPush(alert, alert, resref, name);
}



