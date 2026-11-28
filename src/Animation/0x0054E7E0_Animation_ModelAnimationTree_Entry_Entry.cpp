#include "Animation/WeightTween.h" // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
namespace Multithreading
{
}

namespace Animation
{
class EntryWeightTween : public WeightTween
{
  public:
    ~EntryWeightTween();
};

class ModelAnimationTree
{
  public:
    class Entry : public Multithreading::SynchSafePointer<int>
    {
      public:
        Entry(bool flag, float time);
        float GetClipLength();
        EntryWeightTween tween;
        float rate;
        float unk24;
        int unk28;
        unsigned short clipId;
        unsigned short playhead;
        unsigned short unk30;
        bool alive;
    };
};
} // namespace Animation

using namespace Animation;

// FUNCTION: 0x0054E7E0
ModelAnimationTree::Entry::Entry(bool flag, float time) : Multithreading::SynchSafePointer<int>(0)
{
    alive = flag;
    double t = time * 65535.0;
    rate = (float)(t / GetClipLength());
    unk30 = 0;
    playhead = 0;
    clipId = 0xffff;
    unk28 = -1;
    unk24 = -1.0f;
}
