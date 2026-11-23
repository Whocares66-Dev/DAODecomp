#pragma once

namespace General {
template<class T>
class SafePointer {
public:
    T* target;
    unsigned char weak;

    SafePointer& operator=(void* light);
};
}
