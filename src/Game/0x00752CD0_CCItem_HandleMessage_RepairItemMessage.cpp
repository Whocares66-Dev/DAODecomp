// Candidate for 0x00752CD0 CCItem::HandleMessage_RepairItemMessage.

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int bufOrPtr[5];
    unsigned int size;
    unsigned int capacity;
};
}

namespace GUI {
class GUIManager {
public:
    static GUIManager* Get();
    void PlayGUISound(int row, std::wstring* column);
};
}

class SmartIntAttr {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void Slot21(int value);
};

class CCItem {
public:
    bool HandleMessage_RepairItemMessage(void* message);
    int pad0[0x5E0 / 4];
    SmartIntAttr damaged;
};

// FUNCTION: 0x00752CD0
bool CCItem::HandleMessage_RepairItemMessage(void* message)
{
    {
        std::wstring column(L"Click");
        GUI::GUIManager::Get()->PlayGUISound(0x4d, &column);
    }
    damaged.Slot21(0);
    return true;
}
