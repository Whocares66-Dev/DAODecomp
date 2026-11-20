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
    SynchSafePointer(const SynchSafePointer<T>&);
    ~SynchSafePointer();
    void* target; unsigned char weak; char pad[3];
};
}
// FUNCTION: 0x00A6CD80 std::_Uninit_fill_n<Multithreading::SynchSafePointer<Graphics::MaterialShader>*>
void* g0=(void*)(void(*)(Multithreading::SynchSafePointer<Graphics::MaterialShader>*,unsigned int,const Multithreading::SynchSafePointer<Graphics::MaterialShader>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Multithreading::SynchSafePointer<Graphics::MaterialShader>*,unsigned int,Multithreading::SynchSafePointer<Graphics::MaterialShader>>;
void* g1=(void*)(void(*)(Multithreading::SynchSafePointer<Graphics::MaterialShader>*,unsigned int,const Multithreading::SynchSafePointer<Graphics::MaterialShader>&,std::allocator<Multithreading::SynchSafePointer<Graphics::MaterialShader>>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Multithreading::SynchSafePointer<Graphics::MaterialShader>*,unsigned int,Multithreading::SynchSafePointer<Graphics::MaterialShader>,std::allocator<Multithreading::SynchSafePointer<Graphics::MaterialShader>>>;
