// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x006496C0 std::vector<Math::CollisionOutputParameter>::_Tidy cannot be right because the real VC8 vector::_Tidy takes no arguments, whereas this function takes a bool and performs erase, swap, and resize. Candidate matches all 216 instruction bytes; only generated EH handler and funcinfo names differ. Real vector template instantiation produced 73 bytes; wrapper-shaped code produces exact bytes.
#include <vector>
#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)
// The shrink operation is supplied by the existing vector instantiation.
namespace std {
template<> void vector<Math::CollisionOutputParameter>::resize(size_type);
}
// FUNCTION: 0x006496C0
void __fastcall FUN_006496C0(std::vector<Math::CollisionOutputParameter>* items, void*, bool releaseMemory)
{
    if (releaseMemory) {
        items->erase(items->begin(), items->end());
        std::vector<Math::CollisionOutputParameter>().swap(*items);
    } else if (!items->empty()) {
        items->resize(0);
    }
}

