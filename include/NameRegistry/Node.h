#pragma once

namespace std {
class wstring {
public:
    wchar_t* ptr;
    unsigned int size;
    unsigned int cap;
    union { wchar_t buf[8]; };
    ~wstring();
};
}

class Resources {
public:
    void Release();
};

namespace NameRegistry {
class Node {
public:
    std::wstring name;
    Resources* res;
    int pad1[7];
    ~Node();
};
}
