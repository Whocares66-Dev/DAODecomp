// Candidate for 0x00629C20 Notifications::AddScreenshotAlert. Check: python tools/daocheck.py <this file>

class CClientExoApp {
public:
    int GetGameMode();
};
extern CClientExoApp* g_clientExoApp;

class AlertSetter {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void vf8();  virtual void vf9();  virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20();
    virtual void Set(void* value);
};

class AlertTimer {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void vf8();  virtual void vf9();  virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20();
    virtual void SetDuration(unsigned value);
};

class NotifList {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void vf8();
    virtual void Refresh();
};

class ScreenAlert {
public:
    int pad0[0x100 / 4];
    AlertSetter s100;    // +0x100
    int pad1[(0x128 - 0x104) / 4];
    AlertSetter s128;    // +0x128
    int pad2[(0x170 - 0x12C) / 4];
    AlertTimer s170;     // +0x170
};

class Notifications {
public:
    int pad0[0x68 / 4];
    NotifList alerts;   // +0x68
    void* GetOrCreateByType(int type);
    void AddScreenshotAlert(unsigned int a, unsigned int b, unsigned int c);
};

// FUNCTION: 0x00629C20
void Notifications::AddScreenshotAlert(unsigned int a, unsigned int b, unsigned int c)
{
    if (g_clientExoApp->GetGameMode() != 9) {
        ScreenAlert* s = (ScreenAlert*)GetOrCreateByType(0);
        if (s != 0) {
            s->s100.Set((void*)a);
            s->s128.Set((void*)b);
            s->s170.SetDuration(c);
            alerts.Refresh();
        }
    }
}
