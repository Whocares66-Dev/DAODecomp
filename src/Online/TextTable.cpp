#include "Online/TextTable.h"
#include "ECBase/ECString.h"
#include <map>
#include <string>

// FUNCTION: 0x00488930
Online::TextTable::TextTable(ECBase::ECString s)
{
    text = s;
}

// FUNCTION: 0x0048E7D0
Online::TextTable::TextTable(const TextTable& other) : entries(other.entries), unk0C(other.unk0C), text(other.text)
{
}
