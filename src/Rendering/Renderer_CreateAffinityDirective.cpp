// The original translation unit of the object 0x0046E770..0x0046E9F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Renderer/SubmissionQueueProgram.h"
#include "Renderer/ADAlways.h"
#include <new>
#include "Renderer/ADClassAffinity.h"
#include "Renderer/ADNodeShadowCasterAffinity.h"
#include "Renderer/ADNodeInvisibleShadowCasterAffinity.h"
#include "Renderer/ADIncludesSemanticAffinity.h"
#include "Renderer/ADNoShadowCastAffinity.h"
#include "Renderer/ADSemanticNameAffinity.h"
#include "Renderer/ADMaterialNameAffinity.h"
#include "Renderer/ADAttributeAffinity.h"
#include "Renderer/ADMultiPassAffinity.h"

static __forceinline int SubmissionGroupCount(Renderer::SubmissionGroupList *l)
{
    return l->first == 0 ? 0 : l->last - l->first;
}

template <class T> __forceinline T *VectorData(std::vector<T> &v)
{
    if (!v.empty())
        return &v.front();
    return 0;
}

namespace Renderer
{
inline ADMultiPassAffinity::ADMultiPassAffinity()
{
}

__forceinline void InitializeAffinity(ADClassAffinity *p, int a, int b)
{
    new (p) ADClassAffinity;
    p->maskLow = b;
    p->maskHigh = a;
}

__forceinline void InitializeAffinity(ADAttributeAffinity *p, int a)
{
    new (p) ADAttributeAffinity;
    p->attributeMask = a;
}

__forceinline void InitializeAffinity(ADMultiPassAffinity *p, unsigned char b)
{
    new (p) ADMultiPassAffinity;
    p->multiPass = b;
}

// FUNCTION: 0x0046E400 Renderer::IAffinityDirective::~IAffinityDirective
// FUNCTION: 0x0046E770
void *__cdecl CreateAffinityDirective(int type, void *arg)
{
    switch (type)
    {
    case 0:
        return new ADAlways();
    case 1: {
        ADClassAffinity *p = (ADClassAffinity *)::operator new(sizeof(ADClassAffinity));
        if (p)
        {
            InitializeAffinity(p, ((const int *)arg)[1], ((const int *)arg)[0]);
            return p;
        }
        break;
    }
    case 2: {
        ADAttributeAffinity *p = (ADAttributeAffinity *)::operator new(sizeof(ADAttributeAffinity));
        if (p)
        {
            InitializeAffinity(p, ((const int *)arg)[0]);
            return p;
        }
        break;
    }
    case 3:
        return new ADMaterialNameAffinity((const wchar_t *)arg);
    case 4:
        return new ADSemanticNameAffinity((const wchar_t *)arg);
    case 5:
        return new ADIncludesSemanticAffinity((const wchar_t *)arg);
    case 6:
        return new ADNoShadowCastAffinity();
    case 7:
        return new ADNodeShadowCasterAffinity(*(const int *)arg);
    case 8:
        return new ADNodeInvisibleShadowCasterAffinity(*(const int *)arg);
    case 9: {
        ADMultiPassAffinity *p = (ADMultiPassAffinity *)::operator new(sizeof(ADMultiPassAffinity));
        if (p)
        {
            InitializeAffinity(p, *(const unsigned char *)arg);
            return p;
        }
        break;
    }
    }
    return 0;
}

} // namespace Renderer

unsigned Renderer::SubmissionQueueProgram::s_nextSerial;

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool Renderer::ADMultiPassAffinity::vf08()
{
    return false;
}
