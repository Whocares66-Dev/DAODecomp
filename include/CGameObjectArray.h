#pragma once
// Drafted by tools/gen_headers.py for CGameObjectArray: verify and fix; every line is from what matched files prove.
// sizeof 0x1 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
class GameObject;

class CGameObjectArray {
public:
    static unsigned int __stdcall AddObject(unsigned int id, GameObject* obj);  // 0x00A580E0
    bool GetGameObject(unsigned int id, int* out);  // 0x00A58190
    bool RemoveObject(unsigned int id, unsigned int *out);  // 0x00A58120
    bool RemoveObject(unsigned int id);  // 0x00A58210

    char pad_0000[0x1];  // +0x0 to the end, nothing proves a field
};
typedef char CGameObjectArray_size[sizeof(CGameObjectArray) == 0x1 ? 1 : -1];
