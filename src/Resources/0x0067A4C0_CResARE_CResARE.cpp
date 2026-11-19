#include <string.h>

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class CResGFF {
public:
    virtual ~CResGFF() {}
    int pad[0x15];
    CResGFF(unsigned short resType, const std::wstring& fileType, void* name);
};

class CResARE : public CResGFF {
public:
    CResARE(void* arg);
    virtual ~CResARE() {}
    int pad[0x2C];
};

static __forceinline const std::wstring& Id(const std::wstring& x) { return x; }

// FUNCTION: 0x0067A4C0
CResARE::CResARE(void* arg) : CResGFF(0x7dc, L"ARE ", arg) {
    strncpy((char*)this + 0x58, "ARE ", 4);
}
