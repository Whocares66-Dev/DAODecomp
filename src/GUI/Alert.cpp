// The original translation unit of the object 0x00627D50..0x00628500 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include <Alert.h>

// From src/GUI/0x00627D50_Alert_SetQuest.cpp
// FUNCTION: 0x00627D50
void Alert::SetQuest(const ECBase::ECString &questResRef, const ECBase::ECString &questName, bool questCompleted)
{
    this->questResRef.Set(questResRef);
    this->questName.Set(questName);
    this->questCompleted.Set(questCompleted);
}

// From src/GUI/0x00627DD0_Alert_Alert.cpp
// FUNCTION: 0x00627DD0
Alert::Alert()
    : type(0u), objectId((unsigned)-1), portrait(ECBase::ECString()), questResRef(ECBase::ECString()),
      questName(ECBase::ECString()), questCompleted(false), customText(ECBase::ECString()),
      customIcon(ECBase::ECString()), isNew(true), integerArg(0), wasUber(false)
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

// From src/GUI/0x00628400_Alert_Alert.cpp
// FUNCTION: 0x00628400 Alert::~Alert
void EmitAlertDestructor(Alert *object)
{
    object->Alert::~Alert();
}
