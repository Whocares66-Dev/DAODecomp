#include <windows.h>
#include "ListWithDefault.h"  // verified class header (tools/adopt.py)

class IniFile {
public:
    void Clear();
    ~IniFile();
    std::wstring unk0;
    ListWithDefault unk1C;
};

// FUNCTION: 0x0048A9D0
IniFile::~IniFile()
{
    Clear();
}
