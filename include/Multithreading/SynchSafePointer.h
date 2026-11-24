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
    SynchSafePointer(const SynchSafePointer& other) { CopyFrom(other); }
    SynchSafePointer& operator=(const SynchSafePointer& other);  // 0x004F4710 (the address library: ResourceHandle::operator=)
    ~SynchSafePointer() { Release(); }
};
}
