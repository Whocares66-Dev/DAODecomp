#include <vector>
namespace Graphics { class MaterialShader; }
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    void* p; void* q;
    void Release();
    ~SynchSafePointer() { Release(); }
    SynchSafePointer& operator=(const SynchSafePointer&);
    bool operator==(const SynchSafePointer& o) const { return p == o.p; }
    bool operator<(const SynchSafePointer& o) const { return p < o.p; }
};
}
// FUNCTION: 0x004FD890 std::vector<Multithreading::SynchSafePointer<Graphics::MaterialShader> >::erase
template class std::vector<Multithreading::SynchSafePointer<Graphics::MaterialShader> >;
