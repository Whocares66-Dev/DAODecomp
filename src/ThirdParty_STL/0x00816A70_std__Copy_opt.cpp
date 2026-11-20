#include <string>
#include <algorithm>
#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <memory>
#include <utility>
#include <hash_map>
template<> std::wstring& std::wstring::operator=(const std::wstring&);
namespace Animation { namespace AnimationTreeBuilder {
struct Node {
    std::wstring name;
    std::wstring value;
    float unk38;
    int unk3C, unk40, unk44, unk48;
    Node& operator=(const Node& other) {
        name = other.name; value = other.value; unk38 = other.unk38;
        unk3C = other.unk3C; unk40 = other.unk40; unk44 = other.unk44; unk48 = other.unk48;
        return *this;
    }
};
}}
// FUNCTION: 0x00816A70 std::_Copy_opt<Animation::AnimationTreeBuilder::Node *,Animation::AnimationTreeBuilder::Node *>
template Animation::AnimationTreeBuilder::Node* std::_Copy_opt<Animation::AnimationTreeBuilder::Node*, Animation::AnimationTreeBuilder::Node*>(Animation::AnimationTreeBuilder::Node*, Animation::AnimationTreeBuilder::Node*, Animation::AnimationTreeBuilder::Node*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
