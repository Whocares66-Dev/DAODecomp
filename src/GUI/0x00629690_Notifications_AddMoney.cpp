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

class Alert;
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
    int unk0;
    T* first;
    T* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    T* At(unsigned int index) {
        if (index < size()) {
            return &(*this)[index];
        }
        return &s_default;
    }
};
}

class Alert {
public:
    int pad0[0x58 / 4];
    AlertType type;     // +0x58
    int pad1[(0x150 - 0x5C) / 4];
    AlertType sub150;   // +0x150
    int pad2[(0x160 - 0x154) / 4];
    AlertType sub160;   // +0x160
};

class AlertPool {
public:
    Alert* NewAlert();
};

namespace std {
template <class T>
struct vector {
    void push_back(const T& value);
};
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
        alert->type.SetType(5);
        ((std::vector<Alert*>*)alerts.GetAddress_0xC())->push_back(tmp);
        alerts.Refresh();
        a = alert;
    } else {
        a = *alerts.GetAddress_0xC()->At(idx);
    }
    if (a != 0) {
        a->sub150.SetType(1);
        a->sub160.SetType(amount);
        alerts.Refresh();
    }
}
