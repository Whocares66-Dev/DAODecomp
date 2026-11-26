#include "ListWithDefault.h"  // verified class header (tools/adopt.py)

class IniFile {
public:
    void Clear();
    ~IniFile();
    ECBase::ECString unk0;
    ListWithDefault unk1C;
};

// FUNCTION: 0x0048A9D0
IniFile::~IniFile()
{
    Clear();
}
