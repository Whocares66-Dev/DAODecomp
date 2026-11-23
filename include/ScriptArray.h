#pragma once
#include "dao_vc8_intrin.h"
void* operator new(unsigned int size);
namespace std {
template<class T> class vector {
public:
    vector(const vector& other);
    vector(const T* first, const T* last);
    vector(void* other);
    vector(unsigned int count);
    int pad[4];
};
}
struct ScriptArrayRef {
    void* elements;
    int* refCount;
    ScriptArrayRef(std::vector<unsigned int>* vec);
    ScriptArrayRef(void* vec);
    __forceinline ScriptArrayRef(const ScriptArrayRef& other) : elements(other.elements), refCount(other.refCount) { ++*refCount; }
    ~ScriptArrayRef() { if (--*refCount == 0) { operator delete(elements); delete refCount; } }
};
class ScriptArray {
public:
    static int ElementType(int type);
    ScriptArray(const ScriptArray& other);
    void* GetIntVector();
    void* GetFloatVector();
    void* GetStringVector();
    void* GetResourceVector();
    void* GetObjectVector();
    void* GetStructureVector();
    int Size();
    ScriptArray(std::vector<unsigned int>* intVector);
    ScriptArray(std::vector<int>* objectVector);
    ScriptArray(std::vector<float>* stringVector);
    ScriptArray(int structureType, void* vector);
    ~ScriptArray();
    ScriptArray(int type);
    static void __stdcall Delete(ScriptArray* array);
    int tag;
    ScriptArrayRef* ref;
};
