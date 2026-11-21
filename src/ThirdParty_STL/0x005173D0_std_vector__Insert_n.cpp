#include <vector>
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    void* target;
    unsigned char weak;
    SynchSafePointer();
    SynchSafePointer(const SynchSafePointer&);
    ~SynchSafePointer();
    SynchSafePointer& operator=(const SynchSafePointer&);
};
}
// FUNCTION: 0x005173D0 std::vector<Multithreading::SynchSafePointer<int> >::_Insert_n
template class std::vector<Multithreading::SynchSafePointer<int> >;

