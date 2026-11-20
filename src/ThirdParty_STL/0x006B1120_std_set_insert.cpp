struct Tmp12 { int a; int b; int c; };
namespace std {
template<class K> struct less {};
template<class K> struct allocator {};
template<class K, class Less, class Alloc, bool Multi> struct _Tset_traits {};
template<class Traits> struct _Tree {
    Tmp12 FUN_006B0330(const unsigned int* value);
    void insert(const unsigned int* value);
};
template<class Traits> void _Tree<Traits>::insert(const unsigned int* value) {
    FUN_006B0330(value);
}
}
typedef std::_Tree<std::_Tset_traits<unsigned int, std::less<unsigned int>, std::allocator<unsigned int>, false> > S;
// FUNCTION: 0x006B1120 std::_Tree<std::_Tset_traits<unsigned int>>::insert
S* force_insert(S* t, const unsigned int* v) { t->insert(v); return t; }
template struct std::_Tree<std::_Tset_traits<unsigned int, std::less<unsigned int>, std::allocator<unsigned int>, false> >;
