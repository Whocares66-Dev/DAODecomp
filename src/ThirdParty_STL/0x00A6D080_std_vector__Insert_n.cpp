#include <vector>
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    T* target;
    unsigned char weak;
    SynchSafePointer();
    SynchSafePointer(const SynchSafePointer& other) { CopyFrom(other); }
    ~SynchSafePointer() { Release(); }
    void CopyFrom(const SynchSafePointer&);
    void Release();
    SynchSafePointer& operator=(const SynchSafePointer&);
    bool operator==(const SynchSafePointer& o) const { return target == o.target; }
    bool operator<(const SynchSafePointer& o) const { return target < o.target; }
};
}
typedef Multithreading::SynchSafePointer<int> Elem;
// FUNCTION: 0x00A6D080 std::vector<Multithreading::SynchSafePointer<int>>::_Insert_n
template class std::vector<Elem>;
