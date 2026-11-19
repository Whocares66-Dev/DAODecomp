namespace std {
class wstring {
public:
    wstring(const wstring& source);
    ~wstring();
    char data[0x1c];
};
}

class LocString {
public:
    LocString(unsigned int stringId);
    unsigned char resolved;
    char pad0[3];
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
    void* GetText();
};

namespace GUI {
class GUILogin {
public:
    void ShowErrorResult(int a, int b, int c);
};
}

class GuiSystem {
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
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual GUI::GUILogin* vf60(int id);
};

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class OnlineFeatures {
public:
    std::wstring GetFeslErrorText(int code, int count, void* entries);
    void OnTermsOfServiceError(int code);
};

// FUNCTION: 0x00478D00
void OnlineFeatures::OnTermsOfServiceError(int code)
{
    std::wstring errorText = GetFeslErrorText(code, 0, 0);
    std::wstring copy(*(std::wstring*)LocString(0x5b691).GetText());
    if (g_clientExoApp != 0) {
        GuiSystem* gui = g_clientExoApp->guiSystem;
        if (gui != 0) {
            GUI::GUILogin* login = gui->vf60(0x27);
            if (login != 0) {
                login->ShowErrorResult(code, 0, 0);
            }
        }
    }
}
