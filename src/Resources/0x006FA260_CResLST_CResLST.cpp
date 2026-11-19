namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

extern "C" char* __cdecl strncpy(char* dst, const char* src, unsigned int count);

class CResGFF {
public:
    CResGFF(unsigned short resType, const std::wstring& fileType, void* name);
    virtual ~CResGFF();
    int pad[0x58 / 4 - 1];
};

class CResLST : public CResGFF {
public:
    CResLST(void* arg);
    virtual ~CResLST();
};

struct Holder {
    std::wstring s;
    Holder() : s(L"LST ") {}
};

// FUNCTION: 0x006FA260
CResLST::CResLST(void* arg)
    : CResGFF(0x814, Holder().s, arg)
{
    strncpy((char*)this + 0x58, "LST ", 4);
}
