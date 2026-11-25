#include "Alert.h"

// FUNCTION: 0x00627D50
void Alert::SetQuest(const ECBase::ECString& questResRef, const ECBase::ECString& questName, bool questCompleted)
{
    this->questResRef.Set(questResRef);
    this->questName.Set(questName);
    this->questCompleted.Set(questCompleted);
}
