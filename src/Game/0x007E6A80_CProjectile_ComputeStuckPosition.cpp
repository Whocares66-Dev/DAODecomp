#include "SmartData/Attribute.h"
#include <stdlib.h>
#include <xmmintrin.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#include "Gff4/TypeWord.h"
// The two verified headers carry independent declarations of their helpers.
namespace EffectsHolderDeclarations {
namespace Gff4 { using ::Gff4::TypeWord; }
#include "EffectsHolder.h"  // verified class header (tools/adopt.py)
}

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}

struct __declspec(align(16)) Quaternion {
    float x, y, z, w;
    Math::Vector4f* GetYAxis(Math::Vector4f* out) const;
};

struct AnimBase {
    Quaternion GetOrientation() const;
};

namespace SmartData {
struct SmartObject {
    virtual void* GetClassInfo();
    int pad04[(0x58 - 4) / 4];
};
}

struct CCObject : CGameObject, SmartData::SmartObject, SEffectsHolder {
    int pad78[(0x440 - 0x78) / 4];
};

struct CProjectile : CCObject {
    int pad440[(0x46c - 0x440) / 4];
    float modelLength;
    Math::Vector4f ComputeStuckPosition(const Math::Vector4f& hitPoint);
};

// FUNCTION: 0x007E6A80
Math::Vector4f CProjectile::ComputeStuckPosition(const Math::Vector4f& hitPoint)
{
    const float embeddedLength = static_cast<float>(
        0.25 * modelLength + modelLength * ((rand() % 100) / 100.0 * 0.25));
    const float distance = modelLength - embeddedLength;

    Math::Vector4f axisOut;
    const Math::Vector4f* axis = reinterpret_cast<AnimBase*>(GetAnimation())->GetOrientation().GetYAxis(&axisOut);
    Math::Vector4f scaled;
    scaled.x = axis->x * distance;
    scaled.y = axis->y * distance;
    scaled.z = axis->z * distance;

    Math::Vector4f result;
    *reinterpret_cast<__m128*>(&result) = _mm_add_ps(
        *reinterpret_cast<const __m128*>(&hitPoint), *reinterpret_cast<const __m128*>(&scaled));
    return result;
}
