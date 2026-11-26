#include "AnimModelLods.h"
#include <new>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include "AnimBase.h"
#include "Graphics/IAnimatable.h"
#include "GdaTables.h"

class AnimModel {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78();
    virtual void unk7C();
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual void unk8C();
    virtual void unk90();
    virtual void unk94();
    virtual void unk98();
    virtual void unk9C();
    virtual void unkA0();
    virtual void unkA4();
    virtual void unkA8();
    virtual void unkAC();
    virtual void unkB0();
    virtual void unkB4();
    virtual void unkB8();
    virtual void unkBC();
    virtual void unkC0();
    virtual void unkC4();
    virtual void unkC8();
    virtual void unkCC();
    virtual void unkD0();
    virtual void unkD4();
    virtual void unkD8();
    virtual void unkDC();
    virtual void unkE0();
    virtual void unkE4();
    virtual void unkE8();
    virtual void unkEC();
    virtual void unkF0();
    virtual void unkF4();
    virtual void unkF8();
    virtual void unkFC();
    virtual void unk100();
    virtual void unk104();
    virtual void unk108();
    virtual void unk10C();
    virtual void unk110();
    virtual void unk114();
    virtual void SetColor(void* vec4);
};

// No header yet: the blend curve AnimTbi::FindBlendCurve 0x00A69300 returns (only its start time, +0x18, is read here).
class BlendCurve {
public:
    int pad0[6];
    float start;
};

// From src/Animation/0x00A5D7A0_AnimBase_SetColor.cpp
// FUNCTION: 0x00A5D7A0
void AnimBase::SetColor(void* vec4)
{
    if (Math::VectorUA4f::NotEquals4(static_cast<float*>(vec4), &color.x)) {
        color.Math::VectorUA4f::VectorUA4f(vec4);
        AnimModel* model = (AnimModel *)(modelLods->currentModel);
        if (model != 0) {
            model->SetColor(vec4);
        }
    }
}

// From src/Animation/0x00A5F9C0_AnimBase_PlayCurrentAnimation.cpp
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
