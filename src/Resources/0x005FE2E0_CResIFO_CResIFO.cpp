#include <string.h>

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    wstring(const wstring&);
    ~wstring();
};
}

class CResGFF {
public:
    CResGFF(unsigned short resType, const std::wstring& fileType, void* name);
    virtual ~CResGFF();
    char pad0[0x58 - 4];
};

class CResIFO : public CResGFF {
public:
    CResIFO(void* arg);
    virtual ~CResIFO();
};

// FUNCTION: 0x005FE2E0
CResIFO::CResIFO(void* arg) : CResGFF(0x7de, L"IFO ", arg)
{
    strncpy((char*)this + 0x58, "IFO ", 4);
}
