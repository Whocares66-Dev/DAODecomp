// Candidate for 0x0072B5B0 GUI::GUIPartyPicker::OnShow. Check: python tools/daocheck.py <this file>

class CCParty {
public:
    void BuildPartyPickerList();
};

namespace Stub {
class GetByte_0xC_Holder {
public:
    unsigned char GetByte_0xC();
};
}

class CClientExoApp {
public:
    int pad0[0x36];
    Stub::GetByte_0xC_Holder pausedFlag;
    CCParty* GetParty();
    void SetPaused(unsigned int paused, int unk);
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class GUIScene {
public:
    virtual void OnShow();
    int pad0[0x2F];
};

class GUIPartyPicker : public GUIScene {
public:
    unsigned char unkC0;
    void OnShow();
};
}

// FUNCTION: 0x0072B5B0
void GUI::GUIPartyPicker::OnShow()
{
    CCParty* party = g_clientExoApp->GetParty();
    party->BuildPartyPickerList();
    unkC0 = g_clientExoApp->pausedFlag.GetByte_0xC();
    g_clientExoApp->SetPaused(0, 0);
    GUIScene::OnShow();
}
