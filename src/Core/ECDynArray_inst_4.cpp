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

// FUNCTION: 0x0063C230 ECBase::ECDynArray<PRCDownloadingContent*>::At
template void* ECBase::ECDynArray<PRCDownloadingContent*>::At(unsigned int n);

// From src/Core/0x0063C4B0_Core_VectorIndexOf.cpp
class Core
{
public:
    std::vector<unsigned int> values;
    template <class T> int VectorIndexOf(T* value);
};
// FUNCTION: 0x0063C4B0
template <class T> int Core::VectorIndexOf(T* value)
{
    std::vector<unsigned int>::iterator it = std::find(values.begin(), values.end(), *value);
    if (it == values.end())
        return -1;
    return it - values.begin();
}
template int Core::VectorIndexOf<unsigned int>(unsigned int*);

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

// FUNCTION: 0x006A4830
void* ECBase::ECDynArray<CGameEffect*>::At(unsigned int index)
{
    if (index < size())
        return &(*this)[index];
    return &s_default;
}

// From src/Core/0x006CE860_ECBase_ECDynArray_InsertAt.cpp
// FUNCTION: 0x006CE860
template <> void ECBase::ECDynArray<void*>::InsertAt(void* const& value, unsigned int index)
{
    if (this->_Myfirst != 0 && index < this->size())
        this->insert(this->begin() + index, value);
    else
        this->push_back(value);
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

// FUNCTION: 0x006EF030 ECBase::ECDynArray<Multithreading::Thread*>::Back
template Multithreading::Thread*& ECBase::ECDynArray<Multithreading::Thread*>::Back();

// From src/Core/0x0076B450_ECBase_ECDynArray_Clear.cpp
namespace GameModePartyPicker
{
struct StageEntry {
    int d[13];
    StageEntry();
    ~StageEntry();
};
}

// FUNCTION: 0x0076B450 ECBase::ECDynArray<GameModePartyPicker::StageEntry>::Clear
template void ECBase::ECDynArray<GameModePartyPicker::StageEntry>::Clear(bool release);

// From src/Core/0x0076B540_ECBase_ECDynArray_FindOrAppend.cpp
namespace std
{
template <> void vector<unsigned int>::push_back(const unsigned int& value);
}

// FUNCTION: 0x0076B540
template <> int ECBase::ECDynArray<unsigned int>::FindOrAppend(const unsigned int& value)
{
    int index = IndexOf(value);
    if (index != -1) {
        return index;
    }
    int result = this->RawFirst() == 0 ? 0 : (int)(this->RawLast() - this->RawFirst());
    this->push_back(value);
    return result;
}

// From src/Core/0x00796940_ECBase_ECDynArray_DeleteAllVirtual.cpp
// best attempt, score 0 (0 = match), terra, from a run that did not finish (no-result: rate limited: codex usage limit:
// The candidate now matches through the deletion loop and most of the storage cleanup. Th)

// FUNCTION: 0x00796940
void ECBase::ECDynArray<CreatureProperty*>::DeleteAllVirtual(unsigned char freeStorage)
{
    unsigned int count = this->size();
    for (unsigned int i = 0; i < count; ++i)
        delete this->ElementAt(i);
    if (freeStorage) {
        this->clear();
        std::vector<CreatureProperty*>().swap(*this);
    } else
        this->resize(0, 0);
}

// From src/Core/0x0079D530_ECBase_ECDynArray_At.cpp
class CCVisualEffect;

extern "C" void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x0079D530 ECBase::ECDynArray<std::pair<unsigned int, CCVisualEffect*> >::At
template void* ECBase::ECDynArray<std::pair<unsigned int, CCVisualEffect*> >::At(unsigned int n);

// From src/Core/0x007AF0A0_ECBase_ECDynArray_Resize.cpp
// FUNCTION: 0x007AF0A0
void ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification> >::Resize(unsigned int count)
{
    this->std::vector<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
        SmartData::ObserverNotification> >::resize(count,
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
            SmartData::ObserverNotification>(0));
}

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

// FUNCTION: 0x007B2780 ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::At
template void* ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::At(unsigned int n);

// From src/Core/0x00822800_ECBase_ECDynArray_At.cpp
extern "C" void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x00822800 ECBase::ECDynArray<void*>::At
template void* ECBase::ECDynArray<void*>::At(unsigned int n);

// From src/Core/0x008663A0_Core_VectorContains.cpp
// FUNCTION: 0x008663A0
template <> bool ECBase::ECDynArray<unsigned int>::Contains(const unsigned int& value)
{
    return std::find(this->begin(), this->end(), value) != this->end();
}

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

// FUNCTION: 0x00A2DA80 ECBase::ECDynArray<char>::At
template void* ECBase::ECDynArray<char>::At(unsigned int n);
