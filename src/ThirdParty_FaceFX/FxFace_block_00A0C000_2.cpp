#include <new>
#include "OC3Ent/Face/FxActorInstance.h"
#include "OC3Ent/Face/FxActor.h"
#include "OC3Ent/Face/FxAnim.h"
#include "OC3Ent/Face/FxCompiledFaceGraph.h"

using namespace OC3Ent::Face;

static __forceinline bool EqualNames(FxName &name, const FxName &other)
{
    if (name.entry)
        return *name.entry == *other.entry;
    name.entry = FxName::NullName.entry;
    return *name.entry == *other.entry;
}

// From
// src/ThirdParty_FaceFX/0x00A0C370_OC3Ent_Face_FxActorInstance_PlayAnimAt.cpp
// FUNCTION: 0x00A0C370
void FxActorInstance::PlayAnimAt(const FxName &group, const FxName &animation, float time)
{
    PlayAnim(group, animation, false);
    SetChannelTiming(6, 0, 0, -1, 0, 0);
    if (playback.anim)
    {
        FxMasterBoneList *nodes = &actor->bones;
        unsigned i;
        unsigned count = nodes->bones.count;
        for (i = 0; i < count; i++)
            nodes->bones.data[i].weight = nodes->bones.data[i].defaultWeight;
        unsigned pairs = playback.anim->values.count;
        for (i = 0; i < pairs; i++)
        {
            FxAnim::NamedValue &pair = playback.anim->values.data[i];
            float value = pair.value;
            unsigned n = nodes->bones.count;
            unsigned j;
            for (j = 0; j < n; j++)
            {
                FxName &name = nodes->bones.data[j].bone.name;
                bool equal = EqualNames(name, pair.name);
                if (equal)
                {
                    if (j != 0xffffffff)
                        nodes->bones.data[j].weight = value;
                    break;
                }
            }
        }
        FxCompiledFaceGraph *graph = &actor->compiled;
        unsigned curves = playback.anim->curves.count;
        for (i = 0; i < curves; i++)
        {
            FxAnimCurve *curve = &playback.anim->curves.data[i];
            int index = graph->FindNodeIndex(curve->name);
            if (index != -1)
            {
                FxCompiledFaceGraphNode *node = &graph->nodes.data[index];
                node->trackValue = curve->EvaluateAt(time);
            }
        }
        graph->Update(time, &channels, &isNoWorkFrame);
    }
    playback.group = FxName::NullName;
    playback.animation = FxName::NullName;
    playback.startTime = -2147483648.0;
    playback.position = -2147483648.0f;
    playback.anim = 0;
    playback.started = false;
    playback.startOffset = -2147483648.0f;
    playback.ignoreNegativeTime = false;
    playback.state = 2;
}
