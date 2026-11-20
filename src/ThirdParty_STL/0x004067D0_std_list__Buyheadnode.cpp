namespace std {
struct wstring { int data[7]; wstring(const wstring&); ~wstring(); };
template<class A, class B> struct pair {};
template<class T> struct list { int unk0; void* head; int size; static void* _Buyheadnode(); list(); ~list(); };
}
// FUNCTION: 0x004067D0 std::list<std::pair<std::wstring,int>>::list
std::list<std::pair<std::wstring, int> >::list() : head(_Buyheadnode()), size(0) {}
