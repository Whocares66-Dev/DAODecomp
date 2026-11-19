namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad0;
    unsigned size;
    int pad1;
    wstring(const wchar_t* s);
    wstring() {}
    wstring(const wstring& o);
    ~wstring();
    wstring& operator=(const wstring& o);
    void append(const wstring& s);
    wstring operator+(const wstring& right) const;
};
}

class LocString {
public:
    int pad0[2];
    std::wstring text;
    int pad1;
    LocString(unsigned int stringId);
    std::wstring* GetText();
};

class OnlineFeatures;

void __fastcall OpenWebPage(OnlineFeatures* self, std::wstring url);

class OnlineFeatures {
public:
    std::wstring GetOnlineToken();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

namespace GUI {
class GUIContentManager {
public:
    bool OpenRedeemCodePage();
};
}

// FUNCTION: 0x004A9570
bool GUI::GUIContentManager::OpenRedeemCodePage()
{
    std::wstring title(*LocString(0x5b996).GetText());
    std::wstring token(L"");
    if (EclipseGame::Get()) {
        token = EclipseGame::Get()->GetOnlineFeatures()->GetOnlineToken();
    }
    if (token.size != 0) {
        title.append(std::wstring(L"?token=") + token);
    }
    OpenWebPage(EclipseGame::Get()->GetOnlineFeatures(), title);
    return true;
}
