#include "CCObject.h"
#include "CCCreature.h"
#include "ECBase/ECString.h"

// FUNCTION: 0x00696590
void CCObject::SetTag(void* tag)
{
    CCCreature* creature = GetCreature();
    bool isPlayer = ((ECBase::ECString*)tag)->operator==(L"player");
    if (!isPlayer || (creature != 0 && creature->charType == 1)) {
        tagText = *(ECBase::ECString*)tag;
    }
}
