#include <vector>
namespace Multithreading {
template<class T> struct SynchSafePointer {
    T* pointer;
    int count;
    int padding[2];
    void Release();
    ~SynchSafePointer() { Release(); }
    bool operator==(const SynchSafePointer& other) const { return pointer == other.pointer; }
    bool operator<(const SynchSafePointer& other) const { return pointer < other.pointer; }
};
}
// FUNCTION: 0x007AEB20 std::vector<Multithreading::SynchSafePointer<int> >::_Destroy
template class std::vector<Multithreading::SynchSafePointer<int> >;
