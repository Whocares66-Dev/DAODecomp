#include <list>
#include <string>
namespace std { template<> basic_string<wchar_t>::~basic_string(); }
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    T* target; unsigned char weak;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}
class StringMap { public: ~StringMap(); };
struct Inner { Multithreading::SynchSafePointer<int> first; StringMap second; __forceinline ~Inner() {} };
struct Element { std::wstring first; Inner second; __forceinline ~Element() {} };
template __forceinline std::_List_nod<Element,std::allocator<Element> >::_Node::~_Node();
// FUNCTION: 0x0056CBC0 std::list::clear
template void std::list<Element>::clear();


