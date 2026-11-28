#include "ECBase/ECString.h"

struct CreaturePoolEntry
{
    ECBase::ECString name;
};
class CreaturePoolRef
{
  public:
    CreaturePoolEntry *entry;
    ECBase::ECString GetName();
};
// FUNCTION: 0x0069E280
ECBase::ECString CreaturePoolRef::GetName()
{
    ECBase::ECString result;

    if (entry)
        result = entry->name;
    return result;
}
