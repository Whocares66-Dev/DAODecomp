namespace std {
class wstring {
public:
    int pad[7];
    wstring(const char* text);
    ~wstring();
};
}

class CClientExoApp {
public:
    int GetGameMode();
};
extern CClientExoApp* g_clientExoApp;

class QuestSlot {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void vf8();  virtual void vf9();  virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20();
    virtual void SetFlag(unsigned int flag);
};

class Alert {
public:
    int pad0[0x170 / 4];
    QuestSlot questSlot;  // +0x170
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
    Alert* GetOrCreateByType(int type);
    void AddCodexAlert(unsigned int entry, unsigned int flag);
};

// FUNCTION: 0x00629D00
void Notifications::AddCodexAlert(unsigned int entry, unsigned int flag)
{
    if (g_clientExoApp->GetGameMode() != 9)
    {
        Alert* a = GetOrCreateByType(2);
        if (a != 0)
        {
            {
                std::wstring empty("");
                a->SetQuest((void*)entry, &empty, false);
            }
            a->questSlot.SetFlag(flag);
            alerts.Refresh();
        }
    }
}
