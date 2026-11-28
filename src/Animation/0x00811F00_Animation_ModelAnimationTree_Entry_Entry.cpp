#include "Animation/WeightTween.h" // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
namespace Stub
{
class Guard
{
  public:
    ~Guard();
};
} // namespace Stub

namespace Multithreading
{
}

namespace Animation
{

class ModelAnimationTree
{
  public:
    class Entry : public Multithreading::SynchSafePointer<int>
    {
      public:
        Entry(const Entry &other);
        ~Entry();
        Entry &operator=(const Entry &other);
        WeightTween tween;
        Stub::Guard guard;
    };
};
} // namespace Animation

using namespace Animation;

// FUNCTION: 0x00811F00
ModelAnimationTree::Entry::Entry(const Entry &other) : Multithreading::SynchSafePointer<int>(0)
{
    *this = other;
}
