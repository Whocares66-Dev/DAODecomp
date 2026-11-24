#include <wchar.h>
#include "Graphics/MaterialBuilderXML2.h"
#include "Graphics/MaterialBuilderTemp.h"
#include "Graphics/MaterialTemp.h"
#include "Graphics/MaterialSemanticTemp.h"
#include "Graphics/MaterialLogicTemp.h"
#include "Graphics/MaterialLogicTestTemp.h"
#include "Graphics/MaterialTechniqueTemp.h"
#include "Graphics/MaterialPassTemp.h"
#include "Graphics/MaterialParamTemp.h"
#include "Graphics/MaterialInternalParamTemp.h"
#include "Graphics/MaterialEffectParamTemp.h"
#include "Graphics/MaterialRequiredStreamTemp.h"
#include "Graphics/MaterialParamSetTemp.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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
        inMeta = false;
        return;
    }
    MaterialBuilderTemp* child = stack[stack.size()-1];
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 1)
    {
        child->Build();
        if (!reuseMaterial)
        {
            material = reinterpret_cast<ResultSlot<Multithreading::SynchSafePointer<Material>, 6>*>(child)->Read();
        }
        delete child;
        built = true;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 2)
    {
        child->Build();
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(stack.At(stack.size()-2));
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 1) ((MaterialTemp*)parent)->AddSemantic((unsigned)child);
        else goto discard;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 4)
    {
        child->Build();
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(stack.At(stack.size()-2));
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 2) ((MaterialSemanticTemp*)parent)->SetLogic(child);
        else if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 4) ((MaterialLogicTemp*)parent)->AddPass((unsigned)child);
        else goto discard;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 0x200)
    {
        child->Build();
        {
            MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(stack.At(stack.size()-2));
            if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 4) ((MaterialLogicTemp*)parent)->AddTestFlags(reinterpret_cast<ResultSlot<unsigned, 4>*>(child)->Read());
        }
        discard: _ReadWriteBarrier();
        delete child;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 8)
    {
        child->Build();
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(stack.At(stack.size()-2));
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 4) ((MaterialLogicTemp*)parent)->SetTechnique(child);
        else delete child;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 16)
    {
        child->Build();
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(stack.At(stack.size()-2));
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 8) ((MaterialTechniqueTemp*)parent)->AddPass((unsigned)child);
        else delete child;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 32)
    {
        child->Build();
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(stack.At(stack.size()-2));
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
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(stack.At(stack.size()-2));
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
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(stack.At(stack.size()-2));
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
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(stack.At(stack.size()-2));
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 16) ((MaterialPassTemp*)parent)->AddRequiredStream(*reinterpret_cast<ResultSlot<ECBase::ECString*, 4>*>(child)->Read());
        delete child;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 0x400)
    {
        child->Build();
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(stack.At(stack.size()-2));
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 16) ((MaterialPassTemp*)parent)->AddEffectStage(*(ECBase::ECString*)((char*)child+8));
        delete child;
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 0x1000)
    {
        child->Build();
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(stack.At(stack.size()-2));
        if (reinterpret_cast<ResultSlot<unsigned, 3>*>(parent)->Read() & 1)
        {
            MaterialBuilderTemp* entry = child;
            paramSets.push_back(entry);
        }
        goto finish;
    }
    if (reinterpret_cast<ResultSlot<unsigned, 3>*>(child)->Read() & 0x2000)
    {
        child->Build();
        MaterialBuilderTemp* parent = *static_cast<MaterialBuilderTemp**>(stack.At(stack.size()-2));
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
        child = *static_cast<MaterialBuilderTemp**>(stack.At(stack.size()-1));
        child->Build();
        delete child;
    }
    finish:
    stack.RemoveAt(stack.size()-1);
}
