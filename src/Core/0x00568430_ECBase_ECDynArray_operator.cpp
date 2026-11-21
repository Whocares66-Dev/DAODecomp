#include <vector>
namespace Multithreading {
template<class T> struct SynchSafePointer {
    T* pointer;
    int count;
    void Release();
    ~SynchSafePointer() { Release(); }
    bool operator==(const SynchSafePointer& other) const { return pointer == other.pointer; }
    bool operator<(const SynchSafePointer& other) const { return pointer < other.pointer; }
};
}
// FUNCTION: 0x00568430 std::vector<Multithreading::SynchSafePointer<int> >::operator=
template class std::vector<Multithreading::SynchSafePointer<int> >;
