#include "Animation/ModelAnimationTree.h"
#include "Stub.h"
#include "VC8VectorAccess.h"
#include "ECBase/ECDynArray.h"
#include "Animation/WeightTween.h" // verified class header (tools/adopt.py)
#include <vector>
#include "Graphics/IMemoryFootprint.h" // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
#include "Animation/IModelAnimationTree.h"

using namespace Animation;

template <> std::vector<Animation::ModelAnimationTree::Entry>::~vector();

template <> __declspec(noinline) void std::vector<void*>::_Tidy() throw();

namespace Animation
{
struct BlendTreeNode {
    int pad[8];
};
}

class AnimationTree
{
public:
    bool GetNodeNames(void* outVector);
};

class ModelAnimation
{
public:
    void BindTracks(void* bones, void* outTracks);
};

// From src/Animation/ModelAnimationTree.cpp
// FUNCTION: 0x00813630
float ModelAnimationTree::GetWeightByName(const void* name)
{
    int index = FindNode(name);
    return GetWeight(index);
}

// From src/Animation/0x00813650_Animation_ModelAnimationTree_HasNode.cpp
// FUNCTION: 0x00813650
bool Animation::ModelAnimationTree::HasNode(const void* nameKey)
{
    return FindNode(nameKey) != -1;
}

// From src/Animation/0x00813710_Animation_ModelAnimationTree_GetTreeName.cpp
// FUNCTION: 0x00813710
int Animation::ModelAnimationTree::GetTreeName()
{
    Stub* s = reinterpret_cast<Stub*>(reinterpret_cast<char*>(this) + 8);
    int p = ((int)(s->GetDword_0x0()));
    return *(int*)(p + 0x14);
}

// From src/Animation/0x00813720_Animation_ModelAnimationTree_FindNode.cpp
// FUNCTION: 0x00813720
int Animation::ModelAnimationTree::FindNode(const void* nameKey)
{
    Stub* s = reinterpret_cast<Stub*>(reinterpret_cast<char*>(this) + 8);
    return reinterpret_cast<ModelAnimationTree*>(s->GetDword_0x0())->FindEntryIndex(nameKey);
}

// From src/Animation/0x008137E0_Animation_ModelAnimationTree_SetWeightEased.cpp
// FUNCTION: 0x008137E0
bool ModelAnimationTree::SetWeightEased(void* name, float target, float blend)
{
    int idx = FindNode(name);
    WeightTween* tw = 0;
    if (idx != -1) {
        Entry* e;
        if ((unsigned)idx < entries.size())
            e = VC8VectorFirst(entries) + idx;
        else
            e = (Entry*)&ECBase::ECDynArray<Entry>::s_default;
        if (e)
            tw = &e->tween;
    }
    if (!tw)
        return false;
    tw->SetEased(target, blend);
    return true;
}

// From src/Animation/0x00813860_Animation_ModelAnimationTree_SetWeightCurve.cpp
// FUNCTION: 0x00813860
bool ModelAnimationTree::SetWeightCurve(void* node, void* curve, bool fadeIn)
{
    int idx = FindNode(node);
    Entry* e = idx == -1 ? 0
                         : ((unsigned)idx < entries.size() ? VC8VectorFirst(entries) + idx
                                                           : (Entry*)&ECBase::ECDynArray<Entry>::s_default);
    WeightTween* tw = e ? (WeightTween*)((char*)e + 8) : 0;
    if (!tw)
        return false;
    tw->SetCurve(curve, fadeIn);
    return true;
}

// From src/Animation/0x00813A80_Animation_ModelAnimationTree_SetSpeed.cpp
// FUNCTION: 0x00813A80
bool ModelAnimationTree::SetSpeed(void* name, float speed)
{
    int idx = FindNode(name);
    if (idx != -1) {
        Entry* e;
        if ((unsigned)idx < entries.size()) {
            e = VC8VectorFirst(entries) + idx;
        } else {
            e = (Entry*)&ECBase::ECDynArray<Entry>::s_default;
        }
        if (e != 0) {
            double t = speed * 65535.0;
            e->rate = (float)(t / e->GetClipLength());
            return true;
        }
    }
    return false;
}

// From src/Animation/0x00813C10_Animation_ModelAnimationTree_GetTime.cpp
// FUNCTION: 0x00813C10
float ModelAnimationTree::GetTime(void* name)
{
    float result = 0.0f;
    int idx = FindNode(name);
    if (idx != -1) {
        do {
            Entry* e = (unsigned)idx < entries.size() ? VC8VectorFirst(entries) + idx
                                                      : (Entry*)&ECBase::ECDynArray<Entry>::s_default;
            if (!e)
                break;
            float t = (float)e->GetPlayhead();
            float len = e->GetClipLength();
            result = (t / 65535.0) * len;
        } while (0);
    }
    return result;
}

// From src/Animation/0x00813E60_Animation_ModelAnimationTree_GetClipLength.cpp
// FUNCTION: 0x00813E60
float ModelAnimationTree::GetClipLength(void* node)
{
    float result = -1.0f;
    int idx = FindNode(node);
    if (idx != -1) {
        Entry* e;
        if ((unsigned)idx < entries.size()) {
            e = VC8VectorFirst(entries) + idx;
        } else {
            e = &ECBase::ECDynArray<Entry>::s_default;
        }
        if (e != 0) {
            result = e->GetClipLength();
        }
    }
    return result;
}

// From src/Animation/0x00814530_Animation_ModelAnimationTree_ModelAnimationTree.cpp
// FUNCTION: 0x00814530
ModelAnimationTree::~ModelAnimationTree() { }

// From src/Animation/0x00814FA0_Animation_ModelAnimationTree_AppendCachedRoot.cpp
// FUNCTION: 0x00814FA0
bool Animation::ModelAnimationTree::AppendCachedRoot(std::vector<BlendTreeNode>* normalNodes)
{
    if (weight > 0) {
        normalNodes->push_back(*reinterpret_cast<BlendTreeNode*>(&unk20));
        return true;
    }
    return false;
}

// From src/Animation/0x00813D30_Animation_ModelAnimationTree_GetNodeNames.cpp
// FUNCTION: 0x00813D30
void Animation::ModelAnimationTree::GetNodeNames(void* outVector)
{
    Stub* s = reinterpret_cast<Stub*>(reinterpret_cast<char*>(this) + 8);
    reinterpret_cast<AnimationTree*>(s->GetDword_0x0())->GetNodeNames(outVector);
}

// From src/Animation/0x00813D50_Animation_ModelAnimationTree_BindClip.cpp
// FUNCTION: 0x00813D50
bool Animation::ModelAnimationTree::BindClip(void* clipHandle, void* nodes, void* out)
{
    reinterpret_cast<ModelAnimation*>(reinterpret_cast<Stub*>(clipHandle)->GetDword_0x0())->BindTracks(nodes, out);
    return true;
}
