void operator_delete(void* p) throw();

namespace std {
class wstring {
public:
    int hdr;
    wchar_t buf[8];
    unsigned size;
    unsigned res;
    wstring() {}
    ~wstring();
};
class string {
public:
    int hdr;
    char buf[16];
    unsigned size;
    unsigned res;
    void _Tidy() {
        if (res >= 16) {
            operator_delete(*(void**)buf);
        }
        res = 15;
        size = 0;
        buf[0] = 0;
    }
    __forceinline ~string() throw() { _Tidy(); }
    const char* c_str() const { return (res >= 16) ? *(const char* const*)buf : buf; }
};
}

extern int DAT_00ADEE0C;

namespace ECBase {
class ECString {
public:
    std::wstring Trim(const wchar_t* chars);
    std::string FUN_004C3AE0();
    char pad0[0x1c];
};
}

namespace GUI {
class GuiMovie {
public:
    void Invoke(const char* method, void* a, void* b, int c);
};

class ScaleformManager {
public:
    GuiMovie* FindMovie(void* name);
};

class InvokeCallbackMessage {
public:
    int pad0;
    char name[0x1c];
    ECBase::ECString str20;
    ECBase::ECString str3c;
};

class DragonAgeGUISystem {
public:
    char pad0[0x120];
    ScaleformManager* scaleformManager;
    bool HandleMessage_InvokeCallbackMessage(InvokeCallbackMessage* message);
};
}

// FUNCTION: 0x0060ED40
bool GUI::DragonAgeGUISystem::HandleMessage_InvokeCallbackMessage(InvokeCallbackMessage* message)
{
    GuiMovie* movie = scaleformManager->FindMovie(&message->name);
    if (movie != 0) {
        std::wstring a = message->str3c.Trim((const wchar_t*)&DAT_00ADEE0C);
        struct V { int type; int p1; const wchar_t* str; int p3;
            __forceinline V() : type(0) {}
            __forceinline V(const wchar_t* s) : type(5), str(s) {} };
        V result;
        V args((a.res >= 8) ? *(wchar_t**)a.buf : a.buf);
        movie->Invoke(message->str20.FUN_004C3AE0().c_str(), &result, &args, 1);
        return true;
    }
    return false;
}
