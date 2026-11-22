#include <memory>
#include "Animation/WeightTween.h"  // verified class header (tools/adopt.py)
namespace Stub { class Guard { public: ~Guard(); int value; }; }
namespace Multithreading { template<class T> class SynchSafePointer { public: int pad[2]; }; }
namespace Animation {

class ModelAnimationTree { public:
 class Entry : public Multithreading::SynchSafePointer<int> {
 public:
  Entry(const Entry& other);
  ~Entry();
  Entry& operator=(const Entry& other);
  WeightTween tween;
  Stub::Guard guard;
  int pad[4];
 };
};
}
// FUNCTION: 0x00812140 std::_Uninit_copy<Animation::ModelAnimationTree::Entry *,Animation::ModelAnimationTree::Entry *,std::allocator<Animation::ModelAnimationTree::Entry> >
template Animation::ModelAnimationTree::Entry* std::_Uninit_copy(Animation::ModelAnimationTree::Entry*, Animation::ModelAnimationTree::Entry*, Animation::ModelAnimationTree::Entry*, std::allocator<Animation::ModelAnimationTree::Entry>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);


