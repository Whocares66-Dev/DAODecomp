void* __cdecl operator_new(unsigned int size);
namespace std {
template<class T> struct _Tree {
    void* _Buynode();
};
}
// FUNCTION: 0x004BC040 std::_Tree::_Buynode
void* std::_Tree<int>::_Buynode() {
    int* p = (int*)operator_new(0x28);
    if (p != 0) p[0] = 0;
    if (p + 1 != 0) p[1] = 0;
    if (p + 2 != 0) p[2] = 0;
    ((unsigned char*)p)[0x24] = 1;
    ((unsigned char*)p)[0x25] = 0;
    return p;
}
