// The original translation unit of the object 0x0072C210..0x0072C890 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/GUIChampionshipScoreboard.h"
#include "GUI/ChampionshipScoreboardEntry.h"
#include "SmartData/TokenManager.h"

// The executable leaves the return value unspecified when the class is already
// registered.
#pragma warning(push)
#pragma warning(disable : 4715 4716)
#pragma warning(pop)

// FUNCTION: 0x0072C210
void GUI::GUIChampionshipScoreboard::ForScript_SetChampionshipScoreboardEntry(unsigned int index,
                                                                              const ECBase::ECString &name, bool winner,
                                                                              bool isPlayer)
{
    if (index < 0x1f)
    {
        ECBase::ECDynArray<ChampionshipScoreboardEntry *> *arr = GUIChampionshipScoreboard_data.GetValueAddress();
        (*arr->GetOrDefault(index))->name.Set(name);
        (*arr->GetOrDefault(index))->winner.Set(winner);
        (*arr->GetOrDefault(index))->isPlayer.Set(isPlayer);
    }
}

// From
// src/GUI/0x0072C2D0_GUI_ChampionshipScoreboardEntry_ChampionshipScoreboardEntry.cpp
// FUNCTION: 0x0072C2D0
GUI::ChampionshipScoreboardEntry::ChampionshipScoreboardEntry()
    : name(ECBase::ECString()), winner(false), isPlayer(false)
{
    AddNamedMember(L"Name", &name);
    AddNamedMember(L"Winner", &winner);
    AddNamedMember(L"IsPlayer", &isPlayer);
}

// From
// src/GUI/0x0072C4E0_GUI_ChampionshipScoreboardEntry_ChampionshipScoreboardEntry.cpp
// FUNCTION: 0x0072C4E0 GUI::ChampionshipScoreboardEntry::~ChampionshipScoreboardEntry
void EmitChampionshipScoreboardEntryDestructor(GUI::ChampionshipScoreboardEntry *object)
{
    object->GUI::ChampionshipScoreboardEntry::~ChampionshipScoreboardEntry();
}
