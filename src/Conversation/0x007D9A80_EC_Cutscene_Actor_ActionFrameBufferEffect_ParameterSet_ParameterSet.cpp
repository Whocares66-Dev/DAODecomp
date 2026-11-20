namespace std {
struct wstring {
    int pad[7];
    ~wstring();
};
}

void __cdecl operator_delete(void* p);

struct TreeBase;

struct TreeIter {
    TreeBase* tree;
    void* node;
    TreeIter(TreeBase* t, void* n) : tree(t), node(n) {}
};

struct TreeBase {
    int unk0;
    void* head;
    int size;
    TreeIter FUN_007D52E0(TreeIter first, TreeIter last);
    ~TreeBase() {
        FUN_007D52E0(TreeIter(this, *(void**)head), TreeIter(this, head));
        operator_delete(head);
        head = 0;
        size = 0;
    }
};

namespace EC {
namespace Cutscene {
namespace Actor {
namespace ActionFrameBufferEffect {
class ParameterSet : public TreeBase {
public:
    std::wstring name;
    ~ParameterSet();
};
}
}
}
}

// FUNCTION: 0x007D9A80
EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterSet::~ParameterSet()
{
}
