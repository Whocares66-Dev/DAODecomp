// Candidate for 0x00478AA0 OnlineFeatures::Disconnect.

namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

void* FUN_0041E260();

class LogTarget {
public:
    virtual void vfunc00();
    virtual void vfunc04();
    virtual void vfunc08();
    virtual void vfunc0C();
    virtual void vfunc10();
    virtual void vfunc14();
    virtual void vfunc18();
    virtual void vfunc1C();
    virtual void vfunc20();
    virtual void vfunc24();
    virtual void vfunc28();
    virtual void vfunc2C();
    virtual void vfunc30();
    virtual void vfunc34();
    virtual void vfunc38();
    virtual void vfunc3C();
    virtual void vfunc40();
    virtual void vfunc44();
    virtual void vfunc48();
    virtual void vfunc4C();
    virtual void vfunc50();
    virtual void vfunc54();
    virtual void vfunc58();
    virtual void vfunc5C();
    virtual void vfunc60(int level, const char* msg);
};

extern std::wstring g_emptyString;

class OnlineFeatures {
public:
    void Disconnect();
    void SetCurrentAccountName(const std::wstring& name);
private:
    char pad0[0xDC];
    unsigned char unkDC;
};

// FUNCTION: 0x00478AA0
void OnlineFeatures::Disconnect()
{
    if (unkDC != 0) {
        LogTarget* target = (LogTarget*)FUN_0041E260();
        if (target != 0) {
            target->vfunc60(5, "Disconnect");
        }
        SetCurrentAccountName(g_emptyString);
    }
}
