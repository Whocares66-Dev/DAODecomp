#pragma once
// sizeof 0xC (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
class TagField;

class CountryList
{
  public:
    TagField *field; // +0x0
    int unk4;        // +0x4
    int number;      // +0x8
};
typedef char CountryList_off_field[offsetof(CountryList, field) == 0x0 ? 1 : -1];
typedef char CountryList_off_unk4[offsetof(CountryList, unk4) == 0x4 ? 1 : -1];
typedef char CountryList_off_number[offsetof(CountryList, number) == 0x8 ? 1 : -1];
typedef char CountryList_size[sizeof(CountryList) == 0xC ? 1 : -1];
