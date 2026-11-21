#include <vector>
#include <string>
template<class T> class WStringMap { public: int tree[3]; std::wstring name; T value; ~WStringMap(); };
namespace CCModule { struct AreaListEntry { WStringMap<void*> map; }; }
// FUNCTION: 0x00603CA0 std::vector<CCModule::AreaListEntry>::resize
template class std::vector<CCModule::AreaListEntry>;
