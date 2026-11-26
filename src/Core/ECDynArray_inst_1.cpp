#include "ECBase/ECDynArray.h"
#include "AddInRecord.h"
#include "LockerUploadRequest.h"
#include "Offer.h"
#include <vector>
#include "PrereqItem.h"
#include <string>
#include "AddInItem.h"
#include "ECBase/ECString.h"
#include "PRCDownloadingContent.h"
#include "Math/VectorUA4f.h" // verified class header (tools/adopt.py)
#include "Math/VectorUA4f.h"

// From src/Conversation/0x007D38B0_EC_Cutscene_VectorBackOrDefault.cpp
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

// FUNCTION: 0x007D38B0 ECBase::ECDynArray<Multithreading::Thread*>::Back
template Multithreading::Thread*& ECBase::ECDynArray<Multithreading::Thread*>::Back();

// From src/Conversation/0x007EEF00_Conversation_VectorAtOrEmpty.cpp
extern char DAT_00c11c34;
extern "C" void __cdecl _invalid_parameter_noinfo(void);

class Conversation
{
public:
    struct Participant {
        int pad[5];
    };
    int unk0;
    Participant* first;
    Participant* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline Participant& ElementAt(unsigned int n)
    {
        if (!(n < size()))
            _invalid_parameter_noinfo();
        return *(first + n);
    }
    void* VectorAtOrEmpty(unsigned int index);
};

// FUNCTION: 0x007EEF00
void* Conversation::VectorAtOrEmpty(unsigned int index)
{
    if (first != 0) {
        if (index < size()) {
            return &ElementAt(index);
        }
    }
    return &DAT_00c11c34;
}

// From src/Core/0x00474F20_ECBase_ECDynArray_GetCount.cpp
// ECDynArray<unsigned char>::GetCount: VC8's size() out of line, one COMDAT per element type (as <AddInItem>
// 0x00479930).
template <class T> unsigned int ECBase::ECDynArray<T>::GetCount()
{
    return this->size();
}

// FUNCTION: 0x00474F20 ECBase::ECDynArray<unsigned char>::GetCount
template unsigned int ECBase::ECDynArray<unsigned char>::GetCount();

// From src/Core/0x004780F0_ECBase_ECDynArray_At.cpp
struct OnlineRec24 {
    int pad[9];
};
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase
{
template <class T> T ECDynArray<T>::s_default;
}
// FUNCTION: 0x004780F0
void* ECBase::ECDynArray<OnlineRec24>::At(unsigned int index)
{
    if (index < size())
        return &(*this)[index];
    return &s_default;
}

// From src/Core/0x00478140_ECBase_ECDynArray_At.cpp
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase
{
struct AddInItem {
    int pad[0x74];
};

}

// FUNCTION: 0x00478140 ECBase::ECDynArray<ECBase::AddInItem>::At
template void* ECBase::ECDynArray<ECBase::AddInItem>::At(unsigned int n);

// From src/Core/0x00478240_ECBase_ECDynArray_At.cpp
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase
{
struct Achievement {
    int pad[73];
};

}

// FUNCTION: 0x00478240 ECBase::ECDynArray<ECBase::Achievement>::At
template void* ECBase::ECDynArray<ECBase::Achievement>::At(unsigned int n);

// From src/Core/0x004782A0_ECBase_ECDynArray_At.cpp
// ECDynArray<AddInRecord>::At, the header's template body instantiated here.

// FUNCTION: 0x004782A0 ECBase::ECDynArray<AddInRecord>::At
template void* ECBase::ECDynArray<AddInRecord>::At(unsigned int);

// From src/Core/0x00491DA0_ECBase_ECDynArray_At.cpp
// ECDynArray<LockerUploadRequest>::At: the header's At body; the out-of-range element is the array's s_default, which
// the address library names g_defaultLockerUploadRequest (0x00C2AFC8; its sibling 0x00C2B030 is
// ECDynArray<LockerDownloadRequest>::s_default). Spelled out under the library's name until it is renamed.

extern LockerUploadRequest g_defaultLockerUploadRequest;

// FUNCTION: 0x00491DA0
template <> void* ECBase::ECDynArray<LockerUploadRequest>::At(unsigned int n)
{
    if (n < this->size())
        return &std::vector<LockerUploadRequest>::operator[](n);
    return &g_defaultLockerUploadRequest;
}

// From src/Core/0x00491DE0_ECBase_ECDynArray_At.cpp
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase
{
struct LockerDownloadRequest {
    int pad[18];
};

}

// FUNCTION: 0x00491DE0 ECBase::ECDynArray<ECBase::LockerDownloadRequest>::At
template void* ECBase::ECDynArray<ECBase::LockerDownloadRequest>::At(unsigned int n);

// From src/Core/0x00492AC0_ECBase_ECDynArray_RemoveAt.cpp
// ECDynArray<LockerUploadRequest>::RemoveAt (the library's OnlineRec68: the 0x68-byte upload request, LockerManager
// +0x2904): erases the element at index when the index is in range (the start tested first).

template <class T> void ECBase::ECDynArray<T>::RemoveAt(unsigned int index)
{
    if (this->_Myfirst != 0 && index < this->size()) {
        this->erase(this->begin() + index, this->begin() + index + 1);
    }
}

// FUNCTION: 0x00492AC0 ECBase::ECDynArray<LockerUploadRequest>::RemoveAt
template void ECBase::ECDynArray<LockerUploadRequest>::RemoveAt(unsigned int);

// From src/Core/0x00498440_ECBase_ECDynArray_At.cpp
// ECDynArray<Offer>::At, the header's template body instantiated here.

// FUNCTION: 0x00498440 ECBase::ECDynArray<Offer>::At
template void* ECBase::ECDynArray<Offer>::At(unsigned int);

// From src/Core/0x0049BC70_ECBase_ECDynArray_RemoveAt.cpp
struct OfferTag {
    int unk[9];
};

// FUNCTION: 0x0049BC70
void ECBase::ECDynArray<OfferTag>::RemoveAt(unsigned int index)
{
    if (index < size()) {
        erase(begin() + index, begin() + index + 1);
    }
}

// From src/Core/0x0049C7E0_ECBase_ECDynArray_operator.cpp
// ECDynArray<PrereqItem>::operator=, the header's template body instantiated here.

// FUNCTION: 0x0049C7E0 ECBase::ECDynArray<PrereqItem>::operator=
template ECBase::ECDynArray<PrereqItem>& ECBase::ECDynArray<PrereqItem>::operator=(
    const ECBase::ECDynArray<PrereqItem>&);

// From src/Core/0x0049C800_ECBase_ECDynArray_operator.cpp
// ECDynArray<PRCItem>::operator=, the header's template body instantiated here.

// FUNCTION: 0x0049C800 ECBase::ECDynArray<PRCItem>::operator=
template ECBase::ECDynArray<PRCItem>& ECBase::ECDynArray<PRCItem>::operator=(const ECBase::ECDynArray<PRCItem>&);

// From src/Core/0x0049DA50_ECBase_ECDynArray_Clear.cpp
// FUNCTION: 0x0049DA50
void ECBase::ECDynArray<Offer>::Clear(bool release)
{
    std::vector<Offer>& v = *(std::vector<Offer>*)this;
    if (release) {
        v.erase(v.begin(), v.end());
        std::vector<Offer> tmp;
        tmp.swap(v);
    } else {
        if (!v.empty()) {
            v.resize(0);
        }
    }
}

// From src/Core/0x004A29E0_ECBase_ECDynArray_Clear.cpp
// ECDynArray<AddInItem>::Clear(bool), the header's template body instantiated here.

// FUNCTION: 0x004A29E0 ECBase::ECDynArray<AddInItem>::Clear
template void ECBase::ECDynArray<AddInItem>::Clear(bool);

// From src/Core/0x004A56F0_ECBase_ECDynArray_At.cpp
namespace DADM
{
struct ContentEntry;
}

extern "C" void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x004A56F0 ECBase::ECDynArray<DADM::ContentEntry*>::At
template void* ECBase::ECDynArray<DADM::ContentEntry*>::At(unsigned int n);

// From src/Core/0x004A5720_ECBase_ECDynArray_At.cpp
namespace DADM
{
class MessageEntry;
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase
{

template <> class ECDynArray<DADM::MessageEntry*>
{
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    DADM::MessageEntry*& operator[](unsigned int n)
    {
        if (!(n < size()))
            _invalid_parameter_noinfo();
        return *(first + n);
    }
    void* At(unsigned int index);
    DADM::MessageEntry** first;
    DADM::MessageEntry** last;
    static void* s_default;
};
}

// FUNCTION: 0x004A5720
void* ECBase::ECDynArray<DADM::MessageEntry*>::At(unsigned int index)
{
    if (index < size()) {
        return &(*this)[index];
    }
    return &s_default;
}

// From src/Core/0x004A62E0_ECBase_ECDynArray_RemoveAt.cpp
// ECDynArray<unsigned int>::RemoveAt: erases the element at index when the index is below the size (no separate test
// of the start, unlike the <AddInItem> copy 0x004A25B0).

// FUNCTION: 0x004A62E0 ECBase::ECDynArray<unsigned int>::RemoveAt
template <> void ECBase::ECDynArray<unsigned int>::RemoveAt(unsigned int index)
{
    if (index < this->size()) {
        this->erase(this->begin() + index, this->begin() + index + 1);
    }
}

// From src/Core/0x004A68B0_ECBase_ECDynArray_Clear.cpp
// ECDynArray<ECBase::ECString>::Clear(bool) (the library's ECDynArray<std::wstring>), the header's template body
// instantiated here. The emptied vector's destructor is a call in the exe (std::vector<std::wstring>::~vector
// 0x00406A60).

template <> std::vector<ECBase::ECString>::~vector();

// FUNCTION: 0x004A68B0 ECBase::ECDynArray<ECBase::ECString>::Clear
template void ECBase::ECDynArray<ECBase::ECString>::Clear(bool);

// From src/Core/0x004A9810_ECBase_ECDynArray_At.cpp
struct PRCDownloadingContent;

extern "C" void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x004A9810 ECBase::ECDynArray<PRCDownloadingContent*>::At
template void* ECBase::ECDynArray<PRCDownloadingContent*>::At(unsigned int n);

// From src/Core/0x004ABFB0_ECBase_ECDynArray_operator.cpp
// ECDynArray<ECBase::ECString>::operator==: the vectors' comparison (std::operator== 0x004ABEF0, out of line); the
// template is in ECBase/ECDynArray.h.

// FUNCTION: 0x004ABFB0 ECBase::ECDynArray<ECBase::ECString>::operator==
template bool ECBase::ECDynArray<ECBase::ECString>::operator==(const ECBase::ECDynArray<ECBase::ECString>&);

// From src/Core/0x004ABFD0_ECBase_ECDynArray_operator.cpp
// ECDynArray<ECBase::ECString>::operator!=: not operator== (0x004ABFB0, out of line); the template is in
// ECBase/ECDynArray.h.

// FUNCTION: 0x004ABFD0 ECBase::ECDynArray<ECBase::ECString>::operator!=
template bool ECBase::ECDynArray<ECBase::ECString>::operator!=(const ECBase::ECDynArray<ECBase::ECString>&);

// From src/Core/0x004AC430_ECBase_ECDynArray_ECDynArray_constECBase_ECDynArray.cpp
// ECDynArray<ECBase::ECString>'s copy constructor, the header's template body instantiated here.

// FUNCTION: 0x004AC430 ECBase::ECDynArray<ECBase::ECString>::ECDynArray
template ECBase::ECDynArray<ECBase::ECString>::ECDynArray(const ECBase::ECDynArray<ECBase::ECString>&);

// From src/Core/0x004AC490_ECBase_ECDynArray_operator.cpp
namespace std
{
template <> vector<ECBase::ECString>& vector<ECBase::ECString>::operator=(const vector<ECBase::ECString>&);
}

// FUNCTION: 0x004AC490
ECBase::ECDynArray<ECBase::ECString>& ECBase::ECDynArray<ECBase::ECString>::operator=(const ECDynArray& other)
{
    std::vector<ECString>::operator=(other);
    return *this;
}

// From src/Core/0x004AC7F0_ECBase_ECDynArray_DeleteAll.cpp
// ECDynArray<PRCDownloadingContent*>::DeleteAll (one folded body for pointer elements with a virtual destructor in slot
// 4; ContentManager's destructor 0x004AF900 calls it on its offer, downloading and installed lists): deletes every
// element, then frees the storage or empties it.

// FUNCTION: 0x004AC7F0 ECBase::ECDynArray<PRCDownloadingContent*>::DeleteAll
template <> void ECBase::ECDynArray<PRCDownloadingContent*>::DeleteAll(bool freeStorage)
{
    unsigned int count = this->size();
    for (unsigned int i = 0; i < count; ++i) {
        delete ElementAt(i);
    }
    if (freeStorage) {
        this->clear();
        std::vector<PRCDownloadingContent*>().swap(*this);
    } else {
        this->resize(0, 0);
    }
}

// From src/Core/0x004ACAC0_ECBase_ECDynArray_Reset.cpp
// FUNCTION: 0x004ACAC0
void __cdecl ECBase::ECDynArray<ECBase::ECString>::Reset(int first, void* vec)
{
    *(ECBase::ECDynArray<ECBase::ECString>*)vec = ECBase::ECDynArray<ECBase::ECString>(0);
}

// From src/Core/0x004ACB30_ECBase_ECDynArray_Reset.cpp
// ECDynArray<unsigned int>::Reset: assigns an empty array (the count constructor 0x0040D610 with 0, then operator=
// 0x00541980) to the array passed second, as the <ECBase::ECString> copy 0x004ACAC0.

// FUNCTION: 0x004ACB30 ECBase::ECDynArray<unsigned int>::Reset
template <> void __cdecl ECBase::ECDynArray<unsigned int>::Reset(int first, void* vec)
{
    *(ECBase::ECDynArray<unsigned int>*)vec = ECBase::ECDynArray<unsigned int>(0);
}

// From src/Core/0x004E9640_Core_VectorRemoveValue.cpp
// FUNCTION: 0x004E9640
template <class T> void ECBase::ECDynArray<T>::RemoveValue(const T& value)
{
    this->erase(std::remove(this->begin(), this->end(), value), this->end());
}

template void ECBase::ECDynArray<void*>::RemoveValue(void* const&);

// From src/Core/0x004F28A0_ECBase_ECDynArray_At.cpp
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Math
{

}

// FUNCTION: 0x004F28A0 ECBase::ECDynArray<Math::VectorUA4f>::At
template void* ECBase::ECDynArray<Math::VectorUA4f>::At(unsigned int n);

// From src/Core/0x004F2EC0_ECBase_ECDynArray_DataOrNull.cpp
// ECDynArray<Math::VectorUA4f>::DataOrNull, the header's template body instantiated here.

// FUNCTION: 0x004F2EC0 ECBase::ECDynArray<Math::VectorUA4f>::DataOrNull
template Math::VectorUA4f* ECBase::ECDynArray<Math::VectorUA4f>::DataOrNull();
