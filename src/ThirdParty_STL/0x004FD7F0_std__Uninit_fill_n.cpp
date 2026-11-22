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
// The verified header's fixed-layout vector is distinct from the STL template.
#define vector SynchSafePointerListVector
#include "Multithreading/SynchSafePointerListBase.h"
#undef vector
namespace Graphics { class MaterialShader; }
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    void CopyFrom(const SynchSafePointer<T>& other);
    void* target;
    unsigned char weak;
    SynchSafePointer(const SynchSafePointer<T>& other) { CopyFrom(other); }
    ~SynchSafePointer();
};
}
// FUNCTION: 0x004FD7F0 std::_Uninit_fill_n<Multithreading::SynchSafePointer<Graphics::MaterialShader>*>
void* g_0 = (void*)(void(*)(Multithreading::SynchSafePointer<Graphics::MaterialShader>*,unsigned int,const Multithreading::SynchSafePointer<Graphics::MaterialShader>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Multithreading::SynchSafePointer<Graphics::MaterialShader>*,unsigned int,Multithreading::SynchSafePointer<Graphics::MaterialShader>>;


