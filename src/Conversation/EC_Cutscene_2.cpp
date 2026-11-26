#include "EC/Cutscene/Actor.h"
#include "AnimBase.h"
#include <vector>
#include <algorithm>
#include "CutscenePlayer.h"
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)

namespace Stub {
void NoOp(int x);  // 0x005BDCF0
}

namespace EC { namespace Cutscene {
template<class T> int __fastcall VectorContains(std::vector<T>* v, void*, const T* value);
template<> int __fastcall VectorContains<float>(std::vector<float>* v, void*, const float* value);
} }

namespace GraphicsStructures {
class ILight {
public:
    virtual void vf00();
    virtual void MarkPriority();
};
}


class CClientExoApp;
extern CClientExoApp* g_clientExoApp;



class CCreature {
public:
    virtual ~CCreature();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
};

struct LightList {
    int unk0;
    GraphicsStructures::ILight** begin;
    GraphicsStructures::ILight** end;
};

namespace EC {
}

// From src/Conversation/0x007CD160_EC_Cutscene_Actor_ForceModelLevel.cpp
// FUNCTION: 0x007CD160
void EC::Cutscene::Actor::ForceModelLevel(AnimBase* modelHolder)
{
    if (modelHolder != 0) {
        Stub::NoOp(9);
        modelHolder->SetUnavailableLevels(~(1u << lod) & 0xf);
        modelHolder->LodLevelFromBand(lod, 0);
        Stub::NoOp(9);
    }
}

// From src/Conversation/0x007D3830_EC_Cutscene_VectorContains.cpp
// FUNCTION: 0x007D3830
template<> int __fastcall EC::Cutscene::VectorContains<float>(std::vector<float>* v, void*, const float* value)
{
    return std::find(v->begin(), v->end(), *value) != v->end();
}

// From src/Conversation/0x007DE970_EC_Cutscene_Actor_SetModel.cpp
// FUNCTION: 0x007DE970
void EC::Cutscene::Actor::SetModel(Graphics::IBaseObject* newModel, bool borrowed)
{
    if (model != 0 && !modelNotOwned) {
        Graphics::ISceneInstance* s = player->scene;
        if (s != 0) {
            s->RemoveObject(model, false);
        }
        if (model != 0) {
            delete model;
            model = 0;
        }
    }
    if (mappedCreatureId != 0xffffffff && !modelNotOwned && g_clientExoApp != 0) {
        CCreature* mc = (CCreature*)GetMappedCreature();
        if (mc != 0) {
            mc->vf108();
            delete mc;
        }
    }
    if (assembledEntity != 0 && !modelNotOwned) {
        assembledEntity->RemoveFromScene();
        if (assembledEntity != 0) {
            delete assembledEntity;
            assembledEntity = 0;
        }
    }
    model = newModel;
    modelNotOwned = borrowed;
    AddAnimationTree(&player->blendtree[0]);
    ECBase::ECDynArray<GraphicsStructures::ILight*>* lv = (ECBase::ECDynArray<GraphicsStructures::ILight*>*)GetModelComponents();
    if (lv != 0) {
        unsigned i;
        unsigned count = lv->size();
        i = 0;
        if (i < count) do {
            (*lv)[i]->MarkPriority();
            ++i;
        } while (i < count);
    }
}
