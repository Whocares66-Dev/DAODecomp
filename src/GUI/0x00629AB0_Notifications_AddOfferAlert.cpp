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

class Alert {
public:
    int pad0[0x58 / 4];
    AlertType type;     // +0x58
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
    std::vector<Alert*>* GetAddress_0xC();
};

class Notifications {
public:
    int pad0[0x68 / 4];
    NotifList alerts;   // +0x68
    int pad1[(0xA0 - 0x6C) / 4];
    AlertPool pool;     // +0xA0
    int FindByType(int type);
    void AddOfferAlert();
};

// FUNCTION: 0x00629AB0
void Notifications::AddOfferAlert()
{
    if (g_clientExoApp->GetGameMode() == 9)
        return;
    if (FindByType(9) != -1)
        return;
    {
        Alert* a = pool.NewAlert();
        a->type.SetType(9);
        alerts.GetAddress_0xC()->push_back(a);
    }
    alerts.Refresh();
}
