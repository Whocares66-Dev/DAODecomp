#include <vector>
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    void Release();
    ~SynchSafePointer() { Release(); }
    int unk0;
    int unk4;
};
}
// FUNCTION: 0x00A6D320 std::vector<Multithreading::SynchSafePointer<int> >::resize
template class std::vector<Multithreading::SynchSafePointer<int> >;
