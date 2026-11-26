#include "ECBase/ECDynArray.h"
#include "LockerDownloadRequest.h"
#include "Offer.h"
#include "DADM/PacketBuffer.h"
#include "AddInItem.h"
#include "Multithreading/SynchSafePointer.h"
#include "Graphics/MaterialShader.h"
#include "Graphics/MaterialTextureDeclaration.h"
#include <vector>
#include <string>
#include "GraphicsStructures/SpeedTreeForest.h"
#include "Math/Vector4f.h"
#include "Math/Float4.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include <string.h>
#include "ScriptVariableTable.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/Object.h"
#include "Animation/BlendNode.h"
#include "Animation/ClipContribution.h"

extern "C" void __cdecl _invalid_parameter_noinfo();
struct PRCDownloadingContent;

void __cdecl _invalid_parameter_noinfo();

namespace Multithreading { class Thread; }

namespace ECBase {
template<class T> class ECDynArray;

// Checked iterator in the shape of the sibling 0x00814460 / 0x008143F0 (_SECURE_SCL style)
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

// ECDynArray<Elem148>::GetCount: VC8's size() out of line, one COMDAT per element type (as <AddInItem> 0x00479930).

// The address library's Elem148: no header yet; 0x94 bytes, the stride this divides by.
struct Elem148 {
    char pad[0x94];
};
template<class T> unsigned int ECBase::ECDynArray<T>::GetCount()
{
    return this->size();
}

// ECDynArray<LockerDownloadRequest>::RemoveAt (the library's OnlineRec48: the 0x48-byte download request, LockerManager
// +0x2914): erases the element at index when the index is in range (the start tested first).

template<class T> void ECBase::ECDynArray<T>::RemoveAt(unsigned int index)
{
    if (this->_Myfirst != 0 && index < this->size()) {
        this->erase(this->begin() + index, this->begin() + index + 1);
    }
}

struct WStringPair {
    int pad[16];
    WStringPair();
};
namespace Graphics {
struct MaterialTextureRequest : WStringPair {
    MaterialTextureRequest(const MaterialTextureRequest&);
    MaterialTextureRequest() {}
    ~MaterialTextureRequest();
};
}

namespace std { template<> basic_string<wchar_t>::~basic_string(); }
namespace Online {
class WStringPair {
public:
    WStringPair();

    int unk0[2];
    std::wstring unk8;
    std::wstring unk24;
};
}

namespace Graphics {
class MaterialBuilderTemp;
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<> vector<wstring>::iterator vector<wstring>::insert(iterator, const wstring&);
template<> void vector<wstring>::push_back(const wstring&);
}

namespace ECBase {
struct Element80 {
    int pad[20];
};

template<class T> class ECDynArray80 {
public:
    void* At(unsigned int i);
    int unk0;
    int unk4;
};
}

namespace GraphicsStructures {
template<class T> class Array {
public:
    void SetSize(unsigned int n);
    int unk0;
    int unk4;
};
}

struct Elem8 { int a, b; Elem8() : a(0) {} };
struct Guard { Guard() {} ~Guard(); };

namespace ECBase {
struct Hdr {
    Hdr() {}
    ~Hdr();
    int v;
};
}

namespace ECBase {
struct DynArrayHeader {
    DynArrayHeader() {}
    ~DynArrayHeader();
};

template<class T> struct DynArrayPointers {
    int pad0;
    T* first;
    T* last;
    T* end;
    DynArrayPointers() {
        first = 0;
        last = 0;
        end = 0;
    }
};

}

struct Elem12A {
    int a;
    float b;
    unsigned char c;
    unsigned char d;
    Elem12A() : a(0), b(0.0f), c(0), d(0) {}
};

// From src/Core/0x00401740_ECBase_ECDynArray_Back.cpp
// FUNCTION: 0x00401740 ECBase::ECDynArray<Multithreading::Thread*>::Back
template Multithreading::Thread*& ECBase::ECDynArray<Multithreading::Thread*>::Back();

// From src/Core/0x00474F50_ECBase_ECDynArray_GetCount.cpp
// FUNCTION: 0x00474F50 ECBase::ECDynArray<Elem148>::GetCount
template unsigned int ECBase::ECDynArray<Elem148>::GetCount();

// From src/Core/0x00492B80_ECBase_ECDynArray_RemoveAt.cpp
// FUNCTION: 0x00492B80 ECBase::ECDynArray<LockerDownloadRequest>::RemoveAt
template void ECBase::ECDynArray<LockerDownloadRequest>::RemoveAt(unsigned int);

// From src/Core/0x00498490_ECBase_ECDynArray_At.cpp
// FUNCTION: 0x00498490
void* ECBase::ECDynArray<Offer>::At(unsigned int index) {
    if (index < size()) return &(*this)[index];
    return &s_default;
}

// From src/Core/0x004A6790_ECBase_ECDynArray_Clear.cpp
// FUNCTION: 0x004A6790 ECBase::ECDynArray<DADM::MessageEntry*>::Clear
template<> void ECBase::ECDynArray<DADM::MessageEntry*>::Clear(bool release)
{
    unsigned int count = (unsigned int)this->size();
    for (unsigned int i = 0; i < count; ++i) {
        DADM::MessageEntry* p = ElementAt(i);
        if (p != 0) {
            p->~MessageEntry();
            operator delete(p);
        }
    }
    if (release) {
        this->erase(this->begin(), this->end());
        std::vector<DADM::MessageEntry*>().swap(*this);
    } else {
        this->resize(0, 0);
    }
}

// From src/Core/0x004A9840_ECBase_ECDynArray_At.cpp
// FUNCTION: 0x004A9840 ECBase::ECDynArray<PRCDownloadingContent*>::At
template void* ECBase::ECDynArray<PRCDownloadingContent*>::At(unsigned int n);

// From src/Core/0x004AA9A0_ECBase_ECDynArray_At.cpp
// FUNCTION: 0x004AA9A0 ECBase::ECDynArray<AddInItem>::At
template<> void* ECBase::ECDynArray<AddInItem>::At(unsigned int index)
{
    AddInItem* result;
    if (index < InlineSize()) {
        result = &CheckedAt(index);
    } else {
        result = &s_default;
    }
    return result;
}

// From src/Core/0x004FA180_ECBase_ECDynArray_Back.cpp
// FUNCTION: 0x004FA180
template<> Multithreading::SynchSafePointer<void>*& ECBase::ECDynArray<Multithreading::SynchSafePointer<void>*>::Back()
{
    return this->size() ? this->back() : s_default;
}

// From src/Core/0x004FD940_ECBase_ECDynArray_RemoveAt.cpp
// FUNCTION: 0x004FD940 ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialShader> >::RemoveAt
template<> void ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialShader> >::RemoveAt(unsigned int index)
{
    if (index < this->size()) {
        this->erase(this->begin() + index, this->begin() + index + 1);
    }
}

// From src/Core/0x004FDFB0_ECBase_ECDynArray_ECDynArray.cpp
// FUNCTION: 0x004FDFB0 ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialShader> >::ECDynArray
template ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialShader> >::ECDynArray(unsigned int);

// From src/Core/0x00500A30_ECBase_ECDynArray_operator.cpp
// FUNCTION: 0x00500A30 ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::operator=
template ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>& ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::operator=(const ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>&);

// From src/Core/0x00500BB0_ECBase_ECDynArray_ECDynArray.cpp
// FUNCTION: 0x00500BB0
ECBase::ECDynArray<Graphics::MaterialTextureRequest>::ECDynArray(unsigned int count) {
    if (count > 0)
        resize(count, Graphics::MaterialTextureRequest());
}

// From src/Core/0x00500C20_ECBase_ECDynArray_Clear.cpp
// FUNCTION: 0x00500C20
void ECBase::ECDynArray<Online::WStringPair>::Clear(bool release)
{
    if (release) {
        erase(begin(), end());
        std::vector<Online::WStringPair>().swap(*this);
    } else {
        if (!empty()) resize(0);
    }
}

// From src/Core/0x0050AD70_ECBase_ECDynArray_At.cpp
// FUNCTION: 0x0050AD70 ECBase::ECDynArray<Graphics::MaterialBuilderTemp*>::At
template void* ECBase::ECDynArray<Graphics::MaterialBuilderTemp*>::At(unsigned int n);

// From src/Core/0x005150C0_ECBase_ECDynArray_InsertAt.cpp
// FUNCTION: 0x005150C0
void ECBase::ECDynArray<std::wstring>::InsertAt(const std::wstring& value, unsigned int index)
{
    if (index < size()) { iterator it = begin() + index; insert(it, value); }
    else push_back(value);
}

// From src/Core/0x00534B30_ECBase_ECDynArray_DeleteAll.cpp
// FUNCTION: 0x00534B30
template<> void ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup*>::DeleteAll(bool freeStorage)
{
    unsigned count = size();
    for (unsigned i = 0; i < count; ++i)
        delete std::vector<GraphicsStructures::SpeedTreeForest::ModelGroup*>::operator[](i);
    if (freeStorage) {
        clear();
        std::vector<GraphicsStructures::SpeedTreeForest::ModelGroup*> empty;
        empty.swap(*this);
    } else {
        resize(0, 0);
    }
}

// From src/Core/0x00535280_ECBase_ECDynArray_ECDynArray.cpp
// FUNCTION: 0x00535280 ECBase::ECDynArray<Math::Float4>::`default constructor closure'
void InstantiateVector4fArrayConstructor()
{
    ECBase::ECDynArray<Math::Float4> arrays[5];
}

// From src/Core/0x00535290_ECBase_ECDynArray_ECDynArray.cpp
// FUNCTION: 0x00535290 ECBase::ECDynArray<float>::`default constructor closure'
void InstantiateFloatArrayConstructor()
{
    ECBase::ECDynArray<float> arrays[5];
}

// From src/Core/0x005404E0_ECBase_ECDynArray_RemoveAt.cpp
// FUNCTION: 0x005404E0
void GraphicsStructures::ObjectNodeEmitter::RemoveAt(unsigned int index, GraphicsStructures::Array<GraphicsStructures::Splat>* array)
{
    ECBase::ECDynArray80<ECBase::Element80>* a = reinterpret_cast<ECBase::ECDynArray80<ECBase::Element80>*>(array);
    unsigned int n = a->unk4 - 1;
    if (index != n) {
        memmove(a->At(index), a->At(index + 1), (a->unk4 - index) * 0x50 - 0x50);
    }
    reinterpret_cast<GraphicsStructures::Array<int>*>(a)->SetSize(n);
}

// From src/Core/0x00541AA0_ECBase_ECDynArray_ResizeZeroFilled.cpp
// FUNCTION: 0x00541AA0
template<> void ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape>::ResizeZeroFilled(unsigned int count)
{
    this->resize(count, GraphicsStructures::EmitterAttachmentShape());
}

// From src/Core/0x00546870_ECBase_ECDynArray_GetSize.cpp
// FUNCTION: 0x00546870
template<> unsigned int ECBase::ECDynArray<ScriptVariable>::GetSize()
{
    return this->size();
}

// From src/Core/0x005484F0_ECBase_ECDynArray_begin.cpp
// FUNCTION: 0x005484F0 ECBase::ECDynArray<GraphicsStructures::EmitterPhysicsBindRule>::Begin
template GraphicsStructures::EmitterPhysicsBindRule* ECBase::ECDynArray<GraphicsStructures::EmitterPhysicsBindRule>::Begin();

// From src/Core/0x00548540_ECBase_ECDynArray_end.cpp
// FUNCTION: 0x00548540 ECBase::ECDynArray<GraphicsStructures::EmitterPhysicsBindRule>::End
template GraphicsStructures::EmitterPhysicsBindRule* ECBase::ECDynArray<GraphicsStructures::EmitterPhysicsBindRule>::End();

// From src/Core/0x0054C810_ECBase_ECDynArray_ECDynArray.cpp
// FUNCTION: 0x0054C810 ECBase::ECDynArray<Elem8>::ECDynArray
template ECBase::ECDynArray<Elem8>::ECDynArray(unsigned int count);

// From src/Core/0x0054C960_ECBase_ECDynArray_ECDynArray.cpp
// FUNCTION: 0x0054C960 ECBase::ECDynArray<GraphicsStructures::Object::ExportCopy>::ECDynArray
template ECBase::ECDynArray<GraphicsStructures::Object::ExportCopy>::ECDynArray(unsigned int count);

// From src/Core/0x0054C9E0_ECBase_ECDynArray_ECDynArray.cpp
// FUNCTION: 0x0054C9E0 ECBase::ECDynArray<Animation::BlendNode>::ECDynArray
template ECBase::ECDynArray<Animation::BlendNode>::ECDynArray(unsigned int count);

// From src/Core/0x0054CAB0_ECBase_ECDynArray_ECDynArray.cpp
// FUNCTION: 0x0054CAB0 ECBase::ECDynArray<Animation::ClipContribution>::ECDynArray
template ECBase::ECDynArray<Animation::ClipContribution>::ECDynArray(unsigned int count);

// From src/Core/0x0054CB50_ECBase_ECDynArray_Clear.cpp
// FUNCTION: 0x0054CB50
void ECBase::ECDynArray<Elem12A>::Clear(bool freeMemory)
{
    if (freeMemory) {
        erase(begin(), end());
        std::vector<Elem12A>().swap(*this);
        return;
    }
    if (!empty()) {
        resize(0);
    }
}

// From src/Core/0x005567E0_ECBase_ECDynArray_Clear.cpp
// FUNCTION: 0x005567E0
void ECBase::ECDynArray<float>::Clear(bool freeMemory)
{
    if (freeMemory) {
        erase(begin(), end());
        std::vector<float>().swap(*this);
        return;
    }
    if (!empty()) {
        resize(0);
    }
}
