#include <new>

#define IAffinityDirective IAffinityDirective_ADClassAffinity
#include "Renderer/ADClassAffinity.h"
#undef IAffinityDirective

#define IAffinityDirective IAffinityDirective_ADNodeInvisibleShadowCasterAffinity
#define ADNodeShadowCasterAffinity ADInvisibleShadowCasterBase
#include "Renderer/ADNodeInvisibleShadowCasterAffinity.h"
#undef ADNodeShadowCasterAffinity
#undef IAffinityDirective

#define IAffinityDirective IAffinityDirective_ADIncludesSemanticAffinity
#include "Renderer/ADIncludesSemanticAffinity.h"
#undef IAffinityDirective

#define IAffinityDirective IAffinityDirective_ADNoShadowCastAffinity
#include "Renderer/ADNoShadowCastAffinity.h"
#undef IAffinityDirective

#define IAffinityDirective IAffinityDirective_ADSemanticNameAffinity
#include "Renderer/ADSemanticNameAffinity.h"
#undef IAffinityDirective

#define IAffinityDirective IAffinityDirective_ADMaterialNameAffinity
#include "Renderer/ADMaterialNameAffinity.h"
#undef IAffinityDirective

#define IAffinityDirective IAffinityDirective_ADAttributeAffinity
#include "Renderer/ADAttributeAffinity.h"
#undef IAffinityDirective

#define IAffinityDirective IAffinityDirective_ADMultiPassAffinity
#include "Renderer/ADMultiPassAffinity.h"
#undef IAffinityDirective

#define IAffinityDirective IAffinityDirective_ADNodeShadowCasterAffinity
#include "Renderer/ADNodeShadowCasterAffinity.h"
#undef IAffinityDirective

namespace Renderer {
inline IAffinityDirective_ADNodeShadowCasterAffinity::~IAffinityDirective_ADNodeShadowCasterAffinity() {}
inline IAffinityDirective_ADMultiPassAffinity::~IAffinityDirective_ADMultiPassAffinity() {}
inline IAffinityDirective_ADAttributeAffinity::~IAffinityDirective_ADAttributeAffinity() {}
inline IAffinityDirective_ADSemanticNameAffinity::~IAffinityDirective_ADSemanticNameAffinity() {}
inline IAffinityDirective_ADNoShadowCastAffinity::~IAffinityDirective_ADNoShadowCastAffinity() {}
inline IAffinityDirective_ADIncludesSemanticAffinity::~IAffinityDirective_ADIncludesSemanticAffinity() {}
inline IAffinityDirective_ADNodeInvisibleShadowCasterAffinity::~IAffinityDirective_ADNodeInvisibleShadowCasterAffinity() {}
class ADAlways {
public:
    ADAlways() {}
    virtual ~ADAlways() {}
};

inline ADMultiPassAffinity::ADMultiPassAffinity() {}

__forceinline void InitializeAffinity(ADClassAffinity* p, int a, int b) {
    new (p) ADClassAffinity;
    p->unk8 = b;
    p->unkC = a;
}
__forceinline void InitializeAffinity(ADAttributeAffinity* p, int a) {
    new (p) ADAttributeAffinity;
    p->unk4 = a;
}
__forceinline void InitializeAffinity(ADMultiPassAffinity* p, unsigned char b) {
    new (p) ADMultiPassAffinity;
    p->unk4 = b;
}

// FUNCTION: 0x0046E770
void* __cdecl CreateAffinityDirective(int type, const void* arg)
{
    switch (type) {
    case 0:
        return new ADAlways();
    case 1: {
        ADClassAffinity* p = (ADClassAffinity*)::operator new(sizeof(ADClassAffinity));
        if (p) {
            InitializeAffinity(p, ((const int*)arg)[1], ((const int*)arg)[0]);
            return p;
        }
        break;
    }
    case 2: {
        ADAttributeAffinity* p = (ADAttributeAffinity*)::operator new(sizeof(ADAttributeAffinity));
        if (p) {
            InitializeAffinity(p, ((const int*)arg)[0]);
            return p;
        }
        break;
    }
    case 3:
        return new ADMaterialNameAffinity((const wchar_t*)arg);
    case 4:
        return new ADSemanticNameAffinity((const wchar_t*)arg);
    case 5:
        return new ADIncludesSemanticAffinity((const wchar_t*)arg);
    case 6:
        return new ADNoShadowCastAffinity();
    case 7:
        return new ADNodeShadowCasterAffinity(*(const int*)arg);
    case 8:
        return new ADNodeInvisibleShadowCasterAffinity(*(const int*)arg);
    case 9: {
        ADMultiPassAffinity* p = (ADMultiPassAffinity*)::operator new(sizeof(ADMultiPassAffinity));
        if (p) {
            InitializeAffinity(p, *(const unsigned char*)arg);
            return p;
        }
        break;
    }
    }
    return 0;
}

}
