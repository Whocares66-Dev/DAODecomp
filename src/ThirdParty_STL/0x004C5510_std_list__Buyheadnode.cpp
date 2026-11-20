void* __cdecl operator_new(unsigned int size);
namespace std {
template<class T> struct list {
 static void* _Buyheadnode() {
   int* p = (int*)operator_new(0x28);
   if (p != 0) p[0] = (int)p;
   if ((int*)((char*)p + 4) != 0) p[1] = (int)p;
   return p;
 }
};
}
struct Elem32 { int data[8]; };
// FUNCTION: 0x004C5510 std::list<Elem32>::_Buyheadnode
template void* std::list<Elem32>::_Buyheadnode();
