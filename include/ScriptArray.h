#pragma once

// A script array: the script VM's value for its array types (0x40..0x44 and the engine structures 0x50..0x59).
// 8 bytes: the array type and a heap-allocated reference-counted pointer (ScriptArrayRef) to the elements, an
// ECBase::ECDynArray of the element type. Copies share the elements (ScriptArray(const ScriptArray&) 0x00A2D260 builds
// a new ScriptArrayRef from the source's, which counts one more holder); the last holder frees them.
// Element types from the exe: ScriptArray(int) 0x00A2E920 builds an empty array of each type with that type's
// ECDynArray(unsigned int) (ints 0x0040D610, floats <float> 0x00534AA0, objects 0x00519A40, strings, resources and
// structures the pointer-element copy 0x005D27A0); ~ScriptArray 0x00A2E830 deletes the string and resource elements
// (DeleteAll 0x00A2E710 calls the string destructor on each); CVirtualMachineStack::ReadArrayElement 0x00A2F840 reads
// each type's elements (an int, a float, an object id, a string, a resource name, a structure pointer).
// ElementType 0x00A2D010 gives the element's VM type: 3 int, 4 float, 5 string, 6 object, 0x60 resource, 0x10+n
// structure n.

#include <string>
#include "ECMemory/StringAllocator.h"

namespace ECBase {
template<class T> class ECDynArray;
class ECString;
typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> > PoolString;
}

// The shared elements of a script array: {elements, refCount}, one copy per element type, all folded by the linker
// (constructor 0x00A2DFD0, scalar deleting destructor 0x00A2E060). When the count cannot be allocated the
// constructor frees the elements and rethrows.
template<class T> class ScriptArrayRef {
public:
    ScriptArrayRef(T* vector) : elements(vector)
    {
        try {
            refCount = new int(1);
        } catch (...) {
            delete vector;
            throw;
        }
    }
    __forceinline ScriptArrayRef(const ScriptArrayRef& other) : elements(other.elements), refCount(other.refCount)
    {
        ++*refCount;
    }
    ~ScriptArrayRef()
    {
        if (--*refCount == 0) {
            delete elements;
            delete refCount;
        }
    }
    T* elements;    // +0x0
    int* refCount;  // +0x4
};

class ScriptArray {
public:
    enum {
        kInt = 0x40,
        kFloat = 0x41,
        kString = 0x42,
        kObject = 0x43,
        kResource = 0x44,
        kStructure = 0x50  // 0x50..0x59: engine structure n
    };
    typedef ECBase::ECDynArray<int> IntArray;
    typedef ECBase::ECDynArray<float> FloatArray;
    // strings and resource names are two element types: each has its own At (0x00A2DAB0, 0x00A2DAE0), and
    // ReadArrayElement copies a string element with the pool string's copy constructor (0x004C2510) and a resource
    // name with a conversion from ECString (0x0069BBD0)
    typedef ECBase::ECDynArray<ECBase::PoolString*> StringArray;
    typedef ECBase::ECDynArray<ECBase::ECString*> ResourceArray;
    typedef ECBase::ECDynArray<unsigned int> ObjectArray;
    typedef ECBase::ECDynArray<void*> StructureArray;

    static int ElementType(int type);                                      // 0x00A2D010
    ScriptArray(const ScriptArray& other);                                 // 0x00A2D260
    IntArray* GetIntVector();                                              // 0x00A2D330
    FloatArray* GetFloatVector();                                          // 0x00A2D350
    StringArray* GetStringVector();                                        // 0x00A2D370
    ResourceArray* GetResourceVector();                                    // 0x00A2D390
    ObjectArray* GetObjectVector();                                        // 0x00A2D3B0
    StructureArray* GetStructureVector();                                  // 0x00A2D3D0
    int Size();                                                            // 0x00A2DB80
    // copies of the given elements (ret 4 / ret 8); the callers pass the address of their own array
    ScriptArray(const IntArray* ints);                                     // 0x00A2E3E0
    ScriptArray(const ObjectArray* objects);                               // 0x00A2E490
    ScriptArray(const StringArray* strings);                               // 0x00A2E5B0
    ScriptArray(int structureType, const StructureArray* structures);      // 0x00A2E660
    ~ScriptArray();                                                        // 0x00A2E830
    ScriptArray(int type);                                                 // 0x00A2E920: an empty array of the type
    static void __stdcall Delete(ScriptArray* array);                      // 0x00A2F1D0

    int type;  // +0x0
    union {    // +0x4, by type
        ScriptArrayRef<IntArray>* ints;
        ScriptArrayRef<FloatArray>* floats;
        ScriptArrayRef<StringArray>* strings;
        ScriptArrayRef<ResourceArray>* resources;
        ScriptArrayRef<ObjectArray>* objects;
        ScriptArrayRef<StructureArray>* structures;
    };
};
typedef char ScriptArray_size_must_be_8[sizeof(ScriptArray) == 8 ? 1 : -1];
