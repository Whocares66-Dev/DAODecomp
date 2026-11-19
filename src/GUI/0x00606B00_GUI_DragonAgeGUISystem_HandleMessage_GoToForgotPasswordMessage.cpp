namespace std {
struct wstring {
    char data[0x1c];
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};
}

class LocString {
public:
    LocString(unsigned int stringId);
    const std::wstring& GetText();
    unsigned char resolved;
    char pad0[3];
    int talkTableId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
    ~LocString() {}
};

class OnlineFeatures {
public:
};

// the callee takes its object in ecx and 0x1c bytes of stack (the url)
void __fastcall OpenWebPage(OnlineFeatures* self, std::wstring url);

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

namespace GUI {
class DragonAgeGUISystem {
public:
    bool HandleMessage_GoToForgotPasswordMessage(void* message);
};
}

// FUNCTION: 0x00606B00
bool GUI::DragonAgeGUISystem::HandleMessage_GoToForgotPasswordMessage(void* message)
{
    std::wstring text(LocString(0x61bbd).GetText());
    if (EclipseGame::Get() != 0) {
        OpenWebPage(EclipseGame::Get()->GetOnlineFeatures(), std::wstring(text));
    }
    return true;
}
