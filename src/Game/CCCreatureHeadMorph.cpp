#include "CCCreature.h"
#include "AnimBase.h"
#include "CAppearance.h"
#include "TintFile.h"
#include "GraphicsStructures/Morph.h"
#include "Math/Float4.h"

namespace ECBase
{
inline size_t hash_value(const ECString &value)
{
    return stdext::hash_value(value.textref());
}
} // namespace ECBase

using ECBase::ECString;
using GraphicsStructures::Morph;
template <> std::vector<ECString>::size_type std::vector<ECString>::size() const;

void __cdecl ApplyFacialHairColor(void *creature, void *model, void *name, void *block);
void __cdecl ApplyTattooTintParameters(AnimBase *model, const ECString *part, TintBlock *tintBlock);

static __forceinline Morph::NodeInfo &FindNode(Morph *morph, const ECString &name)
{
    Morph::NodeMap &nodes = morph->nodes;
    if (!nodes.map.empty())
    {
        Morph::NodeMap::Map::iterator it = nodes.map.find(name);
        if (it != nodes.map.end())
            return it->second;
    }
    return nodes.defaultValue;
}

static __forceinline void ApplyTint(AnimBase *model, ECString &part, TintBlock &tint)
{
    model->AddModelByName(&part, reinterpret_cast<int>(&tint));
}

// FUNCTION: 0x006BD700
void __cdecl CCCreature::ApplyHeadMorph(CAppearance *appearance, AnimBase *model)
{
    typedef Multithreading::SynchSafePointer<Morph> MorphRef;
    MorphRef morph(*static_cast<MorphRef *>(appearance->GetHeadMorph(true)));
    ECBase::ECDynArray<ECString> &names = morph.Get()->tintFileNames;
    TintBlock blocks[12];
    for (unsigned i = 0; i < 12; ++i)
    {
        if (i < names.size() && !names[i].empty())
        {
            ECString name(names[i]);
            name.append(L".tnt");
            reinterpret_cast<TintFile *>(appearance)->Load(&blocks[i], &name);
        }
    }

    TintFile::Merge copySkinColor = reinterpret_cast<TintFile::Merge>(&TintBlock::CopySkinColor);
    copySkinColor(reinterpret_cast<TintFile *>(appearance), &blocks[1], &blocks[0]);
    copySkinColor(reinterpret_cast<TintFile *>(appearance), &blocks[2], &blocks[0]);
    copySkinColor(reinterpret_cast<TintFile *>(appearance), &blocks[3], &blocks[0]);
    blocks[1].Colour(4).Math::VectorUA4f::VectorUA4f(blocks[4].Colour(4));
    blocks[1].Colour(8).Math::VectorUA4f::VectorUA4f(blocks[4].Colour(8));
    blocks[1].Colour(0).y = blocks[4].Colour(0).y;
    blocks[1].Colour(5).Math::VectorUA4f::VectorUA4f(blocks[5].Colour(5));
    blocks[1].Colour(9).Math::VectorUA4f::VectorUA4f(blocks[5].Colour(9));
    blocks[1].Colour(0).z = blocks[5].Colour(0).z;

    {
        ECString name;
        appearance->HeadPartName(&name, 0);
        Morph::NodeInfo &node = FindNode(morph.Get(), name);
        ECBase::ECDynArray<Math::Float4> *values = node.FindVector4ArrayParameter(&s_tintMaskColoursParamName);
        if (values)
        {
            blocks[1].Colour(0).x = (*values)[0].x;
            blocks[1].Colour(0).y = (*values)[0].y;
            blocks[1].Colour(0).z = (*values)[0].z;
        }
        blocks[6].Colour(4).Math::VectorUA4f::VectorUA4f(blocks[7].Colour(4));
        blocks[6].Colour(5).Math::VectorUA4f::VectorUA4f(blocks[8].Colour(5));
        blocks[6].Colour(2).Math::VectorUA4f::VectorUA4f(blocks[9].Colour(2));
    }

    ECString part;
    appearance->HeadPartName(&part, 0);
    ApplyTint(model, part, blocks[1]);
    ApplyFacialHairColor(appearance, model, &part, &blocks[10]);
    ApplyTattooTintParameters(model, &part, &blocks[6]);
    appearance->HeadPartName(&part, 1);
    ApplyTint(model, part, blocks[2]);
    appearance->tintBlock.operator=(&blocks[2]);
    appearance->field0x128 = true;
    appearance->HeadPartName(&part, 2);
    ApplyTint(model, part, blocks[3]);
    ApplyFacialHairColor(appearance, model, &part, &blocks[11]);
    appearance->HeadPartName(&part, 3);
    ApplyTint(model, part, blocks[3]);
    appearance->HeadPartName(&part, 5);
    ApplyTint(model, part, blocks[3]);
    appearance->HeadPartName(&part, 4);
    ApplyTint(model, part, blocks[0]);
    CopyNeckTintToBody(appearance, model, &blocks[0]);
}
