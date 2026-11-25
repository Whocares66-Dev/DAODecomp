#pragma once
// sizeof 0x10 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class ValueStorage {
public:

    char words[16];  // +0x0
};
typedef char ValueStorage_off_words[offsetof(ValueStorage, words) == 0x0 ? 1 : -1];
typedef char ValueStorage_size[sizeof(ValueStorage) == 0x10 ? 1 : -1];
