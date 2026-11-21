#include <map>
#include <string>
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    void* target;
    unsigned char weak;
    SynchSafePointer(void* object = 0);
    SynchSafePointer(const SynchSafePointer&);
    void Release();
    ~SynchSafePointer() { Release(); }
};
}
// FUNCTION: 0x00810A60 std::map<std::basic_string<wchar_t>,Multithreading::SynchSafePointer<int>>::operator[]
template class std::map<std::wstring, Multithreading::SynchSafePointer<int> >;
