#include <map>
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    SynchSafePointer();
    SynchSafePointer(const SynchSafePointer& other) { CopyFrom(other); }
    void CopyFrom(const SynchSafePointer&);
    T* target;
    unsigned char weak;
};
}
class RefHandle;
// FUNCTION: 0x007BC830 std::_Tree::_Buynode
template class std::map<unsigned, Multithreading::SynchSafePointer<RefHandle> >;
