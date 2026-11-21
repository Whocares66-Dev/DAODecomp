namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& o);
    wstring operator+(const wchar_t* b);
    wstring operator+(const wstring& b);
    int pad0;
    wchar_t buf[8];
    unsigned size;
    unsigned res;
};
}

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

namespace Console {
template<class T> class TemplateConsoleFunc {
public:
    virtual void* Slot0();
    virtual void* Slot1();
    virtual void* Slot2();
    virtual std::wstring& GetName();
    virtual void* Slot4();
    virtual void* Slot5();
    virtual void* Slot6();
    virtual void* Slot7();
    static ECBase::ECString s_result;
    void* Execute(void* args);
    int pad0[7];
    T function;
};
}

// FUNCTION: 0x00844D80
template<> void* Console::TemplateConsoleFunc<const wchar_t* (*)(const wchar_t*)>::Execute(void* args)
{
    std::wstring local_64;

    local_64 = this->GetName() + L"." + *(std::wstring*)args;
    const wchar_t* arg = ((std::wstring*)args)->res >= 8
        ? *(const wchar_t**)((char*)args + 4)
        : (const wchar_t*)((char*)args + 4);
    const wchar_t* p = this->function(arg);
    if (p == 0) {
        *(std::wstring*)&s_result = std::wstring(L"");
    } else {
        s_result.Assign(p);
    }
    return &s_result;
}


