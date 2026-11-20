#include <map>
namespace Graphics { class MaterialShader; }
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    SynchSafePointer();
    SynchSafePointer(const SynchSafePointer& other) { CopyFrom(other); }
    void CopyFrom(const SynchSafePointer&);
    void* target;
    unsigned char weak;
};
}
// FUNCTION: 0x004F4EC0 std::_Tree::_Buynode
template class std::map<unsigned int, Multithreading::SynchSafePointer<Graphics::MaterialShader> >;


