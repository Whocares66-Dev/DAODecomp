#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
class PartyTactics : public SmartData::SmartObject {
public:
    static PartyTactics* Of(int id);
    void* GetEntryAt(int index);
    static void* EntryOf(int id, int index);
};

// FUNCTION: 0x007ADCF0
void* PartyTactics::EntryOf(int id, int index)
{
    void* result = 0;
    PartyTactics* self = Of(id);
    if (self != 0) {
        result = self->GetEntryAt(index);
    }
    return result;
}
