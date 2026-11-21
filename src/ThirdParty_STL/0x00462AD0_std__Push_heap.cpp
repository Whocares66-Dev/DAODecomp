#include <algorithm>
#include <vector>

namespace GraphicsStructures {
class ObjectNodeLight {
public:
    int pad0[0x184 / 4];
    float unk184;
    int pad188[3];
    unsigned char unk194;
    unsigned char pad195[2];
    unsigned char unk197;
};
}

namespace General {
template<class T> class SafePointerList {
public:
    virtual ~SafePointerList();
    void AddReference(void* reference, unsigned char weak);
    void RemoveReference(void* reference, unsigned char weak);
private:
    std::vector<void*> references;
    int strongCount;
};
}
template<class T>
void General::SafePointerList<T>::AddReference(void* reference, unsigned char weak) {
    references.push_back(reference);
    if (!weak) ++strongCount;
}

template<class T>
void General::SafePointerList<T>::RemoveReference(void* reference, unsigned char weak) {
    std::vector<void*>::iterator pos = std::find(references.begin(), references.end(), reference);
    if (pos != references.end()) references.erase(pos);
    if (strongCount) {
        if (!weak) --strongCount;
        if (!strongCount) delete this;
    }
}

namespace Renderer {
struct ObjectNodeLightReference : General::SafePointerList<ObjectNodeLightReference> {
    GraphicsStructures::ObjectNodeLight* light;
};

class LightList {
public:
    static bool __cdecl LightBefore(void* a, void* b);
};
}

bool __cdecl Renderer::LightList::LightBefore(void* a, void* b) {
    GraphicsStructures::ObjectNodeLight* pa = (GraphicsStructures::ObjectNodeLight*)a;
    GraphicsStructures::ObjectNodeLight* pb = (GraphicsStructures::ObjectNodeLight*)b;
    if (pa->unk194 == 1 && pb->unk194 == 0) {
        return true;
    }
    if (pa->unk194 != 0 || pb->unk194 != 1) {
        if (pa->unk197 < pb->unk197) {
            return true;
        }
        if (pa->unk197 <= pb->unk197 && pa->unk184 > pb->unk184) {
            return true;
        }
    }
    return false;
}

namespace General {
template<class T> class SafePointer {
public:
    SafePointer(const SafePointer& source);
    SafePointer& operator=(const SafePointer& source);
    __declspec(noinline) T* Get() const throw();
    void Reset();
    ~SafePointer() { Reset(); }

private:
    T* ptr;
    unsigned char weak;
};
}

namespace General {
template<>
__declspec(noinline) Renderer::ObjectNodeLightReference* SafePointer<Renderer::ObjectNodeLightReference>::Get() const throw() {
    return ptr;
}
}

namespace General {
template<class T>
SafePointer<T>& SafePointer<T>::operator=(const SafePointer& source) {
    if (this != &source) {
        if (ptr) ptr->RemoveReference(this, weak);
        weak = source.weak;
        ptr = source.ptr;
        if (ptr) ptr->AddReference(this, weak);
    }
    return *this;
}

template<class T>
SafePointer<T>::SafePointer(const SafePointer& source) {
    if (this != &source) {
        weak = source.weak;
        ptr = source.ptr;
        if (ptr) ptr->AddReference(this, weak);
    }
}

template<class T> void SafePointer<T>::Reset() {
    if (ptr) ptr->RemoveReference(this, weak);
    ptr = 0;
}
}

typedef General::SafePointer<Renderer::ObjectNodeLightReference> LightRef;

template class General::SafePointer<Renderer::ObjectNodeLightReference>;

struct LightRefPred {
    __forceinline bool operator()(const LightRef& parent, const LightRef& value) const {
        return Renderer::LightList::LightBefore(parent.Get()->light, value.Get()->light);
    }
};

// _Adjust_heap passes the predicate after the eight-byte SafePointer at 0x00462EAC.
// FUNCTION: 0x00462AD0 std::_Push_heap
template void std::_Push_heap(LightRef*, int, int, LightRef, LightRefPred);
