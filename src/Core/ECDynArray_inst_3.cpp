#include "ECBase/ECDynArray.h"
#include <vector>
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include "SmartData/ObserverNotification.h"
#include "GraphicsStructures/Array.h"
#include <utility>

// From src/Core/0x005C1770_Core_VectorAt.cpp
struct PRCDownloadingContent;

extern "C" void __cdecl _invalid_parameter_noinfo();

// From src/Core/0x005C8CB0_ECBase_ECDynArray_At.cpp
namespace EC
{
class ChunkViewer;
}

extern "C" void __cdecl _invalid_parameter_noinfo();

// From src/Core/0x005D2480_Core_GetVectorRange.cpp
class Core
{
public:
    std::vector<int> values;
    template <class T> void GetVectorRange(T** a, T** b);
};
// From src/Core/0x005DD870_ECBase_ECDynArray_GetAt.cpp
namespace ECBase
{
class ECString;
}

extern "C" void __cdecl _invalid_parameter_noinfo();

// From src/Core/0x005E01B0_ECBase_ECDynArray_operator.cpp
// the vectors' comparison is out of line (0x005E0100)
namespace std
{
template <>
bool operator==(const vector<SmartData::Attribute<ECBase::ECString> >& left,
    const vector<SmartData::Attribute<ECBase::ECString> >& right);
}

// From src/Core/0x005E0230_ECBase_ECDynArray_operator.cpp
// the vectors' comparison is out of line (0x005E0100)
namespace std
{
template <>
bool operator==(const vector<SmartData::Attribute<ECBase::ECString> >& left,
    const vector<SmartData::Attribute<ECBase::ECString> >& right);
}

// From src/Core/0x005E0890_ECBase_ECDynArray_operator.cpp
// the vectors' comparison is out of line (0x005E0800)
namespace std
{
template <>
bool operator==(const vector<SmartData::Attribute<int> >& left, const vector<SmartData::Attribute<int> >& right);
}

// From src/Core/0x005E1070_ECBase_ECDynArray_resize.cpp
// The array's resize(count) out of line: the pad value is an attribute built on an empty string (0x004C0D90), handed to
// the vector's resize(count, value) 0x005E0920. The address library calls it ECDynArray<...>::resize; a resize of
// ECDynArray's own would hide the vector's two-argument one, so it is the vector's.
// From src/Core/0x005E1310_ECBase_ECDynArray_ECDynArray_constECBase_ECDynArray.cpp
namespace ECBase
{
class ECString;
}

// From src/Core/0x005E36C0_ECBase_ECDynArray_ECDynArray.cpp
struct Elem8 {
    int a, b;
    Elem8()
        : a(0)
        , b(0)
    {
    }
};

// FUNCTION: 0x005E36C0
template <> ECBase::ECDynArray<Elem8>::ECDynArray(unsigned int count)
{
    if (count > 0)
        resize(count, Elem8());
}

// From src/Core/0x005FE590_ECBase_ECDynArray_At.cpp
namespace CSAreaList
{
struct Entry {
    int pad[0x12];
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();

// From src/Core/0x005FE5E0_ECBase_ECDynArray_At.cpp
namespace CCModule
{
struct TagIndexEntry {
    int pad[0x22];
};
}
extern "C" void __cdecl _invalid_parameter_noinfo();

// From src/Core/0x0060F0D0_ECBase_ECDynArray_Back.cpp
void __cdecl _invalid_parameter_noinfo();

namespace ECBase
{

// checked iterator in the shape of the VC8 _Vector_const_iterator (_SECURE_SCL), as in 0x008143F0
template <class T> struct DynArrayIterator {
    const ECDynArray<T>* _Mycont;
    T* _Myptr;

    __forceinline DynArrayIterator(T* p, const ECDynArray<T>* c)
    {
        if (!(c != 0 && (T*)c->first <= p && p <= (T*)c->last)) {
            _invalid_parameter_noinfo();
        }
        _Mycont = c;
        _Myptr = p;
    }

    __forceinline DynArrayIterator operator-(int off) const
    {
        DynArrayIterator tmp = *this;
        if (!(tmp._Mycont != 0)) {
            _invalid_parameter_noinfo();
        }
        if (!(tmp._Myptr - off <= (T*)tmp._Mycont->last && tmp._Myptr - off >= (T*)tmp._Mycont->first)) {
            _invalid_parameter_noinfo();
        }
        tmp._Myptr -= off;
        return tmp;
    }

    T& operator*() const
    {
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

// From src/Core/0x00616D90_ECBase_ECDynArray_RemoveAt.cpp
// GameModeMovie::Update 0x006DC200 (movieQueue), AnimBase::SetBlendTreePriority 0x00A60810 (treeNames)
// From src/Core/0x00618800_ECBase_ECDynArray_Clear.cpp
// the pad element's constructor is out of line (0x00616F90, folded with other id/float resets)
template <> std::pair<unsigned int, float>::pair();

// LodManager::RebuildBands 0x00618DC0
// From src/Core/0x006285F0_ECBase_ECDynArray_Back.cpp
void __cdecl _invalid_parameter_noinfo();

namespace Multithreading
{
class Thread;
}

namespace ECBase
{
template <class T> class ECDynArray;

// Checked iterator in the shape of the sibling 0x00814460 / 0x008143F0 (_SECURE_SCL style)
template <class T> struct CheckedDynIter {
    const ECDynArray<T>* _Mycont;
    T* _Myptr;

    __forceinline CheckedDynIter(T* p, const ECDynArray<T>* c)
    {
        if (!(c != 0 && (T*)c->first <= p && p <= (T*)c->last)) {
            _invalid_parameter_noinfo();
        }
        _Mycont = c;
        _Myptr = p;
    }

    __forceinline CheckedDynIter operator-(int off) const
    {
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

    T& operator*() const
    {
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

// From src/Core/0x0062D160_ECBase_ECDynArray_Resize.cpp
struct AbilityInstance;

// From src/Core/0x00634F20_ECBase_ECDynArray_Clear.cpp
// FUNCTION: 0x00634F20
void ECBase::ECDynArray<unsigned int>::Clear(bool freeMemory)
{
    if (freeMemory) {
        clear();
        std::vector<unsigned int>().swap(*this);
    } else if (!empty()) {
        resize(0);
    }
}
