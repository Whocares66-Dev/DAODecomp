// Candidate for 0x00627D50 Alert::SetQuest. Check: python tools/daocheck.py <this file>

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

class Alert {
public:
    int pad0[0xA0 / 4];
    AlertSetter questRef;     // +0xA0
    int pad1[(0xC8 - 0xA4) / 4];
    AlertSetter nameSetter;   // +0xC8
    int pad2[(0xF0 - 0xCC) / 4];
    AlertBoolSetter questDone; // +0xF0

    void SetQuest(void* questResRef, void* questName, bool questCompleted);
};

// FUNCTION: 0x00627D50
void Alert::SetQuest(void* questResRef, void* questName, bool questCompleted)
{
    questRef.Set(questResRef);
    nameSetter.Set(questName);
    questDone.Set(questCompleted);
}
