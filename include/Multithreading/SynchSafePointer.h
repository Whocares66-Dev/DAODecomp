#pragma once

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    T* target;
    bool weak;
    void CopyFrom(const SynchSafePointer& other);
    void Release();
    SynchSafePointer(const SynchSafePointer& other) { CopyFrom(other); }
    ~SynchSafePointer() { Release(); }
};
}
