// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes differ. NAME: 0x00817050 std::_Uninit_fill_n<Animation::AnimationTreeBuilder::Node *,unsigned int,Animation::AnimationTreeBuilder::Node> cannot be right because VC8 vector::_Insert_n calls its member std::vector<Animation::AnimationTreeBuilder::Node>::_Ufill at this address; the existing matched file 0x00817050 instantiates that member. Specializing std::_Destroy_range restored exact bytes.
#include <string>
namespace Animation { class AnimationTreeBuilder { public: struct Node {
    std::wstring name, text;
    float unk38;
    int unk3C, unk40, unk44, unk48;
    Node(); Node(const Node&); ~Node();
}; }; }
namespace std {
template<> void _Destroy_range(Animation::AnimationTreeBuilder::Node*, Animation::AnimationTreeBuilder::Node*, allocator<Animation::AnimationTreeBuilder::Node>&, _Nonscalar_ptr_iterator_tag);
}
#include <vector>
// Inserts copies of a node into the vector.
// FUNCTION: 0x008173E0 std::vector<Animation::AnimationTreeBuilder::Node>::_Insert_n
template class std::vector<Animation::AnimationTreeBuilder::Node>;
