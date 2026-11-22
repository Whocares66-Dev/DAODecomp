#include <new>

namespace OC3Ent { namespace Face {

void* __cdecl FxAlloc(unsigned bytes);

class FxFaceGraphNodeUserProperty {
    char pad0[32];
public:
    FxFaceGraphNodeUserProperty(const FxFaceGraphNodeUserProperty&);
};

template<class T> struct FxArray {
    T* data;
    unsigned capacity;
    unsigned size;

    ~FxArray();
    void append(const T& value);
};

}}

using namespace OC3Ent::Face;
typedef FxFaceGraphNodeUserProperty Property;

void FUN_00A13EB0(Property* destination, const Property& value);
namespace OC3Ent { namespace Face { void __cdecl FxFree(void*, unsigned); } }
void __fastcall FUN_00A140E0(void* data)
{
    unsigned* fields = (unsigned*)data;
    char* end = (char*)fields[0] + fields[2] * 32;
    for (char* p = (char*)fields[0]; p != end; p += 32) {
        if (p) ((void (__thiscall *)(void*, int))(*(void***)p)[2])(p, 0);
    }
    OC3Ent::Face::FxFree((void*)fields[0], fields[1] * 32);
    fields[0] = 0;
    fields[2] = 0;
    fields[1] = 0;
}

namespace OC3Ent { namespace Face {

template<class T> __forceinline FxArray<T>::~FxArray() {
    FUN_00A140E0(this);
}

template<class T> __forceinline void construct(T* destination, const T& value) {
    new (destination) T(value);
}

// Appends a user property and copies the existing properties when the array grows.
// FUNCTION: 0x00A14270
template<> void FxArray<Property>::append(const Property& value) {
    if (size >= capacity) {
        unsigned n;
        if (capacity == 0) n = 1;
        else n = capacity * 2;
        Property* p = n == 0 ? 0 : static_cast<Property*>(FxAlloc(n * sizeof(Property)));
        FxArray<Property> tmp = { p, n, 0 };
        while (tmp.size < size) {
            unsigned i = tmp.size;
            construct(p + i, data[i]);
            tmp.size = i + 1;
        }
        unsigned i = tmp.size;
        FUN_00A13EB0(p + i, value);

        Property* old = data;
        (Property* volatile&)data = p;
        (Property* volatile&)tmp.data = old;
        unsigned oldCapacity = capacity;
        (volatile unsigned&)capacity = n;
        (volatile unsigned&)tmp.capacity = oldCapacity;
        unsigned oldSize = size;
        size = i + 1;
        tmp.size = oldSize;
    } else {
        FUN_00A13EB0(data + size, value);
        ++size;
    }
}

}}
