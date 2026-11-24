#pragma once

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    T* target;
    bool weak;
    SynchSafePointer(void* object);  // 0x00534A70 (registers this holder with the object's list)
    void CopyFrom(const SynchSafePointer& other);
    void Release();
    T* Get();  // 0x004621C0, folded (Stub::GetDword_0x0)
    SynchSafePointer(const SynchSafePointer& other) { CopyFrom(other); }
    ~SynchSafePointer() { Release(); }
};
}
