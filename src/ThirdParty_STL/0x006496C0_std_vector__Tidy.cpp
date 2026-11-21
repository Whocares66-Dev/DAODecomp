// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x006496C0 std::vector<Math::CollisionOutputParameter>::_Tidy cannot be right because the real VC8 vector::_Tidy takes no arguments, whereas this function takes a bool and performs erase, swap, and resize. Candidate matches all 216 instruction bytes; only generated EH handler and funcinfo names differ. Real vector template instantiation produced 73 bytes; wrapper-shaped code produces exact bytes.
#include <vector>
namespace Math {
class CollisionOutputParameter {
public:
    CollisionOutputParameter() { f1(data); f2(data); f3(data); f4(data); f5(data); f6(data); f7(data); f8(data); }
    static void f1(int*); static void f2(int*); static void f3(int*); static void f4(int*);
    static void f5(int*); static void f6(int*); static void f7(int*); static void f8(int*);
    virtual ~CollisionOutputParameter() {}
    int data[15];
};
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

