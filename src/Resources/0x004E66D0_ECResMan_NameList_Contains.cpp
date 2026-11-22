#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#define _HAS_ITERATOR_DEBUGGING 0
#include <list>
#include <algorithm>
namespace ECBase {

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
