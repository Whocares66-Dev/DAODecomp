#include <string>
#include <utility>
namespace std { template<class T> struct list { static void* _Buyheadnode(); }; }
void* __cdecl operator_new(unsigned int);
// FUNCTION: 0x00479850 std::list<std::pair<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >,std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > > >::_Buyheadnode
void* std::list<std::pair<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >,std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > > >::_Buyheadnode() {
    void* p = operator_new(0x40);
    if (p) *(void**)p = p;
    if ((char*)p + 4) *(void**)((char*)p + 4) = p;
    return p;
}
