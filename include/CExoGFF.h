#pragma once

namespace std {
struct wstring {
    int unk0;
    int u[4];
    int size14;
    unsigned int capacity;
    wstring();
    wstring(const wchar_t*);
    ~wstring();
    const wchar_t* c_str() const {
        return capacity >= 8 ? (const wchar_t*)u[0] : (const wchar_t*)u;
    }
};
}

struct ResRefBuffer { char data[65]; };

class CResRef {
public:
    int pad[0x4c / 4];
    ResRefBuffer CopyLowered(void*);
};

class CResGFF {
public:
    virtual ~CResGFF();
    CResGFF(unsigned short, const std::wstring&, void*);
    int pad[(0x68 - 4) / 4];
    CResRef resRef;
};

class CExoGFF : public CResGFF {
public:
    virtual ~CExoGFF();  // slot 0, 0x00A388D0
    CExoGFF(void*, unsigned short);
    std::wstring name;  // +0xB4
    int unkD0;
    int unkD4;  // allocation size 0xD8
};

