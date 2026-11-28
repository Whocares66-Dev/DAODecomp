#include "Animation/ModelAnimationTree.h"
#include "GraphicsStructures/Object.h"

using namespace Animation;

// FUNCTION: 0x00811BD0
unsigned short Animation::ModelAnimationTree::Entry::GetPlayhead()
{
    return playhead;
}

// FUNCTION: 0x00811BE0
void ModelAnimationTree::Entry::Advance(double dt, unsigned int flags)
{
    if (rate != 0.0f)
    {
        int step = (int)((double)rate * dt);
        int v = (int)(unsigned short)step + (int)playhead;
        unsigned char nf = (unsigned char)~flags;
        if (nf & 1)
        {
            v = (v + 0x10000) % 0x10000;
        }
        else
        {
            v &= (v <= 0) - 1;
            if (v >= 0xffff)
                v = 0xffff;
        }
        playhead = (unsigned short)v;
    }
}

// FUNCTION: 0x00811C70
void ModelAnimationTree::Entry::RetireIfFinished(void *model, unsigned int flags)
{
    if (alive)
    {
        float zero = 0.0f;
        int keep = ((flags & 1) == 0) || playhead != 0xffff || tween.currentWeight > zero;
        unsigned char keepByte = (unsigned char)keep;
        *(unsigned char *)&alive = keepByte;
        if (!keepByte)
        {
            tween.SetImmediate(0.0f);
            notifyTime = -1.0f;
            ((GraphicsStructures::Object *)model)->ReleaseTrackRow(clipId);
            clipId = 0xffff;
        }
    }
}

// From src/Animation/0x00811E30_Animation_ModelAnimationTree_Entry_Entry.cpp
// FUNCTION: 0x00811E30
ModelAnimationTree::Entry::~Entry()
{
}

// From src/Animation/0x00811F00_Animation_ModelAnimationTree_Entry_Entry.cpp
// FUNCTION: 0x00811F00
ModelAnimationTree::Entry::Entry(const Entry &other) : Multithreading::SynchSafePointer<int>(0)
{
    *this = other;
}

// From src/Animation/0x0054E7E0_Animation_ModelAnimationTree_Entry_Entry.cpp
// FUNCTION: 0x0054E7E0
ModelAnimationTree::Entry::Entry(bool flag, float time) : Multithreading::SynchSafePointer<int>(0)
{
    alive = flag;
    double t = time * 65535.0;
    rate = (float)(t / GetClipLength());
    previousTime = 0;
    playhead = 0;
    clipId = 0xffff;
    eventIndex = -1;
    notifyTime = -1.0f;
}
