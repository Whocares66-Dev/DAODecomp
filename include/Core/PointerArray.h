#pragma once

namespace Core {
class PointerArray {
public:
    void* data;
    unsigned int count;

    void Free() throw();
};
}
