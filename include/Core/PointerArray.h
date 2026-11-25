#pragma once

namespace Core {
class PointerArray {
public:
    void* data;
    unsigned int count;

    void Free() throw();
    void DeleteAllRaw();  // 0x007CAD90: deletes every element, then frees the array
    // 0x005C8600: each non-null element destroyed through its virtual deleting destructor (slot 0, with 1), its slot
    // nulled; the array kept (IAreaLayout::Clear 0x005CFA40 on the rooms)
    void DeleteAll();
};
}
