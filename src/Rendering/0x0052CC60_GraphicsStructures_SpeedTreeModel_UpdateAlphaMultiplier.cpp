#include "SmartData/Attribute.h"
#include "Graphics/MaterialSemantic.h"  // verified class header (tools/adopt.py)
namespace Graphics {
class MaterialSemantic;
unsigned __int64 ParseMaterialCategory(const wchar_t* name);
}



namespace Graphics {

}

extern float g_cutoffFade;

namespace GraphicsStructures {

class SpeedTreeModel {
public:
    int pad0[0x1bc / 4];
    unsigned int flags;
    int pad1[(0xacc - 0x1c0) / 4];
    float alphaMultiplier;
    int pad2[(0xd28 - 0xad0) / 4];
    void* branchMaterial;
    void UpdateAlphaMultiplier();
};

// FUNCTION: 0x0052CC60
void SpeedTreeModel::UpdateAlphaMultiplier()
{
    if ((flags & 0x40000000) != 0) {
        static const double s_minAlphaMultiplierCompare = 0.12;
        static const float s_minAlphaMultiplier = 0.12f;
        float fVar1;
        if (g_cutoffFade < s_minAlphaMultiplierCompare) {
            fVar1 = s_minAlphaMultiplier;
        } else {
            fVar1 = g_cutoffFade;
        }
        alphaMultiplier = fVar1;
        static unsigned __int64 s_transparentCategory = Graphics::ParseMaterialCategory(L"transparent");
        if (alphaMultiplier < 1.0f) {
            ((SmartData::Attribute<Graphics::MaterialSemantic*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)branchMaterial)->Get()->AddCategories((unsigned int)s_transparentCategory, (unsigned int)(s_transparentCategory >> 32));
            return;
        }
        ((SmartData::Attribute<Graphics::MaterialSemantic*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)branchMaterial)->Get()->RemoveCategories((unsigned int)s_transparentCategory, (unsigned int)(s_transparentCategory >> 32));
    }
}

}
