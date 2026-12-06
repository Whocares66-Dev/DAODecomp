// The original translation unit of the object 0x007B1650..0x007B1740 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/ComposeMorphTask.h"
#include "CCCreature.h"
#include "AnimBase.h"
#include "LodManager.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include <windows.h>

extern LodManager g_lodManager;

// FUNCTION: 0x007B1650 GUI::GUIPaperdoll::Command::~Command
void ForceCommandDestructor(GUI::GUIPaperdoll::Command *c)
{
    c->GUI::GUIPaperdoll::Command::~Command();
}

// From src/GUI/0x007B1680_GUI_GUIPaperdoll_CommandCreateCreature_Finish.cpp
// FUNCTION: 0x007B1680
void GUI::GUIPaperdoll::CommandCreateCreature::Finish()
{
    if (busy)
    {
        AnimBase *a = pendingCreature->GetAnimation();
        if (a->HasAnyLodSlot())
        {
            do
            {
                Sleep(10);
                g_lodManager.Update(0.0f);
                a = pendingCreature->GetAnimation();
            } while (a->HasAnyLodSlot());
        }
        Execute();
        busy = false;
    }
}

// FUNCTION: 0x007B16F0
void GUI::GUIPaperdoll::CommandCreateMorph::Finish()
{
    if (busy != 0)
    {
        owner->done.Wait(0xffffffff);
        Execute();
        busy = 0;
    }
}

// FUNCTION: 0x007B1720
void GUI::GUIPaperdoll::RefreshTokens()
{
    tokenObserver.Refresh();
}

// FUNCTION: 0x007B1730
GraphicsStructures::GraphicsStructuresManager *GetGraphicsStructures()
{
    return GraphicsStructures::GetManager();
}
