#include <vector>
#include <string>
#include <algorithm>

class StringList {
public:
    std::vector<std::wstring> items;
    bool Contains(const std::wstring& str);
};

// FUNCTION: 0x004C5B30
bool StringList::Contains(const std::wstring& str)
{
    return std::find(items.begin(), items.end(), str) != items.end();
}
