#pragma once
// StringMap<T>: the engine's map from wide strings to T with a default value, 0x44 + sizeof(T) bytes
// (dev/2026-11-24-cluster-CO6.md). Morph::NodeInfo's constructor 0x0056B040 (which the library names
// Morph::NodeInfo::NodeInfo): stdext::hash_map's constructor on +0 (0x28 bytes), a std::wstring at +0x28, the
// default T at +0x44, T taken by value (ret 0x24). GetValueOrDefault 0x00569BA0 returns +0x44 when not found.
#include <xstring>
#include <hash_map>

template<class T>
class StringMap {
public:
    StringMap(T defaultValue);
    ~StringMap();                                // 0x0056A2A0
    T* FindOrDefault(const std::wstring& key);   // 0x00680000 (<Morph::NodeInfo>): find, else &defaultValue

    stdext::hash_map<std::wstring, T> map;       // +0x00
    std::wstring name;                           // +0x28 (default-constructed; not read yet)
    T defaultValue;                              // +0x44
};
