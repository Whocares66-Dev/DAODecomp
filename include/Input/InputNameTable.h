#pragma once
#include "NamedWStringMap.h"
namespace std {
template<class K, class V> struct map {
    void* find(void* out, void* key);
    void* operator[](void* key);
    int unk0;
};
}
namespace Online {
class TextTable {
public:
    int pad0[11];
    TextTable(std::wstring s);
    ~TextTable();
};
}
namespace Input {
class InputNameTable : public Online::TextTable {
public:
    InputNameTable();
    ~InputNameTable();
    NamedWStringMap map;
    static void* Get();
    int GetId(void* name);
};
}
