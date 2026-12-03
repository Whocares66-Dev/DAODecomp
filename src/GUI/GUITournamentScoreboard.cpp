#include "GUI/GUITournamentScoreboard.h"
#include "GUI/TournamentScoreboardEntry.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo GUI::GUITournamentScoreboard::s_classInfo = {-1, 0};

// FUNCTION: 0x0072BCD0
GUI::GUITournamentScoreboard::GUITournamentScoreboard()
    : GUIScene(L"TournamentScoreboard", L"TournamentScoreboard", 5, 0, 0),
      GUITournamentScoreboard_data(ECBase::ECDynArray<TournamentScoreboardEntry *>(0))
{
    ECBase::ECDynArray<TournamentScoreboardEntry *> *entries = GUITournamentScoreboard_data.GetValueAddress();
    entries->ReserveIfAboveSize(15);
    for (int remaining = 15; remaining != 0; --remaining)
    {
        entries->push_back(new TournamentScoreboardEntry);
    }
    SmartData::TokenManager::Get()->RegisterToken(L"TournamentScoreboard", this);
    AddNamedMember(L"Entries", &GUITournamentScoreboard_data);
}

// FUNCTION: 0x0072BF80
Messages::ClassInfo *GUI::GUITournamentScoreboard::GetClassInfo()
{
    return StaticClassInfo();
}

// The executable leaves the return value unspecified when the class is already
// registered.
#pragma warning(push)
#pragma warning(disable : 4715 4716)
// FUNCTION: 0x0072BFB0
int GUI::GUITournamentScoreboard::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            return SmartData::SmartObject::RegisterClass();
        }
    }
} // HACK(0x0072BFB0): no return (C4716/C4715 off), the result is what EAX holds, as in the exe
#pragma warning(pop)

// FUNCTION: 0x0072C070
GUI::GUITournamentScoreboard::GUITournamentScoreboard(const GUITournamentScoreboard &other)
    : GUIScene(other), GUITournamentScoreboard_data(other.GUITournamentScoreboard_data)
{
}

// FUNCTION: 0x0072C0F0
GUI::GUITournamentScoreboard::~GUITournamentScoreboard()
{
    GUITournamentScoreboard_data.GetValueAddress()->DestroyAll(0);
}

// FUNCTION: 0x0072C180
SmartData::SmartObject *GUI::GUITournamentScoreboard::Clone()
{
    return new GUITournamentScoreboard(*this);
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
#include "ECBase/ECDynArrayOps.h"
