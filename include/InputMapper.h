#pragma once
// sizeof 0x60 (structs.csv). KeyRecordMap is a different (nested/namespaced) class and is not declared here.
#include <stddef.h>
#include <vector>
#include "ECBase/ECString.h"

class InputMapper {
public:
    InputMapper();  // 0x0087D280
    static InputMapper* Get();  // 0x0087D320
    unsigned int AddEntry(unsigned int* word, unsigned int* state, ECBase::ECString* text, bool* flag);  // 0x0087D480
    void CollectMessages(void* entries, std::vector<unsigned>* out);  // 0x0087C950 (entries: ECList<unsigned>*)
    void Dispatch();  // 0x0087D690
    int IsKeyValidForEntry(unsigned index, unsigned* key);  // 0x0087B970
    void SetMappingValue(unsigned int index, const void* key);  // 0x0087D5A0 (key: InputWord)

    void* receiver;  // +0x0
    char texts[0x10];  // +0x4 std::vector<Entry>
    char byKeyWithModifiers[0x24];  // +0x14 Map<KeyWord, ListQueue<Entry*> >
    char byKeyWithoutModifiers[0x24];  // +0x38 Map<KeyWord, ListQueue<Entry*> >
    unsigned char remapping;  // +0x5C
    unsigned char unk5D;  // +0x5D
    char pad5E[2];
};
typedef char InputMapper_size[sizeof(InputMapper) == 0x60 ? 1 : -1];
typedef char InputMapper_remap[offsetof(InputMapper, remapping) == 0x5C ? 1 : -1];
