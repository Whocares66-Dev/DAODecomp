void* operator_new(unsigned int size);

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

class AlertField {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void vf8();  virtual void vf9();  virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20();
    virtual void SetValue(int v);
};

class Alert {
public:
    Alert();
    int pad0[0x58 / 4];
    AlertTypeSetter typeSetter;  // +0x58
    int pad1[(0xA0 - 0x5C) / 4];
    AlertField f0A0;             // +0xA0
    int pad2[(0xC8 - 0xA4) / 4];
    AlertField f0C8;             // +0xC8
    int pad3[(0xF0 - 0xCC) / 4];
    AlertField f0F0;             // +0xF0
    int pad4[(0x160 - 0xF4) / 4];
    AlertField f160;             // +0x160
    int pad5[(0x180 - 0x164) / 4];
};

class UberAlertAttr {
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
    UberAlertAttr uberAlerts;    // +0x84
    void AddUberQuestAlert(void* questResRef, void* questName, int priority);
    __forceinline void SetupAndPush(Alert* __restrict alert, Alert* a, void* questResRef, void* questName, int priority)
    {
        alert->typeSetter.SetType(1);
        alert->f0A0.SetValue((int)questResRef);
        alert->f0C8.SetValue((int)questName);
        alert->f0F0.SetValue(0);
        alert->f160.SetValue(priority);
        uberAlerts.GetAddress_0xC()->push_back(a);
        uberAlerts.Refresh();
    }
};

// FUNCTION: 0x00628FE0
void Notifications::AddUberQuestAlert(void* questResRef, void* questName, int priority)
{
    Alert* __restrict alert = new Alert();
    SetupAndPush(alert, alert, questResRef, questName, priority);
}
