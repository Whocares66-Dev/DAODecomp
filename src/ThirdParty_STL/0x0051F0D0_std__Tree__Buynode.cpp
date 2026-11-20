void* __cdecl operator_new(unsigned int size);
namespace std {
template<class T> struct _Tree {
    void* _Buynode();
};
}
// FUNCTION: 0x0051F0D0 std::_Tree::_Buynode
void* std::_Tree<int>::_Buynode() {
    int* p = (int*)operator_new(0x18);
    if (p != 0) p[0] = 0;
    if (p + 1 != 0) p[1] = 0;
    if (p + 2 != 0) p[2] = 0;
    ((unsigned char*)p)[0x14] = 1;
    ((unsigned char*)p)[0x15] = 0;
    return p;
}
