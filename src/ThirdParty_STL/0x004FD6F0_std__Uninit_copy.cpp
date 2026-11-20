#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>
namespace Graphics { class MaterialShader; }
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    void* target;
    unsigned char weak;
    SynchSafePointer(const SynchSafePointer& other);
    ~SynchSafePointer();
};
}
// FUNCTION: 0x004FD6F0 std::_Uninit_copy<Multithreading::SynchSafePointer<Graphics::MaterialShader>>
void* force_it = (void*)(Multithreading::SynchSafePointer<Graphics::MaterialShader>*(*)(Multithreading::SynchSafePointer<Graphics::MaterialShader>*, Multithreading::SynchSafePointer<Graphics::MaterialShader>*, Multithreading::SynchSafePointer<Graphics::MaterialShader>*, std::allocator<Multithreading::SynchSafePointer<Graphics::MaterialShader> >&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_copy<Multithreading::SynchSafePointer<Graphics::MaterialShader>*, Multithreading::SynchSafePointer<Graphics::MaterialShader>*, std::allocator<Multithreading::SynchSafePointer<Graphics::MaterialShader> > >;
