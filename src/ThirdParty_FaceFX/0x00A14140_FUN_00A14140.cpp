#include <new>

struct FaceFXRefObject;
struct FaceFXRefPtr {
    FaceFXRefObject* ptr;
    FaceFXRefPtr(const FaceFXRefPtr&);
    ~FaceFXRefPtr();
};

namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned);
void __cdecl FxFree(void*, unsigned);
class FxFaceGraphNodeLink;
template<class T> class FxArray;
}}

using namespace OC3Ent::Face;
void FUN_00A13E60(FxFaceGraphNodeLink*, const FxFaceGraphNodeLink&);
void __fastcall FUN_00A14080(FxArray<FxFaceGraphNodeLink>*);

namespace OC3Ent { namespace Face {
template<class T> __forceinline T* AllocateArray(unsigned count) {
    if (!count) return 0;
    return static_cast<T*>(FxAlloc(count * sizeof(T)));
}

template<class T> class FxArray {
public:
    T* data;
    unsigned capacity;
    unsigned size;
    FxArray(const FxArray&);
    FxArray(unsigned count) : data(AllocateArray<T>(count)), capacity(count), size(0) {}
    ~FxArray();
    void FUN_00A14140(const FxFaceGraphNodeLink&);
};

class FxUseAllocator {
public:
    int unk0;
    FxUseAllocator(const FxUseAllocator&);
};
class FxObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual ~FxObject();
    FxObject(const FxObject&);
};
class FxFaceGraphNodeLink : public FxObject, public FxUseAllocator {
public:
    FaceFXRefPtr unk08;
    int unk0C;
    FaceFXRefPtr unk10;
    int unk14;
    FxArray<float> unk18;
    FxFaceGraphNodeLink(const FxFaceGraphNodeLink&);
};

}} // OC3Ent::Face

void __fastcall FUN_00A14080(FxArray<FxFaceGraphNodeLink>* array) {
    FxFaceGraphNodeLink* p = array->data;
    FxFaceGraphNodeLink* end = p + array->size;
    for (; p != end; ++p) {
        if (p) p->~FxFaceGraphNodeLink();
    }
    FxFree(array->data, array->capacity * sizeof(*p));
    array->data = 0;
    array->size = 0;
    array->capacity = 0;
}

namespace OC3Ent { namespace Face {
template<> inline FxArray<FxFaceGraphNodeLink>::~FxArray() {
    FUN_00A14080(this);
}

template<class T> __forceinline void Swap(T& a, T& b) {
    T old = a;
    a = b;
    b = old;
}

// Appends a node link, growing and copying the array when its capacity is exhausted.
// FUNCTION: 0x00A14140
template<> void FxArray<FxFaceGraphNodeLink>::FUN_00A14140(const FxFaceGraphNodeLink& value) {
    if (size >= capacity) {
        unsigned newCapacity = capacity == 0 ? 1 : capacity * 2;
        FxArray temp(newCapacity);
        while (temp.size < size) {
            const FxFaceGraphNodeLink* src = data + temp.size;
            FxFaceGraphNodeLink* dest = temp.data + temp.size;
            new (dest) FxFaceGraphNodeLink(*src);
            ++temp.size;
        }
        FUN_00A13E60(temp.data + temp.size, value);
        ++temp.size;
        Swap(data, temp.data);
        Swap(capacity, temp.capacity);
        Swap(size, temp.size);
    } else {
        FUN_00A13E60(data + size, value);
        ++size;
    }
}
}}
