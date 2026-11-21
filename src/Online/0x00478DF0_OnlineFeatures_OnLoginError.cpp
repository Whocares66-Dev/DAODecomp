namespace std {
struct wstring {
    int allocator; wchar_t buf[8]; unsigned int size; unsigned int capacity;
    ~wstring() throw();
};
}
namespace GUI {
class GUILogin {
public:
    void ShowErrorResult(int code, int a, int b);
};
}
class IGUISystem {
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
    virtual GUI::GUILogin* GetLogin(int id);
};
class CClientExoApp {
public:
    char pad0[0x158];
    IGUISystem* guiSystem;
};
extern CClientExoApp* g_clientExoApp;
class OnlineFeatures {
public:
    void OnLoginError(int code);
    std::wstring GetFeslErrorText(int code, int count, void* entries);
};
// Carry the error bits through a pointer-valued inline argument so VC8 preserves
// code in esi and this in edi when generating the security-cookie prologue.
// The encoded pointer is never dereferenced.
__forceinline void ReportLoginError(int* codeBits, OnlineFeatures* self)
{
    int error = reinterpret_cast<int>(codeBits);
    if (g_clientExoApp != 0) {
        IGUISystem* gs = g_clientExoApp->guiSystem;
        if (gs != 0) {
            GUI::GUILogin* login = gs->GetLogin(0x27);
            if (login != 0) {
                login->ShowErrorResult(error, 0, 0);
            }
        }
    }
    std::wstring text = self->GetFeslErrorText(error, 0, 0);
}
// FUNCTION: 0x00478DF0
void OnlineFeatures::OnLoginError(int code) { ReportLoginError(reinterpret_cast<int*>(code), this); }

