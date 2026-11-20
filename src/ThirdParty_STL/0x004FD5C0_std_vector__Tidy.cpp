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

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    void* target;
    unsigned char weak;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}
namespace Graphics { class MaterialShader; }
// FUNCTION: 0x004FD5C0 std::vector<Multithreading::SynchSafePointer<Graphics::MaterialShader>>::_Tidy
template class std::vector<Multithreading::SynchSafePointer<Graphics::MaterialShader> >;
