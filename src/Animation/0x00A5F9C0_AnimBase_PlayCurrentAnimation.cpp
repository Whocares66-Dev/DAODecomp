#include "AnimModelLods.h"
#include "Graphics/IAnimatable.h"
#include "GdaTables.h"

// No header yet: the blend curve AnimTbi::FindBlendCurve 0x00A69300 returns (only its start time, +0x18, is read here).
class BlendCurve {
public:
    int pad0[6];
    float start;
};

// FUNCTION: 0x00A5F9C0
void AnimBase::PlayCurrentAnimation(float startOffset, bool startRootMotion)
{
    Math::Vector4f pos;
    Math::Vector4f orient;
    unsigned char ok = 0;
    bool looping = IsAnimationLooping(currentAnimId);
    ECBase::ECString* prevTree = &previousRootTree;
    ECBase::ECString* curTree = &currentRootTree;
    bool idChanged = currentAnimId != previousAnimId;
    bool notEqual = !curTree->EqualsNoCase(prevTree);
    if (looping == true && !idChanged && !notEqual) {
        return;
    }
    if (currentAnimName.size() != 0) {
        ok = PlayAnimationByName(&currentAnimName, &currentRootTree, speed, startOffset, 1.0f, blend);
        if (startRootMotion && ok) {
            AnimClip* node = GetNodeById(currentAnimId);
            rootMotion.Start(node, GetPosition(&pos), GetOrientation(&orient), speed);
        }
    } else {
        PlayAnimationById(currentAnimId, speed, startOffset, 1.0f, blend, &currentRootTree, startRootMotion);
    }
    if (idChanged || notEqual) {
        void* curve = FindBlendCurve(previousAnimId, currentAnimId, prevTree, curTree);
        if (curve != 0) {
            SetBlendCurveById(previousAnimId, curve, false, prevTree);
            SetBlendCurveById(currentAnimId, curve, true, curTree);
            if (notEqual == true) {
                SetBlendCurve(prevTree, curve, false, 0);
                SetBlendCurve(curTree, curve, true, 0);
            }
        } else {
            if (treeNames.Contains(*prevTree)) {
                SetWeightById(previousAnimId, 0.0f, blend, prevTree);
            }
            if (notEqual == true) {
                SetWeight(curTree, 1.0f, blend, 0);
                SetWeight(prevTree, 0.0f, blend, 0);
            }
        }
    }
    if (!looping) {
        BlendCurve* c2 = static_cast<BlendCurve*>(FindBlendCurve(currentAnimId, nextAnimId, 0, 0));
        if (c2 != 0) {
            ECBase::ECString* name = GdaTables::GetAnimName(currentAnimId, &ok);
            if (ok) {
                Graphics::IBaseObject* m = modelLods->currentModel;
                if (m != 0) {
                    Graphics::IAnimatable* part = m->AsAnimatable();
                    if (part != 0) {
                        void* tree = FindTreeNameForClip(name);
                        if (tree != 0) {
                            float start = c2->start;
                            int len = GetNodeLengthById(currentAnimId);
                            float t = (float)len * 0.0010000000474974513 - start;
                            part->SetAnimationNodeNotifyTime(tree, name, t);
                        }
                    }
                }
            }
        }
    }
}
