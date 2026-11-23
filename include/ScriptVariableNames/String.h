#pragma once
#include <new>
#include <xutility>
namespace std {
class wstring {
public:
    int pad0;
    union { wchar_t buf[8]; wchar_t* ptr; };
    int length;
    unsigned capacity;
    wstring(const wstring&);
    ~wstring();
};
}
namespace ECBase {
class ECString : public std::wstring {
public:
    bool operator==(const ECString& other);
    bool operator==(unsigned short* text) const;
};
}
