#pragma once

namespace std {
class wstring {
public:
    int unk0; wchar_t buf[8]; int length; unsigned capacity;
    wstring(); ~wstring();
    wstring& operator=(const wstring& other);
    __forceinline wchar_t* chars() { return capacity >= 8 ? *(wchar_t**)buf : buf; }
};
}
namespace std { template<class T> class vector { int pad[4]; public: vector(unsigned int count); ~vector(); }; }
namespace ECBase {
template <class T> struct ECDynArray : std::vector<T> {
    __forceinline ECDynArray(unsigned int count) : std::vector<T>(count) {}
    void Clear();
    ~ECDynArray();
};
}
class Resources {
public:
    void* resource;
    ~Resources();
    void Release();
    static Resources FindNoWait(void* name, unsigned int mode);
};
class ScriptCache {
public:
    ECBase::ECDynArray<unsigned int> preloaded;
    std::wstring extension;
    ScriptCache(std::wstring* path);
    void FUN_005ABD70(Resources* r);
    void Preload(std::wstring* name);
    ~ScriptCache();
};

