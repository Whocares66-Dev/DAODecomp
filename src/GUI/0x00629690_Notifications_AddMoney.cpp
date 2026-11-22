#include "AlertPool.h"  // verified class header (tools/adopt.py)
class CClientExoApp {
public:
    int GetGameMode();
};
extern CClientExoApp* g_clientExoApp;

class AlertType {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void vf8();  virtual void vf9();  virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20();
    virtual void SetType(int type);
};

inline Alert** ECBase::ECDynArray<Alert*>::At(unsigned int index)
{
    if (index < size()) {
        return &(*this)[index];
    }
    return &s_default;
}

class NotifList {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void vf8();
    virtual void Refresh();
    ECBase::ECDynArray<Alert*>* GetAddress_0xC();
};

class Notifications {
public:
    int pad0[0x68 / 4];
    NotifList alerts;   // +0x68
    int pad1[(0xA0 - 0x6C) / 4];
    AlertPool pool;     // +0xA0
    int FindByType(int type);
    void AddMoney(int amount);
};

// FUNCTION: 0x00629690
void Notifications::AddMoney(int amount)
{
    if (g_clientExoApp->GetGameMode() == 9)
        return;
    Alert* a;
    unsigned idx = FindByType(5);
    if (idx == -1) {
        Alert* __restrict alert = pool.NewAlert();
        Alert* tmp = alert;
        ((AlertType*)((char*)alert + 0x58))->SetType(5);
        ((std::vector<Alert*>*)alerts.GetAddress_0xC())->push_back(tmp);
        alerts.Refresh();
        a = alert;
    } else {
        a = *alerts.GetAddress_0xC()->At(idx);
    }
    if (a != 0) {
        ((AlertType*)((char*)a + 0x150))->SetType(1);
        ((AlertType*)((char*)a + 0x160))->SetType(amount);
        alerts.Refresh();
    }
}
