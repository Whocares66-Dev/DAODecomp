#pragma once
namespace std {
struct wstring { int pad[7]; wstring(); wstring(const wstring& other); };
template<class K, class V> struct map {
    void* find(void* out, void* key);
    void* operator[](void* key);
    int unk0;
};
}
class NamedWStringMap {
public:
    NamedWStringMap(int x);
    ~NamedWStringMap();
    std::map<std::wstring, int> nameMap;
    int unk30;
    char pad[0x24];
};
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
