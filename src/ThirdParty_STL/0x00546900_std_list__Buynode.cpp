namespace std {
template<class T> class allocator {};
template<class T, class A = allocator<T> > class list {
public:
    static void* _Buynode();
};
}
void* __cdecl operator_new(unsigned int size);
// FUNCTION: 0x00546900 std::list<void*>::_Buynode
template<> void* std::list<void*, std::allocator<void*> >::_Buynode() {
    void* node = operator_new(0x34);
    if (node != 0) *(void**)node = node;
    if ((char*)node + 4 != 0) *(void**)((char*)node + 4) = node;
    return node;
}
