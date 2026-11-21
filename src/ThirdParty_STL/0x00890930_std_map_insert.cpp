// Diagnostic only: InputModes is proven by the sole caller; method ownership is unresolved.
#include <map>
#include <string>
class InputModeGroup {
public:
    InputModeGroup();
    InputModeGroup(const InputModeGroup&);
    ~InputModeGroup();
    char pad0[136];
};
typedef std::pair<const std::wstring, InputModeGroup> GroupValue;
namespace std {
}
class InputModes {
public:
    struct InsertResult { void* tree; void* node; bool second; };
    std::map<std::wstring, InputModeGroup> groups;
    bool insert(const std::wstring&, const InputModeGroup&);
};
// FUNCTION: 0x00890930
bool InputModes::insert(const std::wstring& name, const InputModeGroup& group)
{
    return groups.insert(GroupValue(name, group)).second;
}
