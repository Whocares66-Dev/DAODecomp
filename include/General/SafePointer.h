#pragma once

namespace General {
template<class T>
class SafePointer {
public:
    T* target;
    unsigned char weak;

    SafePointer& operator=(void* light);
    T* Get();  // 0x004621C0, folded (Stub::GetDword_0x0: mov eax,[ecx]; ret)
};
}
