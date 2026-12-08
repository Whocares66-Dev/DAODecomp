#pragma once
#include "ECBase/ECString.h"
#include <map>
#include <stddef.h>

namespace Online
{
// 0x2C bytes: proven by ctors 0x00488930 / 0x0048E7D0 and dtor 0x00843F00.
class TextTable
{
  public:
    // Inline: InputNames::NameByWord's constructor 0x00882160 zeroes +0xC and default-constructs the text.
    __forceinline TextTable() : reserved0C(0)
    {
    }
    TextTable(ECBase::ECString s);     // ctor (named TextTable_name in address library)
    TextTable(const TextTable &other); // 0x0048E7D0
    ~TextTable();                      // out-of-line dtor (named std::_Tree<Elem>::~_Tree in address
                                       // library)

    std::map<int, ECBase::ECString> entries; // +0x00
    unsigned int reserved0C;                 // +0x0C
    ECBase::ECString text;                   // +0x10
};
} // namespace Online
