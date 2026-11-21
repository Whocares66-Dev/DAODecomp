#define _HAS_ITERATOR_DEBUGGING 0
#include <list>
#include <algorithm>
namespace ECBase {
class ECString {
public:
    int unk0; void* data4; int unk8, unkC, unk10, unk14; unsigned capacity18;
    bool operator==(const ECString& other);
};
}
namespace ECResMan {
class NameList {
public:
    std::list<ECBase::ECString> items;
    bool Contains(const ECBase::ECString& value);
};
}
// FUNCTION: 0x004E66D0
bool ECResMan::NameList::Contains(const ECBase::ECString& value)
{
    if (items.empty()) return false;
    return std::find(items.begin(), items.end(), value) != items.end();
}
