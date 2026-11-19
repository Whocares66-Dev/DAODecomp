#include <windows.h>

namespace std {
struct wstring {
    int unk0[5];
    wstring();
    ~wstring();
};
}

struct ListDefault {
    int unk0[17];
    ListDefault();
    ListDefault(const ListDefault& other);
};

class ListWithDefault {
public:
    ListWithDefault(ListDefault d);
    ~ListWithDefault();
};

class IniFile {
public:
    IniFile();
    void Clear();
    ~IniFile();
    std::wstring unk0;
    int unk14[2];
    ListWithDefault unk1C;
};

// FUNCTION: 0x0048A970
IniFile::IniFile()
    : unk1C(ListDefault())
{
}
