#include "ECBase/ECString.h"
#include <map>


namespace Online {
class TextTable {
public:
    std::map<unsigned int, ECBase::ECString> entries;
    unsigned int unk0C;
    ECBase::ECString text;
    TextTable(ECBase::ECString s);
};
}

// FUNCTION: 0x00488930
Online::TextTable::TextTable(ECBase::ECString s)
{
    text = s;
}

