#pragma once
// sizeof 0x28 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "ECBase/ECString.h"
#include <stddef.h>
class List;

class SavedBark
{
  public:
    List *owner;           // +0x0
    int otherId;           // +0x4
    ECBase::ECString text; // +0x8
    int startStrref;       // +0x24
};
typedef char SavedBark_off_owner[offsetof(SavedBark, owner) == 0x0 ? 1 : -1];
typedef char SavedBark_off_otherId[offsetof(SavedBark, otherId) == 0x4 ? 1 : -1];
typedef char SavedBark_off_text[offsetof(SavedBark, text) == 0x8 ? 1 : -1];
typedef char SavedBark_off_startStrref[offsetof(SavedBark, startStrref) == 0x24 ? 1 : -1];
typedef char SavedBark_size[sizeof(SavedBark) == 0x28 ? 1 : -1];
