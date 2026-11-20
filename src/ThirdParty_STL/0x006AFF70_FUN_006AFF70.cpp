extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct set;
template<class T> struct _Tree_iterator { void* container; void* node; };
template<class A, class B> struct pair { A first; B second; pair(); };
template<class T> struct set {
    int unk0; void* unk4;
    _Tree_iterator<T> erase(_Tree_iterator<T>);
    pair<_Tree_iterator<T>,bool> FUN_006AFF70(pair<_Tree_iterator<T>,bool>*);
};
}
// Erases the indicated iterator when its flag is set and reports whether a successor exists.
// FUNCTION: 0x006AFF70
std::pair<std::_Tree_iterator<int>,bool> std::set<int>::FUN_006AFF70(std::pair<std::_Tree_iterator<int>,bool>* p) {
    std::pair<std::_Tree_iterator<int>,bool> result;
    if (p->second) {
        p->second = false;
        result.first = erase(p->first);
        void* endNode = unk4;
        if (!result.first.container || result.first.container != this) _invalid_parameter_noinfo();
        if (result.first.node != endNode) result.second = true;
    }
    return result;
}


