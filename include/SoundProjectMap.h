#pragma once
#include <windows.h>
namespace ECBase { class ECString; }
namespace std {
template<class K, class V> class map {
public:
    void* find(void* out, void* key);
    int* operator[](void* key);
};
}
template<class T> class WStringMap : public std::map<ECBase::ECString, T> {
public:
    WStringMap(T default_value);
    void ClearAndDeleteValues();
    ~WStringMap();
    char pad[0x2c];
};
class SoundProjectMap {
public:
    SoundProjectMap();
    ~SoundProjectMap();
    unsigned char LoadProject(void* name, unsigned char precache);
    WStringMap<void*> map;
};
