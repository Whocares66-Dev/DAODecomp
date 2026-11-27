#include "Achievement.h"
#include "ECBase/ECDynArray.h"
#include "AddInItem.h"
#include <string>
#include "GraphicsStructures/ModelExport.h"
#include <vector>
#include "Multithreading/SynchSafePointer.h"
#include "GraphicsStructures/Array.h"
#include "Math/Point4f.h"
#include "Math/Vector4f.h"
#include "ECBase/ECString.h"
#include <utility>
#include "CSAreaList.h"

// ECDynArray<Achievement>::GetCount: VC8's size() out of line, one COMDAT per element type (as <AddInItem> 0x00479930).
template<class T> unsigned int ECBase::ECDynArray<T>::GetCount()
{
    return this->size();
}

// ECDynArray<AddInItem>::RemoveAt: erases the element at index when the index is in range (the start tested first).

template<class T> void ECBase::ECDynArray<T>::RemoveAt(unsigned int index)
{
    if (this->_Myfirst != 0 && index < this->size()) {
        this->erase(this->begin() + index, this->begin() + index + 1);
    }
}

namespace GraphicsStructures { class ObjectBlueprint; }

typedef Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> BlueprintPointer;
// the vector's erase is out of line (0x0057A680)
template<> std::vector<BlueprintPointer>::iterator std::vector<BlueprintPointer>::erase(iterator first, iterator last);

// ECDynArray<SynchSafePointer<?>>::operator= 0x00568430 calls it; ObjectBlueprint::Instantiate 0x00568590 assigns the
// <ObjectBlueprint> array through that operator= (Assign 0x00568570)

namespace GraphicsStructures { class ObjectBlueprint; }

// ObjectBlueprint::Instantiate 0x00568590

namespace Renderer {
struct LightState;
}

extern "C" void __cdecl _invalid_parameter_noinfo();

struct PRCDownloadingContent;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace GraphicsStructures {
class XMLBuilder;
}

namespace SmartData {
struct Attribute {
    int pad[4];
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();

struct Elem8 { unsigned lo, hi; };

void __cdecl _invalid_parameter_noinfo();

struct ScriptVariable {
    int pad[5];
};

namespace ECBase {

// Checked iterator in the shape of the sibling 0x00401740 (_SECURE_SCL style)
template<class T> class ECDynArray;

template<class T> struct CheckedDynIter {
    const ECDynArray<T>* _Mycont;
    T* _Myptr;

    __forceinline CheckedDynIter(T* p, const ECDynArray<T>* c) {
        if (!(c != 0 && (T*)c->first <= p && p <= (T*)c->last)) {
            _invalid_parameter_noinfo();
        }
        _Mycont = c;
        _Myptr = p;
    }

    __forceinline CheckedDynIter operator-(int off) const {
        CheckedDynIter tmp = *this;
        if (!(tmp._Mycont != 0)) {
            _invalid_parameter_noinfo();
        }
        if (!(tmp._Myptr - off <= (T*)tmp._Mycont->last && tmp._Myptr - off >= (T*)tmp._Mycont->first)) {
            _invalid_parameter_noinfo();
        }
        tmp._Myptr -= off;
        return tmp;
    }

    T& operator*() const {
        if (!(_Mycont != 0)) {
            _invalid_parameter_noinfo();
        }
        if (!(_Myptr < (T*)_Mycont->last)) {
            _invalid_parameter_noinfo();
        }
        return *_Myptr;
    }
};

}

class CGameEffect;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {

template<> class ECDynArray<CGameEffect*> {
public:
    void* At(unsigned int index);
    unsigned int size() const { return unk4 == 0 ? 0 : (unsigned int)(unk8 - unk4); }
    CGameEffect*& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(unk4 + n);
    }
    static ECDynArray s_default;
    int pad0;
    CGameEffect** unk4;
    CGameEffect** unk8;
};
}

// From src/Core/0x00573200_ECBase_ECDynArray_ECDynArray_constECBase_ECDynArray.cpp
// FUNCTION: 0x00573200
template<> GraphicsStructures::Array<Math::Point4f>::Array(const Array& other)
    : data(0)
{
    operator=(other);
}

// From src/Core/0x00573250_ECBase_ECDynArray_ECDynArray.cpp
// FUNCTION: 0x00573250
template<> GraphicsStructures::Array<GraphicsStructures::Array<Math::Vector4f> >::~Array()
{
    if (data) {
        delete[] data;
    }
}

// From src/Core/0x005E06A0_ECBase_ECDynArray_GetAt.cpp
// FUNCTION: 0x005E06A0
void* ECBase::ECDynArray<SmartData::Attribute>::GetAt(unsigned int index)
{
    return index < size() ? &(*this)[index] : &s_default;
}

// From src/Core/0x005FEAD0_ECBase_ECDynArray_GetCount.cpp
// FUNCTION: 0x005FEAD0
unsigned CSAreaList::GetEntryCount()
{
    return entries.InlineSize();
}

// From src/Core/0x0062D2A0_ECBase_ECDynArray_ECDynArray.cpp
// FUNCTION: 0x0062D2A0
ECBase::ECDynArray<Elem8>::ECDynArray(unsigned int count)
{
    if (count > 0) { Elem8 value = { 0, 0xffffffff }; resize(count, value); }
}
