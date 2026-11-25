#include "Alert.h"

// FUNCTION: 0x00627DD0
Alert::Alert()
    : type(0u), objectId((unsigned)-1), portrait(ECBase::ECString()), questResRef(ECBase::ECString()),
      questName(ECBase::ECString()), questCompleted(false), customText(ECBase::ECString()), customIcon(ECBase::ECString()),
      isNew(true), integerArg(0), wasUber(false)
{
    AddNamedMember(L"Type", &type);
    AddNamedMember(L"ObjectID", &objectId);
    AddNamedMember(L"Portrait", &portrait);
    AddNamedMember(L"QuestResRef", &questResRef);
    AddNamedMember(L"QuestName", &questName);
    AddNamedMember(L"QuestCompleted", &questCompleted);
    AddNamedMember(L"CustomText", &customText);
    AddNamedMember(L"CustomIcon", &customIcon);
    AddNamedMember(L"New", &isNew);
    AddNamedMember(L"IntegerArg", &integerArg);
    AddNamedMember(L"WasUber", &wasUber);
}
