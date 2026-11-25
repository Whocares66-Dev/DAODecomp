#pragma once
// CreaturePoolRef: promoted from the generated draft; offsets and size asserted below.
// sizeof 0x4 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <string>
#include <stddef.h>

class CreaturePoolRef {
public:
    void Ensure(const std::wstring& name);  // 0x0069FCC0
    unsigned char GetAvailable();  // 0x0069E310
    std::wstring GetName();  // 0x0069E280
    void SetAvailable(unsigned char available);  // 0x0069E300

    int ptr;  // +0x0
};
typedef char CreaturePoolRef_off_ptr[offsetof(CreaturePoolRef, ptr) == 0x0 ? 1 : -1];
typedef char CreaturePoolRef_size[sizeof(CreaturePoolRef) == 0x4 ? 1 : -1];
