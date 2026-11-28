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
        int keep = ((flags & 1) == 0) || playhead != 0xffff || tween.unk4 > zero;
        unsigned char keepByte = (unsigned char)keep;
        *(unsigned char *)&alive = keepByte;
        if (!keepByte)
        {
            tween.SetImmediate(0.0f);
            unk24 = -1.0f;
            ((GraphicsStructures::Object *)model)->ReleaseTrackRow(clipId);
            clipId = 0xffff;
        }
    }
}
