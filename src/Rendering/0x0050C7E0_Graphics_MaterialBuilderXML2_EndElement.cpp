#include <windows.h>
#define std MaterialParamTemp_std
#define MaterialBuilderTemp MaterialParamTemp_MaterialBuilderTemp
#define ECBase MaterialParamTemp_ECBase
#include "Graphics/MaterialParamTemp.h"
#undef std
#undef MaterialBuilderTemp
#undef ECBase
#define std MaterialSemanticTemp_std
#define MaterialBuilderTemp MaterialSemanticTemp_MaterialBuilderTemp
#define ECBase MaterialSemanticTemp_ECBase
#include "Graphics/MaterialSemanticTemp.h"
#undef std
#undef MaterialBuilderTemp
#undef ECBase
#define std MaterialEffectParamTemp_std
#define MaterialBuilderTemp MaterialEffectParamTemp_MaterialBuilderTemp
#include "Graphics/MaterialEffectParamTemp.h"
#undef std
#undef MaterialBuilderTemp
#define std MaterialLogicTestTemp_std
#define MaterialBuilderTemp MaterialLogicTestTemp_MaterialBuilderTemp
#include "Graphics/MaterialLogicTestTemp.h"
#undef std
#undef MaterialBuilderTemp
#define std MaterialInternalParamTemp_std
#define MaterialBuilderTemp MaterialInternalParamTemp_MaterialBuilderTemp
#define ECBase MaterialInternalParamTemp_ECBase
#define MaterialPassTemp MaterialInternalParamTemp_MaterialPassTemp
#define MaterialParam MaterialInternalParamTemp_MaterialParam
#include "Graphics/MaterialInternalParamTemp.h"
#undef std
#undef MaterialBuilderTemp
#undef ECBase
#undef MaterialPassTemp
#undef MaterialParam
#define std MaterialParamSetTemp_std
#define MaterialBuilderTemp MaterialParamSetTemp_MaterialBuilderTemp
#include "Graphics/MaterialParamSetTemp.h"
#undef std
#undef MaterialBuilderTemp
#define std MaterialRequiredStreamTemp_std
#define MaterialBuilderTemp MaterialRequiredStreamTemp_MaterialBuilderTemp
#include "Graphics/MaterialRequiredStreamTemp.h"
#undef std
#undef MaterialBuilderTemp
#define std MaterialTechniqueTemp_std
#define MaterialBuilderTemp MaterialTechniqueTemp_MaterialBuilderTemp
#define ECBase MaterialTechniqueTemp_ECBase
#include "Graphics/MaterialTechniqueTemp.h"
#undef std
#undef MaterialBuilderTemp
#undef ECBase
#define std MaterialLogicTemp_std
#define MaterialBuilderTemp MaterialLogicTemp_MaterialBuilderTemp
#define ECBase MaterialLogicTemp_ECBase
#include "Graphics/MaterialLogicTemp.h"
#undef std
#undef MaterialBuilderTemp
#undef ECBase
#define std MaterialBuilderTemp_std
#include "Graphics/MaterialBuilderTemp.h"
#undef std
#define std MaterialTemp_std
#define MaterialBuilderTemp MaterialTemp_MaterialBuilderTemp
#define ECBase MaterialTemp_ECBase
#define MaterialSemanticTemp MaterialTemp_MaterialSemanticTemp
#define ResourceHandle MaterialTemp_ResourceHandle
#include "Graphics/MaterialTemp.h"
#undef std
#undef MaterialBuilderTemp
#undef ECBase
#undef MaterialSemanticTemp
#undef ResourceHandle
#include "ResourceHandle.h"
#define std MaterialPassTemp_std
#define MaterialBuilderTemp MaterialPassTemp_MaterialBuilderTemp
#define ECBase MaterialPassTemp_ECBase
#include "Graphics/MaterialPassTemp.h"
#undef std
#undef MaterialBuilderTemp
#undef ECBase
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();
#include <wchar.h>
#include "XMLParser2/IBuilder.h"
namespace std
{
    template<class T> struct _Vector_const_iterator
    {
        void* owner;
        T* ptr;
        __declspec(noalias) T& operator*();
        __declspec(noalias) _Vector_const_iterator& operator++();
        __declspec(noalias) bool operator!=(const _Vector_const_iterator&) const;
    };
    template<class T> struct vector
    {
        typedef _Vector_const_iterator<T> iterator;
        int proxy;
        T* first;
        T* last;
        T* endp;
        vector(unsigned);
        ~vector()
        {
            _Tidy();
        }
        void _Tidy() throw();
        unsigned size() const;
        __declspec(noalias) iterator begin();
        __declspec(noalias) iterator end();
        void push_back(const T&);
    };
    struct wstring
    {
        int alloc;
        union
        {
            wchar_t* ptr;
            wchar_t buf[8];
        };
        unsigned size, capacity;
        const wchar_t* c_str() const
        {
            if (capacity >= 8) return ptr;
            else
            {
                _ReadWriteBarrier();
                return buf;
            }
        }
    };
}
namespace ECBase
{
    template<class T> struct ECDynArray : std::vector<T>
    {
        T* At(unsigned);
        void RemoveAt(unsigned);
        static T s_default;
        unsigned count() const
        {
            return !this->first ? 0 : this->last-this->first;
        }
        T& operator[](unsigned i)
        {
            if (!(i < count())) _invalid_parameter_noinfo();
            return this->first[i];
        }
        T& at(unsigned i)
        {
            return i < count() ? (*this)[i] : s_default;
        }
    };
}
namespace Graphics
{
    class MaterialArtParameter;
    class MaterialParam;

    class MaterialBuilderXML2 : public XMLParser2::IBuilder
    {
        public:
        virtual ~MaterialBuilderXML2();
        virtual void StartElement(unsigned short*,unsigned short**);
        virtual void EndElement(unsigned short*);
        virtual void CharacterData(const wchar_t*,int);
        virtual Multithreading::SynchSafePointer<int> TakeResult();
        ResourceHandle data4;
        bool unkC;
        char padD[3];
        ECBase::ECDynArray<MaterialBuilderTemp*> vec10;
        bool unk20;
        char pad21[3];
        void* parser;
        bool unk28;
        char pad29[3];
        std::vector<MaterialBuilderTemp*> vec2c;
        void* FindParamSet(const wchar_t*);
    };
}
namespace {
// Some standalone headers declare result-bearing virtual slots as void.
template<unsigned N> struct SlotPrefix : SlotPrefix<N-1> {
    virtual void Reserved(SlotPrefix<N>*);
};
template<> struct SlotPrefix<0> {};
template<class R, unsigned N> struct ResultSlot : SlotPrefix<N> {
    virtual R Read();
};

}
// FUNCTION: 0x0050C7E0
void Graphics::MaterialBuilderXML2::EndElement(unsigned short* name)
{
    MaterialBuilderXML2* self = this;
    if (!_wcsicmp((const wchar_t*)name,L"Meta"))
    {
        unk28 = false;
        return;
    }
    MaterialBuilderTemp* child = vec10.at(vec10.count()-1);
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 1)
    {
        child->Build();
        if (!unk20)
        {
            reinterpret_cast<MaterialTemp_ResourceHandle&>(data4) =
                reinterpret_cast<ResultSlot<Multithreading::SynchSafePointer<int>, 6>*>(child)->Read();
        }
        delete child;
        unkC = true;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 2)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.count()-2);
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 1) ((MaterialTemp*)parent)->AddSemantic((unsigned)child);
        else goto discard;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 4)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.count()-2);
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 2) ((MaterialSemanticTemp*)parent)->SetLogic(child);
        else if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 4) ((MaterialLogicTemp*)parent)->AddPass((unsigned)child);
        else goto discard;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 0x200)
    {
        child->Build();
        {
            MaterialBuilderTemp* parent = *vec10.At(vec10.size()-2);
            if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 4) ((MaterialLogicTemp*)parent)->AddTestFlags(reinterpret_cast<ResultSlot<unsigned, 4>*>(child)->Read());
        }
        discard: _ReadWriteBarrier();
        delete child;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 8)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.size()-2);
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 4) ((MaterialLogicTemp*)parent)->SetTechnique(child);
        else delete child;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 16)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.size()-2);
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 8) ((MaterialTechniqueTemp*)parent)->AddPass((unsigned)child);
        else delete child;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 32)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.size()-2);
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 16)
        {
            if (((MaterialParamTemp*)child)->GetParam())
            {
                ((MaterialPassTemp*)parent)->AddParam((MaterialArtParameter*)((MaterialParamTemp*)child)->GetParam(),false);
                delete child;
            }
            else goto discard;
        }
        else if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 0x1000) ((MaterialTechniqueTemp*)parent)->MaterialTechniqueTemp::AddPass((unsigned)child);
        else goto discard;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 64)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.size()-2);
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 16)
        {
            if (((MaterialInternalParamTemp*)child)->GetParam())
            {
                ((MaterialPassTemp*)parent)->AddInternalParam((MaterialParam*)((MaterialInternalParamTemp*)child)->GetParam(),false);
                delete child;
            }
            else goto discard;
        }
        else if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 0x1000) ((MaterialParamSetTemp*)parent)->AddInternalParam((unsigned)child);
        else goto discard;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 0x800)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.size()-2);
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 16)
        {
            MaterialParam* p = reinterpret_cast<ResultSlot<MaterialParam*, 4>*>(child)->Read();
            MaterialArtParameter* q = (MaterialArtParameter*)((MaterialEffectParamTemp*)child)->unkBC;
            if(p) ((MaterialPassTemp*)parent)->AddInternalParam((MaterialParam*)p,false);
            if(q) ((MaterialPassTemp*)parent)->AddParam(q,false);
            delete child;
        }
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 0x80)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.size()-2);
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 16) ((MaterialPassTemp*)parent)->AddRequiredStream(*reinterpret_cast<ResultSlot<MaterialPassTemp_std::wstring*, 4>*>(child)->Read());
        delete child;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 0x400)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.size()-2);
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 16) ((MaterialPassTemp*)parent)->AddEffectStage((char*)child+8);
        delete child;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 0x1000)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.size()-2);
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 1)
        {
            MaterialBuilderTemp* entry = child;
            vec2c.push_back(entry);
        }
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 0x2000)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.size()-2);
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 16)
        {
            MaterialParamSetTemp* set = (MaterialParamSetTemp*)self->FindParamSet(((std::wstring*)((char*)child+8))->c_str());
            if (set)
            {
                std::vector<void*> internal(0);
                set->CreateInternalParams(&internal);
                for (std::vector<void*>::iterator it=internal.begin(); it != internal.end(); ++it) ((MaterialPassTemp*)parent)->AddInternalParam((MaterialParam*)*it,true);
                std::vector<void*> params(0);
                set->CreateParams(&params);
                for (std::vector<void*>::iterator it=params.begin(); it != params.end(); ++it) ((MaterialPassTemp*)parent)->AddParam((MaterialArtParameter*)*it,true);
            }
        }
        delete child;
        goto finish;
    }
    {
        child = *vec10.At(vec10.size()-1);
        child->Build();
        delete child;
    }
    finish:
    vec10.RemoveAt(vec10.count()-1);
}
