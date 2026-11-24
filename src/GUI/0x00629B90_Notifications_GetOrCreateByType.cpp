#include "AlertPool.h"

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
    void* GetOrCreateByType(int type);
};

// FUNCTION: 0x00629B90
void* Notifications::GetOrCreateByType(int type)
{
    int idx = FindByType(type);
    void* result;
    if (idx < 0) {
        void* r = pool.NewAlert();
        Alert* a = (Alert*)r;
        result = r;
        if (r != 0) {
            reinterpret_cast<AlertTypeSetter*>((char*)a + 0x58)->SetType(type);
            reinterpret_cast<std::vector<Alert*>*>(alerts.GetAddress_0xC())->push_back(a);
        }
    } else {
        result = *alerts.GetAddress_0xC()->GetOrDefault(idx);
    }
    return result;
}
