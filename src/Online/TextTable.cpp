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
Online::TextTable::TextTable(const TextTable &other)
    : entries(other.entries), reserved0C(other.reserved0C), text(other.text)
{
}

// Destroys text at +0x10, then the entries tree.
// FUNCTION: 0x00843F00
Online::TextTable::~TextTable()
{
}
