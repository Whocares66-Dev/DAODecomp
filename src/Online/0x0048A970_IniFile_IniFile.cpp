#include "ListWithDefault.h"

class IniFile {
public:
    IniFile();
    void Clear();
    ~IniFile();
    ECBase::ECString unk0;
    ListWithDefault unk1C;
};

// FUNCTION: 0x0048A970
IniFile::IniFile()
    : unk1C(ListDefault())
{
}
