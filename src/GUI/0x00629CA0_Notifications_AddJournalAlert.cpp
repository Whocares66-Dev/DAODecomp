// Candidate for 0x00629CA0 Notifications::AddJournalAlert. Check: python tools/daocheck.py <this file>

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

class AlertBoolSetter {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void vf8();  virtual void vf9();  virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20();
    virtual void Set(bool value);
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

class Alert {
public:
    int pad0[0xA0 / 4];
    AlertSetter questRef;     // +0xA0
    int pad1[(0xC8 - 0xA4) / 4];
    AlertSetter nameSetter;   // +0xC8
    int pad2[(0xF0 - 0xCC) / 4];
    AlertBoolSetter questDone; // +0xF0
    int pad3[(0x170 - 0xF4) / 4];
    AlertTimer timer;          // +0x170

    void SetQuest(void* questResRef, void* questName, bool questCompleted);
};

class NotifList {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void vf8();
    virtual void Refresh();
};

class Notifications {
public:
    int pad0[0x68 / 4];
    NotifList alerts;   // +0x68
    void* GetOrCreateByType(int type);
    void HideUberAlert();
    void AddJournalAlert(unsigned int plot, unsigned int text, bool flag, unsigned int count);
};

// FUNCTION: 0x00629CA0
void Notifications::AddJournalAlert(unsigned int plot, unsigned int text, bool flag, unsigned int count)
{
    if (g_clientExoApp->GetGameMode() != 9) {
        Alert* a = (Alert*)GetOrCreateByType(1);
        if (a != 0) {
            a->SetQuest((void*)plot, (void*)text, flag);
            a->timer.SetDuration(count);
            alerts.Refresh();
        }
    }
}
