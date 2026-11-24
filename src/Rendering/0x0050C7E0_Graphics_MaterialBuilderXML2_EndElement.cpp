#include "Graphics/MaterialBuilderTemp.h"
#include <windows.h>
#include "Graphics/MaterialParamTemp.h"
#define std MaterialSemanticTemp_std
#define ECBase MaterialSemanticTemp_ECBase
#include "Graphics/MaterialSemanticTemp.h"
#undef std
#undef ECBase
#include "Graphics/MaterialEffectParamTemp.h"
#define std MaterialLogicTestTemp_std
#include "Graphics/MaterialLogicTestTemp.h"
#undef std
#define std MaterialInternalParamTemp_std
#define ECBase MaterialInternalParamTemp_ECBase
#define MaterialPassTemp MaterialInternalParamTemp_MaterialPassTemp
#define MaterialParam MaterialInternalParamTemp_MaterialParam
#include "Graphics/MaterialInternalParamTemp.h"
#undef std
#undef ECBase
#undef MaterialPassTemp
#undef MaterialParam
#define std MaterialParamSetTemp_std
#include "Graphics/MaterialParamSetTemp.h"
#undef std
#define std MaterialRequiredStreamTemp_std
#include "Graphics/MaterialRequiredStreamTemp.h"
#undef std
#define std MaterialTechniqueTemp_std
#define ECBase MaterialTechniqueTemp_ECBase
#include "Graphics/MaterialTechniqueTemp.h"
#undef std
#undef ECBase
#define std MaterialLogicTemp_std
#define ECBase MaterialLogicTemp_ECBase
#include "Graphics/MaterialLogicTemp.h"
#undef std
#undef ECBase
#define std MaterialBuilderTemp_std
#include "Graphics/MaterialBuilderTemp.h"
#undef std
#define std MaterialTemp_std
#define ECBase MaterialTemp_ECBase
#define MaterialSemanticTemp MaterialTemp_MaterialSemanticTemp
#define ResourceHandle MaterialTemp_ResourceHandle
#include "Graphics/MaterialTemp.h"
#undef std
#undef ECBase
#undef MaterialSemanticTemp
#undef ResourceHandle
#include "ResourceHandle.h"
#define std MaterialPassTemp_std
#define ECBase MaterialPassTemp_ECBase
#include "Graphics/MaterialPassTemp.h"
#undef std
#undef ECBase
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();
#include <wchar.h>
#include "XMLParser2/IBuilder.h"
#include "ECBase/ECDynArray.h"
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
        ECBase::ECDynArray<MaterialBuilderTemp*> vec2c;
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
    MaterialBuilderTemp* child = vec10[vec10.size()-1];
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
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(vec10.At(vec10.size()-2));
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 1) ((MaterialTemp*)parent)->AddSemantic((unsigned)child);
        else goto discard;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 4)
    {
        child->Build();
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(vec10.At(vec10.size()-2));
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 2) ((MaterialSemanticTemp*)parent)->SetLogic(child);
        else if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 4) ((MaterialLogicTemp*)parent)->AddPass((unsigned)child);
        else goto discard;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 0x200)
    {
        child->Build();
        {
            MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(vec10.At(vec10.size()-2));
            if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 4) ((MaterialLogicTemp*)parent)->AddTestFlags(reinterpret_cast<ResultSlot<unsigned, 4>*>(child)->Read());
        }
        discard: _ReadWriteBarrier();
        delete child;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 8)
    {
        child->Build();
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(vec10.At(vec10.size()-2));
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 4) ((MaterialLogicTemp*)parent)->SetTechnique(child);
        else delete child;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 16)
    {
        child->Build();
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(vec10.At(vec10.size()-2));
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 8) ((MaterialTechniqueTemp*)parent)->AddPass((unsigned)child);
        else delete child;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 32)
    {
        child->Build();
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(vec10.At(vec10.size()-2));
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
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(vec10.At(vec10.size()-2));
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
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(vec10.At(vec10.size()-2));
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 16)
        {
            MaterialParam* p = reinterpret_cast<ResultSlot<MaterialParam*, 4>*>(child)->Read();
            MaterialArtParameter* q = (MaterialArtParameter*)((MaterialEffectParamTemp*)child)->art;
            if(p) ((MaterialPassTemp*)parent)->AddInternalParam((MaterialParam*)p,false);
            if(q) ((MaterialPassTemp*)parent)->AddParam(q,false);
            delete child;
        }
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 0x80)
    {
        child->Build();
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(vec10.At(vec10.size()-2));
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 16) ((MaterialPassTemp*)parent)->AddRequiredStream(*reinterpret_cast<ResultSlot<MaterialPassTemp_std::wstring*, 4>*>(child)->Read());
        delete child;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 0x400)
    {
        child->Build();
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(vec10.At(vec10.size()-2));
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 16) ((MaterialPassTemp*)parent)->AddEffectStage((char*)child+8);
        delete child;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 0x1000)
    {
        child->Build();
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(vec10.At(vec10.size()-2));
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
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(vec10.At(vec10.size()-2));
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 16)
        {
            MaterialParamSetTemp* set = (MaterialParamSetTemp*)self->FindParamSet(((ECBase::ECString*)((char*)child+8))->c_str());
            if (set)
            {
                ECBase::ECDynArray<void*> internal(0);
                set->CreateInternalParams(&internal);
                for (ECBase::ECDynArray<void*>::const_iterator it=static_cast<const ECBase::ECDynArray<void*>&>(internal).begin(); it != static_cast<const ECBase::ECDynArray<void*>&>(internal).end(); ++it) ((MaterialPassTemp*)parent)->AddInternalParam((MaterialParam*)*it,true);
                ECBase::ECDynArray<void*> params(0);
                set->CreateParams(&params);
                for (ECBase::ECDynArray<void*>::const_iterator it=static_cast<const ECBase::ECDynArray<void*>&>(params).begin(); it != static_cast<const ECBase::ECDynArray<void*>&>(params).end(); ++it) ((MaterialPassTemp*)parent)->AddParam((MaterialArtParameter*)*it,true);
            }
        }
        delete child;
        goto finish;
    }
    {
        child = *static_cast<MaterialBuilderTemp**>(vec10.At(vec10.size()-1));
        child->Build();
        delete child;
    }
    finish:
    vec10.RemoveAt(vec10.size()-1);
}
