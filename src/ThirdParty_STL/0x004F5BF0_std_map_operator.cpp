#include <map>
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    void* target;
    unsigned char weak;
    SynchSafePointer(void* p = 0);
    SynchSafePointer(const SynchSafePointer& other);
    void Release();
    ~SynchSafePointer() { Release(); }
};
}
// FUNCTION: 0x004F5BF0 std::map<unsigned int,Multithreading::SynchSafePointer>::operator[]
template class std::map<unsigned int, Multithreading::SynchSafePointer<int> >;
