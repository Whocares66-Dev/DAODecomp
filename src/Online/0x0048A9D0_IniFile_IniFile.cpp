#include <windows.h>

namespace std {
struct wstring {
    int unk0[5];
    ~wstring();
};
}

class ListWithDefault {
public:
    ~ListWithDefault();
};

class IniFile {
public:
    void Clear();
    ~IniFile();
    std::wstring unk0;
    int unk14[2];
    ListWithDefault unk1C;
};

// FUNCTION: 0x0048A9D0
IniFile::~IniFile()
{
    Clear();
}
