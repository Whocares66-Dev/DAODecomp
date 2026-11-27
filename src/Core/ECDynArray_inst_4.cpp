#include "ECBase/ECDynArray.h"
#include <vector>
#include <algorithm>
#include <string>
#include "CreatureProperty.h"
#include <utility>
#include "SmartData/Attribute.h"

// From src/Core/0x0063C230_ECBase_ECDynArray_operator.cpp
struct PRCDownloadingContent;

extern "C" void __cdecl _invalid_parameter_noinfo();

// From src/Core/0x0063C4B0_Core_VectorIndexOf.cpp
class Core
{
public:
    std::vector<unsigned int> values;
    template <class T> int VectorIndexOf(T* value);
};
// From src/Core/0x0068F840_ECBase_ECDynArray_DestroyAll.cpp
// The element class is unknown (the address library's unk_ptr): one folded body for every array of pointers to a class
// whose deleting destructor is its fifth slot.
class unk_ptr
{
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual ~unk_ptr();
};

// FUNCTION: 0x0068F840
template <> void ECBase::ECDynArray<unk_ptr*>::DestroyAll(char freeStorage)
{
    unsigned int n = this->size();
    for (unsigned int i = 0; i < n; ++i) {
        unk_ptr* p = std::vector<unk_ptr*>::operator[](i);
        if (p != 0) {
            delete p;
        }
    }
    if (freeStorage) {
        erase(begin(), end());
        std::vector<unk_ptr*>().swap(*this);
        return;
    }
    resize(0);
}

// From src/Core/0x006A4830_ECBase_ECDynArray_At.cpp
class CGameEffect;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase
{

template <> class ECDynArray<CGameEffect*>
{
public:
    void* At(unsigned int index);
    unsigned int size() const { return unk4 == 0 ? 0 : (unsigned int)(unk8 - unk4); }
    CGameEffect*& operator[](unsigned int n)
    {
        if (!(n < size()))
            _invalid_parameter_noinfo();
        return *(unk4 + n);
    }
    static ECDynArray s_default;
    int pad0;
    CGameEffect** unk4;
    CGameEffect** unk8;
};
}

// From src/Core/0x006EF030_ECBase_ECDynArray_GetLast.cpp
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

// From src/Core/0x0076B450_ECBase_ECDynArray_Clear.cpp
namespace GameModePartyPicker
{
struct StageEntry {
    int d[13];
    StageEntry();
    ~StageEntry();
};
}

// From src/Core/0x0076B540_ECBase_ECDynArray_FindOrAppend.cpp
namespace std
{
template <> void vector<unsigned int>::push_back(const unsigned int& value);
}

// From src/Core/0x00796940_ECBase_ECDynArray_DeleteAllVirtual.cpp
// best attempt, score 0 (0 = match), terra, from a run that did not finish (no-result: rate limited: codex usage limit:
// The candidate now matches through the deletion loop and most of the storage cleanup. Th)

// From src/Core/0x0079D530_ECBase_ECDynArray_At.cpp
class CCVisualEffect;

extern "C" void __cdecl _invalid_parameter_noinfo();

// From src/Core/0x007B2780_ECBase_ECDynArray_At.cpp
namespace GUI
{
namespace HeadPreset
{
    struct ModelWeight {
        int pad[3];
    };
}
}

extern "C" void __cdecl _invalid_parameter_noinfo();

// From src/Core/0x00822800_ECBase_ECDynArray_At.cpp
extern "C" void __cdecl _invalid_parameter_noinfo();

// From src/Core/0x0086B9A0_Core_VectorClear.cpp
// FUNCTION: 0x0086B9A0
void ECBase::ECDynArray<unsigned int>::Clear(bool freeMemory)
{
    if (freeMemory) {
        clear();
        std::vector<unsigned int>().swap(*this);
    } else if (!empty()) {
        resize(0);
    }
}

// From src/Core/0x00A2DA80_ECBase_ECDynArray_At.cpp
extern "C" void __cdecl _invalid_parameter_noinfo();
