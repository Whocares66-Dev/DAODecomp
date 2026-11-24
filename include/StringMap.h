#pragma once
// StringMap<T>: the engine's map from wide strings to T with a default value, 0x44 + sizeof(T) bytes
// (dev/2026-11-24-cluster-CO6.md). Morph::NodeInfo's constructor 0x0056B040 (which the library names
// Morph::NodeInfo::NodeInfo): stdext::hash_map's constructor on +0 (0x28 bytes), a std::wstring at +0x28, the
// default T at +0x44, T taken by value (ret 0x24). GetValueOrDefault 0x00569BA0 returns +0x44 when not found.
// The default value has a default (Morph's targets pair constructor 0x0056C690 builds its StringMap with a pushed 0).
#include <xstring>
#include <hash_map>
#include <utility>

template<class T>
class StringMap {
public:
    typedef stdext::hash_map<std::wstring, T> Map;
    typedef std::pair<typename Map::iterator, bool> Cursor;

    StringMap(T defaultValue = T());
    ~StringMap();                                // 0x0056A2A0
    T* FindOrDefault(const std::wstring& key);   // 0x00680000 (<Morph::NodeInfo>): find, else &defaultValue

    // the engine maps' cursor walk (ECHashMap's First/GetValue/Next): ~Morph 0x0056EC40 walks its nodes so, the
    // cursor's copy of the iterator keeping every checked-iterator test the exe makes
    __forceinline Cursor First() {
        Cursor cursor;
        if (!map.empty()) {
            cursor.first = map.begin();
            cursor.second = true;
        }
        return cursor;
    }
    __forceinline T& GetValue(Cursor& cursor) {
        return cursor.second ? cursor.first->second : defaultValue;
    }
    __forceinline void Next(Cursor& cursor) {
        if (cursor.second) {
            ++cursor.first;
            if (cursor.first == map.end())
                cursor.second = false;
        }
    }

    Map map;                                     // +0x00
    std::wstring name;                           // +0x28 (default-constructed; not read yet)
    T defaultValue;                              // +0x44
};
