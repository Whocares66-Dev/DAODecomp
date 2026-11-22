#pragma once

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
