void* __cdecl operator_new(unsigned int size);
struct Elem68 { int data[17]; };
namespace std {
template<class T> struct list {
    static void* _Buyheadnode() {
        void* p = operator_new(0x4c);
        if (p != 0) *(void**)p = p;
        if ((char*)p + 4 != 0) *(void**)((char*)p + 4) = p;
        return p;
    }
};
}
// FUNCTION: 0x00479A70 std::list<Elem68>::_Buyheadnode
template void* std::list<Elem68>::_Buyheadnode();
