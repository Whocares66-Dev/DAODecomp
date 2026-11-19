// Candidate for 0x00768AE0 GameModePartyPicker::HandleMessage_SelectPartyMemberUnderCursorMessage.

namespace SmartData {
template<class T, int N>
class Attribute {
public:
    T Get();
};
}

class CCParty {
public:
    char pad0[0x74];
    SmartData::Attribute<int, 0x1c> partyPickerGuiStatus;
};

class GuiSystem {
public:
    virtual void unkSlot0();
    virtual void unkSlot1();
    virtual void unkSlot2();
    virtual void unkSlot3();
    virtual void unkSlot4();
    virtual void unkSlot5();
    virtual void unkSlot6();
    virtual void unkSlot7();
    virtual void unkSlot8();
    virtual void unkSlot9();
    virtual void unkSlotA();
    virtual void unkSlotB();
    virtual void unkSlotC();
    virtual void unkSlotD(int code);
    virtual void unkSlotE();
    virtual void unkSlotF();
    virtual void unkSlot10();
    virtual void unkSlot11();
    virtual void unkSlot12();
    virtual void unkSlot13();
    virtual void unkSlot14();
    virtual void unkSlot15();
    virtual void unkSlot16();
    virtual void unkSlot17();
    virtual void unkSlot18();
    virtual void unkSlot19();
    virtual void unkSlot1A();
    virtual void unkSlot1B();
    virtual void unkSlot1C();
    virtual void unkSlot1D();
    virtual void unkSlot1E();
    virtual void unkSlot1F();
    virtual void unkSlot20();
    virtual void unkSlot21();
    virtual void unkSlot22();
    virtual void unkSlot23();
    virtual void unkSlot24();
    virtual void unkSlot25();
    virtual void unkSlot26();
    virtual void unkSlot27();
    virtual void unkSlot28();
    virtual void unkSlot29();
    virtual void unkSlot2A();
    virtual void unkSlot2B();
    virtual void unkSlot2C();
    virtual void unkSlot2D();
    virtual void unkSlot2E();
    virtual void unkSlot2F();
    virtual void unkSlot30();
    virtual void unkSlot31();
    virtual void unkSlot32();
    virtual void unkSlot33();
    virtual void unkSlot34();
    virtual void unkSlot35();
    virtual void unkSlot36();
    virtual void unkSlot37();
    virtual void unkSlot38();
    virtual void unkSlot39();
    virtual void unkSlot3A();
    virtual void unkSlot3B();
    virtual void unkSlot3C();
    virtual void unkSlot3D();
    virtual void unkSlot3E();
    virtual void unkSlot3F();
    virtual void unkSlot40();
    virtual void unkSlot41();
    virtual void unkSlot42();
    virtual void unkSlot43();
    virtual void unkSlot44();
    virtual void unkSlot45();
    virtual void unkSlot46();
    virtual bool unkSlot47();
};

struct CClientExoApp_data {
    char pad0[0x158];
    GuiSystem* guiSystem;
};

class CClientExoApp {
public:
    CClientExoApp_data CClientExoApp_data;
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class StageEntry {
public:
    char pad0[8];
    int state;
    char pad1[4];
    bool isLeader;
};

class GameModePartyPicker {
public:
    char pad0[0xa0];
    bool showing;
    bool leaving;
    StageEntry* PickEntryUnderCursor();
    void SelectEntry(StageEntry* entry);
    void DeselectEntry(StageEntry* entry);
    static void __fastcall RedrawMouseOverTint(StageEntry* entry);
    bool HandleMessage_SelectPartyMemberUnderCursorMessage(void* msg);
};

// FUNCTION: 0x00768AE0
bool GameModePartyPicker::HandleMessage_SelectPartyMemberUnderCursorMessage(void* msg)
{
    if (showing || leaving)
        return true;
    if (g_clientExoApp->GetParty()->partyPickerGuiStatus.Get() != 2)
        return true;
    if (g_clientExoApp->CClientExoApp_data.guiSystem->unkSlot47())
        return true;
    StageEntry* entry = PickEntryUnderCursor();
    if (entry == 0 || entry->isLeader)
        return true;
    switch (entry->state) {
    case 1:
        DeselectEntry(entry);
        break;
    case 2:
        SelectEntry(entry);
        break;
    }
    RedrawMouseOverTint(entry);
    return true;
}
