#pragma once

namespace std {
class wstring {
public:
    int pad0[7];
    wstring();
    ~wstring();
    void operator=(const wstring& other);
};
}

class WStringArray {
public:
    std::wstring* items;
    int count;
    WStringArray(unsigned int count);
    void Clear();
    void Resize(unsigned int count);
};
