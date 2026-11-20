#include <vector>

namespace Graphics { class MaterialShader; }
namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    T* target;
    unsigned char weak;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

// FUNCTION: 0x004FD590 std::vector<Multithreading::SynchSafePointer<Graphics::MaterialShader>>::_Destroy
template class std::vector<Multithreading::SynchSafePointer<Graphics::MaterialShader> >;
