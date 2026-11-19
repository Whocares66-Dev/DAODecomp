namespace std {
template<class K, class V> class map {
public:
    int pad[26];
    V& operator[](const K& key);
};
class wstring {
public:
    int pad0;
    wchar_t buf[8];
    unsigned size;
    unsigned cap;
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    void operator=(const wstring& other);
    const wchar_t* c_str() const { const wchar_t* p = *(wchar_t* const*)buf; return cap >= 8 ? p : buf; }
};
}

namespace ECBase {
class ECString {
public:
    int unk0;
    void Assign(void* value);
};
}

namespace Multithreading {
class ScopedLock {
public:
    int pad[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    bool Unlock();
};
}

extern unsigned short DAT_00AF02C0;

namespace Console {
class Console {
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void* vfunction4(void* text, int flag);
    virtual void vfunction5();
    virtual void vfunction6();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void vfunction10();
    virtual void vfunction11();
    virtual void vfunction12(void* text, int channel, int flag, float seconds);
    int pad0[(0x80 - 4) / 4];
    std::map<unsigned short, std::wstring> unk80;
    unsigned char pad1[0xEC - 0x80 - 0x68];
    unsigned char unkEC;
    unsigned char pad2[0x118 - 0xED];
    int unk118[8];
    static float s_lineDuration;
    static std::wstring s_result;
    void SetOpen(unsigned char open);
    void HandleCharacter(unsigned short ch);
    void* OnCharacter(unsigned short ch);
};
}

// FUNCTION: 0x00844420
void* Console::Console::OnCharacter(unsigned short ch)
{
    Multithreading::ScopedLock lock(&unk118, false);
    lock.Lock(-1);
    if (unkEC == 0) {
        if (ch == DAT_00AF02C0) {
            SetOpen(1);
        } else {
            std::wstring tmp(unk80[ch]);
            {
                std::wstring cmd(tmp.c_str());
                s_result = *(std::wstring*)vfunction4(&cmd, 0);
            }
            {
                std::wstring out(s_result.c_str());
                vfunction12(&out, 1, 0, s_lineDuration);
            }
            lock.Unlock();
            return &s_result;
        }
    } else {
        HandleCharacter(ch);
    }
    ((ECBase::ECString&)s_result).Assign((void*)L"");
    lock.Unlock();
    return &s_result;
}
