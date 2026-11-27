#include "Graphics/IRenderableNode.h"
#include "CCCreature.h"
#include "CAppearance.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "TintBlock.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObject.h"
#include "ECBase/ECDynArray.h"
#include "Math/VectorUA4f.h"

template<> inline ECBase::ECDynArray<Math::VectorUA4f>::~ECDynArray() {}
template<> void std::vector<Math::VectorUA4f>::_Tidy();

extern Graphics::IRenderableNode* __cdecl FindEquipmentPartNode(CAppearance* appearance, AnimBase* anim, unsigned char part);

// Same-unit static helper (0x006AB2A0): VC8 passes dst in esi and tintBlock on the stack.
static __declspec(noinline) void CopyTintBlockToTintMaskColors(ECBase::ECDynArray<Math::VectorUA4f>* dst, TintBlock* tintBlock)
{
    unsigned int n = dst->InlineSize();
    if (dst->RawFirst() != 0) {
        if (n > 0) {
            (*dst)[0].w = tintBlock->Colour(0).w;
        }
        if (n > 1) {
            (*dst)[1].w = tintBlock->Colour(1).w;
        }
        if (n > 8) {
            Math::VectorUA4f& target = (*dst)[8];
            target.Math::VectorUA4f::VectorUA4f(&tintBlock->Colour(2));
        }
        if (n > 9) {
            Math::VectorUA4f& target = (*dst)[9];
            target.Math::VectorUA4f::VectorUA4f(&tintBlock->Colour(6));
        }
    }
}

// FUNCTION: 0x006B7400
void __cdecl CCCreature::CopyNeckTintToBody(CAppearance* appearance, AnimBase* anim, TintBlock* tintBlock)
{
    Graphics::IBaseObject* model = anim->modelLods->currentModel;
    if (model != 0) {
        unsigned char part = 0;
        do {
            Graphics::IRenderableNode* node = FindEquipmentPartNode(appearance, anim, part);
            if (node != 0) {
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
            ++part;
        } while (part < 3);
    }
}
