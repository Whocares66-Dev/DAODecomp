#include "../../include/GameModePregameData.h"
#include "../../include/PopupData.h"

class ECMemory {
public:
    static void operator_delete(void* p);
};

// From src/GameModes/0x0064D180_GameModePregameData_FreeContents.cpp
// FUNCTION: 0x0064D180
void GameModePregameData::FreeContents()
{
    PopupData* p = popup;
    if (p != 0) {
        p->~PopupData();
        ECMemory::operator_delete(p);
        popup = 0;
    }
}

GameModePregameData* CreateGameModePregameDataForVtable() { return new GameModePregameData; }
