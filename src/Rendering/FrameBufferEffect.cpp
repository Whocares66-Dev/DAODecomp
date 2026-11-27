#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferStage.h"
#include "ECBase/ECDynArray.h"
#include "WStringMap.h"
#include "ECBase/ECString.h"
#include <vector>

extern unsigned int g_graphicsDetailLevel;

namespace std {
template <> vector<Renderer::FrameBufferStage*>::iterator vector<Renderer::FrameBufferStage*>::begin();
}


typedef std::vector<Renderer::FrameBufferStage*> StageVector;

__forceinline Renderer::FrameBufferStage** StagesBegin(StageVector& v)
{
    typedef StageVector::iterator (StageVector::*IteratorMethod)();
    typedef Renderer::FrameBufferStage** (StageVector::*PointerMethod)();
    return (v.*reinterpret_cast<PointerMethod>(static_cast<IteratorMethod>(&StageVector::begin)))();
}

namespace Renderer {
class FrameBufferEffect;
}


extern "C" void __cdecl _invalid_parameter_noinfo(void);

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<> vector<void*>::vector(size_type);
}


namespace std {
template<> void vector<void*>::_Tidy();
}


// FUNCTION: 0x0045F310
void Renderer::FrameBufferEffect::EnableDependencies() {
    unsigned int count = requirements.size();
    for (unsigned i = 0; i < count; ++i) {
        FrameBufferEffect* effect = requirements[i];
        if (!effect->enabled) {
            effect->SetEnabled(true);
            effect->UpdateDependencies(1);
        }
    }
}

// FUNCTION: 0x0045F500
void* Renderer::FrameBufferEffect::GetStage(unsigned int index) {
    if (index < stages.size()) {
        return (*stages.GetOrDefault(index));
    }
    return 0;
}

// FUNCTION: 0x0045F610
void Renderer::FrameBufferEffect::RemoveDependent(FrameBufferEffect* effect)
{
    ECBase::ECDynArray<FrameBufferEffect*>* d = &dependents;
    unsigned int index = 0;
    unsigned int count = d->size();
    bool removed = false;
    do {
        if ((unsigned int)index >= (unsigned int)count) {
            return;
        }
        if ((*d)[index] == effect) {
            removed = true;
            d->RemoveAt(index);
        }
        index = index + 1;
    } while (!removed);
}

// FUNCTION: 0x0045F680
void Renderer::FrameBufferEffect::DetachFromRequirements() {
    unsigned count = requirements.size();

    for (unsigned i = 0; i < count; ) {
        requirements[i]->RemoveDependent(this);
        if (i + 1 < count) {
            ++i;
            continue;
        }
        break;
    }
}

// From src/Rendering/0x0045F820_Renderer_FrameBufferEffect_Refresh.cpp
// FUNCTION: 0x0045F820
void Renderer::FrameBufferEffect::Refresh()
{
    for (unsigned int i = 0; i < stages.size(); ++i) {
        FrameBufferStage** p
            = (i < stages.size()) ? stages.RawFirst() + i : &ECBase::ECDynArray<FrameBufferStage*>::s_default;
        (*p)->Refresh();
    }
}

// FUNCTION: 0x0045F870
void Renderer::FrameBufferEffect::UpdateDependencies(unsigned int flags) {
    if (flags & 1) {
        EnableDependencies();
    }
    if (flags & 2) {
        ReleaseRequirements();
    }
    if (flags & 4) {
        DetachFromRequirements();
    }
}

// FUNCTION: 0x0045FAE0
void Renderer::FrameBufferEffect::ReleaseRequirements() {
    unsigned count = requirements.size();
    for (unsigned i = 0; i < count; ++i) {
        FrameBufferEffect* req = (*requirements.GetOrDefault(i));
        unsigned dcount = req->dependents.size();
        unsigned j = 0;
        unsigned char any = 0;
        do {
            if (j < dcount) {
                FrameBufferEffect* d = (*req->dependents.GetOrDefault(j));
                if (d != this) any |= d->enabled;
                ++j;
            } else {
                break;
            }
        } while (!any);
        if (!any) {
            req->SetEnabled(false);
            req->UpdateDependencies(2);
        }
    }
}

// From src/Rendering/0x004600B0_Renderer_FrameBufferEffect_Run.cpp
// FUNCTION: 0x004600B0
void Renderer::FrameBufferEffect::Run(int event)
{
    if (enabled != 0 && minLod <= (int)g_graphicsDetailLevel) {
        BroadcastEvent(event);
        ECBase::ECDynArray<FrameBufferStage*>* v = &stages;
        FrameBufferStage** items = StagesBegin(*v);
        FrameBufferStage** first = v->RawFirst();
        int count;
        if (first == 0) {
            count = 0;
        } else {
            count = ((int)v->RawLast() - (int)first) >> 2;
        }
        for (int i = 0; i < count; ++i) {
            items[i]->Run(event);
        }
    }
}

// FUNCTION: 0x00461400
Renderer::FrameBufferEffect::FrameBufferEffect(const void* name)
    : enabled(0), stages(0), resources(0), dependents(0), requirements(0) {
    layer = 0;
    minLod = 0;
    availability88 = 0;
    this->name.Assign((const wchar_t*)name);
}
