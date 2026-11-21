namespace std {
class wstring {
public:
    wstring(const wchar_t*);
    wstring(const wstring&);
    ~wstring();
    wstring& operator=(const wstring&);
    wstring& append(const wstring&);
    wstring operator+(const wstring&) const;
    int pad0;
    wchar_t buf[8];
    unsigned int size, cap;
};
}
namespace ECBase { class ECString { public: __forceinline ECString(const wchar_t* s) { ((std::wstring*)this)->std::wstring::wstring(s); } __forceinline ~ECString() { ((std::wstring*)this)->std::wstring::~wstring(); } int pad[7]; }; }
class LocString { public: LocString(unsigned int); const std::wstring& GetText(); int resolved, stringId; std::wstring text; int unk24; };
class OnlineFeatures { public: void SendOnlineTelemetry(unsigned int, unsigned int, const std::wstring&, int); std::wstring GetOnlineToken(); };
class EclipseGame { public: static EclipseGame* Get(); OnlineFeatures* GetOnlineFeatures(); };
void __fastcall OpenWebPage(OnlineFeatures*, std::wstring);
namespace GUI { class DragonAgeGUISystem { public: bool HandleMessage_GoToStoreMessage(void*); }; }
// FUNCTION: 0x0060B4D0
bool GUI::DragonAgeGUISystem::HandleMessage_GoToStoreMessage(void* message) {
    std::wstring text(LocString(0x5b995).GetText());
    if (EclipseGame::Get()) {
        ECBase::ECString empty(L"");
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x50535452, (const std::wstring&)empty, 0);
    }
    std::wstring token(L"");
    if (EclipseGame::Get())
        token = EclipseGame::Get()->GetOnlineFeatures()->GetOnlineToken();
    if (token.size) {
        text.append(std::wstring(L"?token=") + token);
    }
    OpenWebPage(EclipseGame::Get()->GetOnlineFeatures(), std::wstring(text));
    return true;
}



