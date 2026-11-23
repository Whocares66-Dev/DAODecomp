#pragma once

namespace std {
template<class T> class vector;
}

class ScriptArrayRef {
public:
    ScriptArrayRef(std::vector<unsigned int>* vector);
    ScriptArrayRef(void* vector);
    __forceinline ScriptArrayRef(const ScriptArrayRef& other) : elements(other.elements), refCount(other.refCount) { ++*refCount; }
    ~ScriptArrayRef() { if (--*refCount == 0) { operator delete(elements); delete refCount; } }
    void* elements;  // +0x0 own, 4 files [type?]; also: void* elements (used, 10 files)
    int* refCount;  // +0x4 own, 3 files; also: int unk4 (used, 3 files)
};
