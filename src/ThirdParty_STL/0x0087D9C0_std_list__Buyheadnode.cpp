void* __cdecl operator_new(unsigned int size);
struct Elem16 { int a, b, c, d; };  // the element: 16 bytes, the node's value
namespace std {
template<class T> struct list {
    static void* _Buyheadnode();
};
}
// Allocates a 0x18-byte head node (next, prev, value) and makes both links point at itself.
// FUNCTION: 0x0087D9C0 std::list<Elem16>::_Buyheadnode
void* std::list<Elem16>::_Buyheadnode() {
    void** p = (void**)operator_new(0x18);
    if (p != 0) p[0] = p;
    if (p + 1 != 0) p[1] = p;
    return p;
}
