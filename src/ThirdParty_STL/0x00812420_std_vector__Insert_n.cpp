// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x008122B0 std::_Destroy_range and 0x008122E0 std::_Uninit_fill_n cannot be right as unique callee names: exact VC8 vector header emits member vector<Entry>::_Destroy and vector<Entry>::_Ufill at these calls; 0 bytes differ, score 8 due to two name checks. The existing matched 0x008122E0 file also instantiates vector::_Ufill. Likely identical code folding or address-library naming issue.
#include <vector>
#include "Animation/WeightTween.h"  // verified class header (tools/adopt.py)
namespace Stub { class Guard { public: ~Guard(); int value; }; }
namespace Multithreading { template<class T> class SynchSafePointer { public: int pad[2]; }; }
namespace Animation {
class ModelAnimationTree { public:
 class Entry : public Multithreading::SynchSafePointer<int> {
 public:
  Entry();
  Entry(const Entry& other);
  ~Entry();
  Entry& operator=(const Entry& other);
  WeightTween tween;
  Stub::Guard guard;
  int pad[4];
 };
};
}
// FUNCTION: 0x00812420 std::vector<Animation::ModelAnimationTree::Entry>::_Insert_n
template class std::vector<Animation::ModelAnimationTree::Entry>;

