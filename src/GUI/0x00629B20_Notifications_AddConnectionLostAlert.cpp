namespace std {
template<class T> struct vector {
    void push_back(const T& v);
};
}

class CClientExoApp {
public:
    int GetGameMode();
};
extern CClientExoApp* g_clientExoApp;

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
    int pad0[0x58 / 4];
    AlertTypeSetter typeSetter;  // +0x58
};

class AlertPool {
public:
    Alert* NewAlert();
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
    void AddConnectionLostAlert();
};

// FUNCTION: 0x00629B20
void Notifications::AddConnectionLostAlert()
{
    if (g_clientExoApp->GetGameMode() == 9)
        return;
    if (FindByType(12) != -1)
        return;
    {
        Alert* a = pool.NewAlert();
        a->typeSetter.SetType(12);
        alerts.GetAddress_0xC()->push_back(a);
    }
    alerts.Refresh();
}
