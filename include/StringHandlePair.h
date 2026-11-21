#pragma once

namespace std {
struct wstring {
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};
}

class Resources {
public:
    Resources(const Resources& other);
    void Release();
};

class StringHandlePair {
public:
    ~StringHandlePair();
    StringHandlePair(const std::wstring& name, const void* handle);
    StringHandlePair(const StringHandlePair& source);
    std::wstring text;
    Resources res;
};
