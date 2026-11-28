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
        ~Entry();
        Stub::Guard guard;
    };
};
} // namespace Animation

using namespace Animation;

// FUNCTION: 0x00811E30
ModelAnimationTree::Entry::~Entry()
{
}
