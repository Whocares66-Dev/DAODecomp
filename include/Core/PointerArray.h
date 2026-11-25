#pragma once

namespace Core {
class PointerArray {
public:
    void* data;
    unsigned int count;

    void Free() throw();
    void DeleteAllRaw();  // 0x007CAD90: deletes every element, then frees the array
};
}
