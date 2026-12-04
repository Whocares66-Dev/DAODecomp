#include "TintBlock.h"
#include "CAppearance.h"
#include "Math/Float4.h"
#include "Graphics/IRenderableNode.h"
#include "CCCreature.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObject.h"
#include "ECBase/ECDynArray.h"

template <> inline ECBase::ECDynArray<Math::VectorUA4f>::~ECDynArray()
{
}

// FUNCTION: 0x0069EC70
TintBlock::TintBlock(const TintBlock &src) : name(src.name)
{
    ((Math::VectorUA4f *)colourStorage)[0].Math::VectorUA4f::VectorUA4f(
        ((const Math::VectorUA4f *)src.colourStorage)[0]);
    ((Math::VectorUA4f *)colourStorage)[1].Math::VectorUA4f::VectorUA4f(
        ((const Math::VectorUA4f *)src.colourStorage)[1]);
    ((Math::VectorUA4f *)colourStorage)[2].Math::VectorUA4f::VectorUA4f(
        ((const Math::VectorUA4f *)src.colourStorage)[2]);
    ((Math::VectorUA4f *)colourStorage)[3].Math::VectorUA4f::VectorUA4f(
        ((const Math::VectorUA4f *)src.colourStorage)[3]);
    ((Math::VectorUA4f *)colourStorage)[4].Math::VectorUA4f::VectorUA4f(
        ((const Math::VectorUA4f *)src.colourStorage)[4]);
    ((Math::VectorUA4f *)colourStorage)[5].Math::VectorUA4f::VectorUA4f(
        ((const Math::VectorUA4f *)src.colourStorage)[5]);
    ((Math::VectorUA4f *)colourStorage)[6].Math::VectorUA4f::VectorUA4f(
        ((const Math::VectorUA4f *)src.colourStorage)[6]);
    ((Math::VectorUA4f *)colourStorage)[7].Math::VectorUA4f::VectorUA4f(
        ((const Math::VectorUA4f *)src.colourStorage)[7]);
    ((Math::VectorUA4f *)colourStorage)[8].Math::VectorUA4f::VectorUA4f(
        ((const Math::VectorUA4f *)src.colourStorage)[8]);
    ((Math::VectorUA4f *)colourStorage)[9].Math::VectorUA4f::VectorUA4f(
        ((const Math::VectorUA4f *)src.colourStorage)[9]);
}

// FUNCTION: 0x0069F6A0
TintBlock &TintBlock::operator=(const TintBlock &source)
{
    TintBlock *s = const_cast<TintBlock *>(&source);
    this->name = s->name;
    Colour(0).Math::VectorUA4f::VectorUA4f(s->Colour(0));
    Colour(1).Math::VectorUA4f::VectorUA4f(s->Colour(1));
    Colour(2).Math::VectorUA4f::VectorUA4f(s->Colour(2));
    Colour(3).Math::VectorUA4f::VectorUA4f(s->Colour(3));
    Colour(4).Math::VectorUA4f::VectorUA4f(s->Colour(4));
    Colour(5).Math::VectorUA4f::VectorUA4f(s->Colour(5));
    Colour(6).Math::VectorUA4f::VectorUA4f(s->Colour(6));
    Colour(7).Math::VectorUA4f::VectorUA4f(s->Colour(7));
    Colour(8).Math::VectorUA4f::VectorUA4f(s->Colour(8));
    Colour(9).Math::VectorUA4f::VectorUA4f(s->Colour(9));
    return *this;
}

// FUNCTION: 0x006AB2A0 CopyTintBlockToTintMaskColors
static __declspec(noinline) void CopyTintBlockToTintMaskColors(ECBase::ECDynArray<Math::VectorUA4f> *dst,
                                                               TintBlock *tintBlock)
{
    if (dst->RawFirst() != 0)
    {
        unsigned int n = dst->InlineSize();
        if (n > 0)
        {
            float w = tintBlock->Colour(0).w;
            dst->GetOrDefault(0)->w = w;
        }
        if (n > 1)
        {
            float w = tintBlock->Colour(1).w;
            dst->GetOrDefault(1)->w = w;
        }
        if (n > 8)
        {
            Math::VectorUA4f &target = *dst->GetOrDefault(8);
            target.Math::VectorUA4f::VectorUA4f(&tintBlock->Colour(2));
        }
        if (n > 9)
        {
            Math::VectorUA4f &target = *dst->GetOrDefault(9);
            target.Math::VectorUA4f::VectorUA4f(&tintBlock->Colour(6));
        }
    }
}

// Compile the helper in the two call contexts used by CopyNeckTintToBody.
void EmitCopyTintBlockToTintMaskColors(Graphics::IRenderableNode **nodes, unsigned int count, TintBlock *tintBlock)
{
    for (unsigned int i = 0; i < count; ++i)
    {
        Graphics::IRenderableNode *node = nodes[i];
        if (node == 0)
            continue;
        ECBase::ECDynArray<Math::VectorUA4f> *value =
            (ECBase::ECDynArray<Math::VectorUA4f> *)((Graphics::MaterialObjectInstance *)node->GetMaterialInstance())
                ->GetVector4ArrayParameter(&CCCreature::s_tintMaskColoursParamName);
        if (value != 0)
        {
            CopyTintBlockToTintMaskColors(value, tintBlock);
        }
        else
        {
            ECBase::ECDynArray<Math::VectorUA4f> *defVal =
                (ECBase::ECDynArray<Math::VectorUA4f> *)((Graphics::MaterialObjectInstance *)
                                                             node->GetMaterialInstance())
                    ->GetMaterialObjectHandle()
                    ->Get()
                    ->FindVector4ArrayParameter(&CCCreature::s_tintMaskColoursParamName);
            if (defVal != 0)
            {
                ECBase::ECDynArray<Math::VectorUA4f> tmp(0);
                tmp = *defVal;
                CopyTintBlockToTintMaskColors(&tmp, tintBlock);
                ((Graphics::MaterialObjectInstance *)node->GetMaterialInstance())
                    ->SetVector4ArrayParameter(&CCCreature::s_tintMaskColoursParamName, &tmp, false);
            }
        }
    }
}
