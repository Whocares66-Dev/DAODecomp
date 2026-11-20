#include <vector>
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    T* a; T* b;
    void Release();
    ~SynchSafePointer() { Release(); }
    SynchSafePointer& operator=(const SynchSafePointer&);
    bool operator==(const SynchSafePointer& o) const { return a == o.a; }
    bool operator<(const SynchSafePointer& o) const { return a < o.a; }
};
}
// FUNCTION: 0x0057A680 std::vector<Multithreading::SynchSafePointer<int> >::erase
template class std::vector<Multithreading::SynchSafePointer<int> >;
