#include <vector>
namespace Graphics { class MaterialShader; }
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    T* target;
    unsigned char weak;
    void Release();
    ~SynchSafePointer() { Release(); }
    SynchSafePointer& operator=(const SynchSafePointer&);
    bool operator==(const SynchSafePointer& o) const { return target == o.target; }
    bool operator<(const SynchSafePointer& o) const { return target < o.target; }
};
}
// FUNCTION: 0x004FDDA0 std::vector<Multithreading::SynchSafePointer<Graphics::MaterialShader> >::resize
template class std::vector<Multithreading::SynchSafePointer<Graphics::MaterialShader> >;
