#include "Graphics/IRenderableNode.h"
#include "CCCreature.h"
#include "CAppearance.h"
#include "TintBlock.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObject.h"
#include "ECBase/ECDynArray.h"
#include "Math/VectorUA4f.h"

template<> inline ECBase::ECDynArray<Math::VectorUA4f>::~ECDynArray() {}
template<> void std::vector<Math::VectorUA4f>::_Tidy();


// Same-unit static helper (0x006AB2A0): VC8 passes dst in esi and tintBlock on the stack.
// FUNCTION: 0x006AB2A0 CopyTintBlockToTintMaskColors
static __declspec(noinline) void CopyTintBlockToTintMaskColors(ECBase::ECDynArray<Math::VectorUA4f>* dst, TintBlock* tintBlock)
{
    if (dst->RawFirst() != 0) {
        unsigned int n = dst->InlineSize();
        if (n > 0) {
            float w = tintBlock->Colour(0).w;
            dst->GetOrDefault(0)->w = w;
        }
        if (n > 1) {
            float w = tintBlock->Colour(1).w;
            dst->GetOrDefault(1)->w = w;
        }
        if (n > 8) {
            Math::VectorUA4f& target = *dst->GetOrDefault(8);
            target.Math::VectorUA4f::VectorUA4f(&tintBlock->Colour(2));
        }
        if (n > 9) {
            Math::VectorUA4f& target = *dst->GetOrDefault(9);
            target.Math::VectorUA4f::VectorUA4f(&tintBlock->Colour(6));
        }
    }
}

// Compile the helper in the two call contexts used by CopyNeckTintToBody.
void EmitCopyTintBlockToTintMaskColors(Graphics::IRenderableNode** nodes, unsigned int count,
                                      TintBlock* tintBlock)
{
    for (unsigned int i = 0; i < count; ++i) {
        Graphics::IRenderableNode* node = nodes[i];
        if (node == 0)
            continue;
        ECBase::ECDynArray<Math::VectorUA4f>* value =
            (ECBase::ECDynArray<Math::VectorUA4f>*)((Graphics::MaterialObjectInstance*)node->GetMaterialInstance())
                ->GetVector4ArrayParameter(&CCCreature::s_tintMaskColoursParamName);
        if (value != 0) {
            CopyTintBlockToTintMaskColors(value, tintBlock);
        } else {
            ECBase::ECDynArray<Math::VectorUA4f>* defVal =
                (ECBase::ECDynArray<Math::VectorUA4f>*)((Multithreading::SynchSafePointer<Graphics::MaterialObject>*)
                    ((Stub*)((Graphics::MaterialObjectInstance*)node->GetMaterialInstance()))->GetAddress_0x4())
                        ->Get()->FindVector4ArrayParameter(&CCCreature::s_tintMaskColoursParamName);
            if (defVal != 0) {
                ECBase::ECDynArray<Math::VectorUA4f> tmp(0);
                tmp = *defVal;
                CopyTintBlockToTintMaskColors(&tmp, tintBlock);
                ((Graphics::MaterialObjectInstance*)node->GetMaterialInstance())
                    ->SetVector4ArrayParameter(&CCCreature::s_tintMaskColoursParamName, &tmp, false);
            }
        }
    }
}
