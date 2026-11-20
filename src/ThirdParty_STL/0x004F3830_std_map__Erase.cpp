#pragma inline_depth(6)
#include <map>
namespace Multithreading {
template<class T> struct SynchSafePointer {
    T* pointer;
    int count;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}
struct Value {
    Multithreading::SynchSafePointer<int> pointer;
};
// FUNCTION: 0x004F3830 std::_Tree::_Erase
template class std::map<int, Value>;
