#include "ECBase/ECDynArray.h"
#include <xmmintrin.h>
#include "Quaternion.h"  // verified class header (tools/adopt.py)
void __cdecl _invalid_parameter_noinfo();



struct Vec3 { float x,y,z; };
namespace EC { namespace Cutscene {
class Actor {
public:
    struct BlendGadRecord { float weight; Vec3 position; Quaternion orientation; int unk20; };
    float* GetStageLocalPosition(float* out);
    float* GetStageLocalOrientation(float* out);
    void SetStageLocalOrientation(const Quaternion&,int);
    void SetStagePlace(const Math::Vector4f*,int);
    void AddBlendGad(float,float*,float*);
    void ApplyExtendedGads();
    int pad0[0x548/4];
    ECBase::ECDynArray<BlendGadRecord> extendedList;
};
}}
// FUNCTION: 0x007D84A0
void EC::Cutscene::Actor::ApplyExtendedGads() {
    BlendGadRecord* cur = extendedList.Begin();
    for (; cur != extendedList.End(); ++cur) {
        if (cur->weight < 0.0f) {
            Math::Vector4f offset;
            offset.x=cur->position.x; offset.y=cur->position.y; offset.z=cur->position.z;
            Math::Vector4f pos;
            Math::Vector4f sum;
            float* p=GetStageLocalPosition((float*)&pos);
            _mm_store_ps((float*)&sum,_mm_add_ps(_mm_load_ps(p),_mm_load_ps((float*)&offset)));
            SetStagePlace(&sum,0);
            Math::Vector4f ori;
            Quaternion product;
            SetStageLocalOrientation(*Quaternion::Multiply(&product,cur->orientation,*(Quaternion*)GetStageLocalOrientation((float*)&ori)),0);
        } else {
            Math::Vector4f pos; pos.x=cur->position.x; pos.y=cur->position.y; pos.z=cur->position.z;
            AddBlendGad(cur->weight,(float*)&pos,(float*)&cur->orientation);
        }
    }
}

