#include "GUI/GUIChampionshipScoreboard.h"
#include "GUI/ChampionshipScoreboardEntry.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo GUI::GUIChampionshipScoreboard::s_classInfo = {-1, 0};

// FUNCTION: 0x0072C890
GUI::GUIChampionshipScoreboard::GUIChampionshipScoreboard()
    : GUIScene(L"ChampionshipScoreboard", L"ChampionshipScoreboard", 5, 0, 0),
      GUIChampionshipScoreboard_data(ECBase::ECDynArray<ChampionshipScoreboardEntry *>(0))
{
    ECBase::ECDynArray<ChampionshipScoreboardEntry *> *entries = GUIChampionshipScoreboard_data.GetValueAddress();
    entries->ReserveIfAboveSize(31);
    for (int remaining = 31; remaining != 0; --remaining)
    {
        entries->push_back(new ChampionshipScoreboardEntry);
    }
    SmartData::TokenManager::Get()->RegisterToken(L"ChampionshipScoreboard", this);
    AddNamedMember(L"Entries", &GUIChampionshipScoreboard_data);
}

// FUNCTION: 0x0072CB40
Messages::ClassInfo *GUI::GUIChampionshipScoreboard::GetClassInfo()
{
    return StaticClassInfo();
}

// The executable leaves the return value unspecified when the class is already
// registered.
#pragma warning(push)
#pragma warning(disable : 4715 4716)
// FUNCTION: 0x0072CB70
int GUI::GUIChampionshipScoreboard::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            return SmartData::SmartObject::RegisterClass();
        }
    }
} // HACK(0x0072CB70): no return (C4716/C4715 off), the result is what EAX holds, as in the exe
#pragma warning(pop)

// FUNCTION: 0x0072CC30
GUI::GUIChampionshipScoreboard::GUIChampionshipScoreboard(const GUIChampionshipScoreboard &other)
    : GUIScene(other), GUIChampionshipScoreboard_data(other.GUIChampionshipScoreboard_data)
{
}

// FUNCTION: 0x0072CCB0
GUI::GUIChampionshipScoreboard::~GUIChampionshipScoreboard()
{
    GUIChampionshipScoreboard_data.GetValueAddress()->DestroyAll(0);
}

// FUNCTION: 0x0072CD40
SmartData::SmartObject *GUI::GUIChampionshipScoreboard::Clone()
{
    return new GUIChampionshipScoreboard(*this);
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
#include "ECBase/ECDynArrayOps.h"
