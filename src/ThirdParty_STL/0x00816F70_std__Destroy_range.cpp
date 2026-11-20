namespace std { struct wstring { int d[7]; ~wstring(); }; }
namespace Animation { namespace AnimationTreeBuilder {
struct Node {
    std::wstring first;
    std::wstring second;
    int pad[4];
    int tail;
    ~Node() {}
};
} }
namespace std {
template<class T> void _Destroy_range(T* first, T* last) {
    for (; first != last; ++first) first->~T();
}
}
// FUNCTION: 0x00816F70 std::_Destroy_range<Animation::AnimationTreeBuilder::Node *>
template void std::_Destroy_range<Animation::AnimationTreeBuilder::Node>(Animation::AnimationTreeBuilder::Node*, Animation::AnimationTreeBuilder::Node*);
