extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
    template<class T> struct _Tree_iterator { void* owner; void* node; };
    template<class A, class B> struct pair { A first; B second; pair(); };
    template<class T> class set {
    public:
        void* unk0;
        void* unk4;
        _Tree_iterator<T> erase(_Tree_iterator<T> it);
        pair<_Tree_iterator<T>, bool> FUN_00824B30(pair<_Tree_iterator<T>, bool>* p);
    };
}
// Erases the stored iterator when present and reports whether its successor is not the end.
// FUNCTION: 0x00824B30
std::pair<std::_Tree_iterator<int>, bool> std::set<int>::FUN_00824B30(std::pair<std::_Tree_iterator<int>, bool>* p) {
    std::pair<std::_Tree_iterator<int>, bool> result;
    if (p->second) {
        p->second = false;
        result.first = erase(p->first);
        void* end = unk4;
        if (!result.first.owner || result.first.owner != this) _invalid_parameter_noinfo();
        if (result.first.node != end) result.second = true;
    }
    return result;
}
