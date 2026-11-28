#include "CRules.h"                          // verified class header (tools/adopt.py)
#include "Physics/ISimulatable.h"            // verified class header (tools/adopt.py)
#include "Graphics/IRenderable.h"            // verified class header (tools/adopt.py)
#include "Graphics/IAnimatable.h"            // verified class header (tools/adopt.py)
#include "FacialAnimation/IFaceAnimatable.h" // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
#define throw(...)
#define __forceinline __declspec(noinline)
#pragma inline_depth(0)
#include "ECBase/ECString.h"
#include <vector>
#pragma inline_depth(255)
#undef __forceinline
#undef throw
#include "ECBase/ECDynArray.h"

extern CRules *g_rules;
namespace Graphics
{
class IRenderableNode
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9c(unsigned);
    int pad[8];
    unsigned flags;
    void SyncUmbraProperties(unsigned);
};
} // namespace Graphics
namespace Graphics
{
class IBaseObject;
}
class CCObject
{
  public:
    Graphics::IBaseObject *GetModelObject();
};
class CCVisualEffect : public CCObject
{
  public:
    int pad[0x113];
    unsigned unk44c;
};
namespace GraphicsStructures
{
class Object;
class ObjectNodeEmitter;
} // namespace GraphicsStructures
class VfxManager
{
  public:
    static VfxManager *Get();
    void CollectEffectsOfObject(int, ECBase::ECDynArray<CCVisualEffect *> *);
    void DuplicateAttachedEffects(GraphicsStructures::Object *, GraphicsStructures::Object *, int,
                                  ECBase::ECDynArray<unsigned> *);
};
namespace Graphics
{
class IBaseObject
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual int vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void SetFlagBits(unsigned);
};
} // namespace Graphics
namespace Graphics
{
}
namespace Physics
{
}
namespace FacialAnimation
{
}
namespace GraphicsStructures
{
class Object : public Graphics::IAnimatable,
               public Graphics::IRenderable,
               public Graphics::IBaseObject,
               public Physics::ISimulatable,
               public FacialAnimation::IFaceAnimatable
{
  public:
    int pad14[(0xa0 - 0x14) / 4];
    ECBase::ECDynArray<ObjectNodeEmitter *> emitters;
};
} // namespace GraphicsStructures
namespace GraphicsStructures
{
class ObjectNodeEmitter
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual Graphics::IRenderableNode *vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88(int, float);
    int pad[0x104];
    int unk414;
};

} // namespace GraphicsStructures
__forceinline GraphicsStructures::Object *GetEffectObject(CCVisualEffect *fx)
{
    Graphics::IBaseObject *model = fx->GetModelObject();
    return static_cast<GraphicsStructures::Object *>(model);
}
namespace SmartData
{
class Attribute
{
  public:
    int Get();
};
} // namespace SmartData
#include "CAppearance.h"

class CCCreature
{
  public:
    int unk0;
    SmartData::Attribute attr;
    int pad8[0x1ea];
    CAppearance *appearance;
};
namespace GUI
{
void CopyEquipmentToPaperCreature(GraphicsStructures::Object *, GraphicsStructures::Object *, CCCreature *);
}
template <> void std::vector<CCVisualEffect *>::resize(unsigned int);

// FUNCTION: 0x007B8950
void GUI::CopyEquipmentToPaperCreature(GraphicsStructures::Object *src, GraphicsStructures::Object *prev,
                                       CCCreature *creature)
{
    if (src && prev && creature)
    {
        ECBase::ECDynArray<CCVisualEffect *> effects(0);
        VfxManager::Get()->CollectEffectsOfObject(src->vf3c(), &effects);
        if (effects.size() > 0)
        {
            C2DASource *table = g_rules->gdaStore->FindTable(8);
            if (table)
            {
                ECBase::ECDynArray<unsigned> ids(0);
                unsigned hash = ECBase::ECString(L"ShowInPaperdoll").ToLowerAscii().Crc32();
                for (unsigned i = 0; i < effects.size(); ++i)
                {
                    unsigned char flag;
                    unsigned rowId = effects[i]->unk44c;
                    if (table->GetBoolByRowId(rowId, hash, &flag) && flag)
                    {
                        CCVisualEffect *fx = *static_cast<CCVisualEffect **>(effects.At(i));
                        unsigned id = fx->unk44c;
                        ids.push_back(id);
                    }
                }
                if (creature->appearance->appearanceType == 0x1c)
                {
                    ids.push_back(10);
                }
                if (ids.size() > 0)
                {
                    int obj = creature->attr.Get();
                    VfxManager::Get()->DuplicateAttachedEffects(src, prev, obj, &ids);
                    effects.resize(0);
                    VfxManager::Get()->CollectEffectsOfObject(prev->vf3c(), &effects);
                    for (unsigned i = 0; i < effects.size(); ++i)
                    {
                        if (effects[i]->GetModelObject())
                        {
                            CCVisualEffect **p = i < effects.size() ? effects.RawFirst() + i
                                                                    : &ECBase::ECDynArray<CCVisualEffect *>::s_default;
                            Graphics::IBaseObject *model = (*p)->GetModelObject();
                            model->SetFlagBits(0x3020);
                            for (unsigned j = 0;; ++j)
                            {
                                p = i < effects.size() ? &effects.ElementAt(i)
                                                       : &ECBase::ECDynArray<CCVisualEffect *>::s_default;
                                if (j >= GetEffectObject(*p)->emitters.size())
                                    break;
                                p = i < effects.size() ? effects.RawFirst() + i
                                                       : &ECBase::ECDynArray<CCVisualEffect *>::s_default;
                                GraphicsStructures::ObjectNodeEmitter *emitter = GetEffectObject(*p)->emitters[j];
                                if (emitter->unk414 == 1)
                                {
                                    if (emitter->vf2c())
                                    {
                                        Graphics::IRenderableNode *node = emitter->vf2c();
                                        unsigned flags = node->flags;
                                        node->flags = flags | 0x200;
                                        if (node->flags != flags)
                                            node->SyncUmbraProperties(flags);
                                    }
                                }
                                else
                                    emitter->vf88(1, 2.0f);
                            }
                        }
                    }
                }
            }
        }
    }
}
