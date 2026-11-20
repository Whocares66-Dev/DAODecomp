#include <string>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string(); }
#include <map>
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    void* target;
    unsigned char weak;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}
class RefHandle {
public:
    Multithreading::SynchSafePointer<int> pointer;
};
// FUNCTION: 0x0080E970 std::_Tree::_Erase
template class std::map<std::wstring, RefHandle>;
