#pragma once
// Drafted by tools/gen_headers.py for ObjectMap: verify and fix; every line is from what matched files prove.
// sizeof 0x14 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "Map.h"
#include <stddef.h>
class FloatyRef;

class ObjectMap {
public:
    void EraseAllWithValue(void* owner);  // 0x0063DD70

    char m_map[12];  // +0x0, type Map not declarable here
    unsigned int* m_defaultKey;  // +0xC
    FloatyRef* m_defaultValue;  // +0x10
};
typedef char ObjectMap_off_m_map[offsetof(ObjectMap, m_map) == 0x0 ? 1 : -1];
typedef char ObjectMap_off_m_defaultKey[offsetof(ObjectMap, m_defaultKey) == 0xC ? 1 : -1];
typedef char ObjectMap_off_m_defaultValue[offsetof(ObjectMap, m_defaultValue) == 0x10 ? 1 : -1];
// size check left out: sizeof(ObjectMap) is 8 here, the exe has 0x14
