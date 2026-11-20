void* __cdecl operator_new(unsigned int size);
namespace std {
template<class T> struct _Tree {
    void* _Buyheadnode();
};
}
// FUNCTION: 0x005FE920 std::_Tree::_Buyheadnode
void* std::_Tree<int>::_Buyheadnode() {
    int* p = (int*)operator_new(0x30);
    if (p != 0) p[0] = 0;
    if (p + 1 != 0) p[1] = 0;
    if (p + 2 != 0) p[2] = 0;
    ((unsigned char*)p)[0x2c] = 1;
    ((unsigned char*)p)[0x2d] = 0;
    return p;
}
