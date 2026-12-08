#include "PCH/AppPCH.h"
#include "BuildVersion.h"
#include "CGameObjectArray.h"
#include "World.h"
#include "GraphicsDriver.h"
#include "EclipseGame.h"
#include "CClientExoApp.h"
#include "GameModeController.h"
#include "SoundProjectMap.h"
#include "Destroyer/DestroyerHelper.h"

// From src/App/0x004D1F80_Core_ListQueue_ExecuteAndDeleteAll.cpp
// Candidate for 0x004D1F80 Core::ListQueue<?>::ExecuteAndDeleteAll.

namespace ECMemory
{
}

// FUNCTION: 0x004D1F80
// The queue holds Destroyer helpers (EclipseGame::pending.list260; CreatureAbilities enqueues them).
template <> void Core::ListQueue<void *>::ExecuteAndDeleteAll()
{
    while (this->size() != 0)
    {
        Destroyer::DestroyerHelperBase *item = static_cast<Destroyer::DestroyerHelperBase *>(this->PopFront());
        item->Destroy();
        ::operator delete(item);
    }
}

// From src/App/0x004C0050_EngineServices_EngineServices.cpp
// Candidate for 0x004C0050 EngineServices::EngineServices. Check: python
// tools/daocheck.py <this file>

// From src/App/0x00840D40_Console_Console_GetLineHeight.cpp
// Candidate for 0x00840D40 Console::Console::GetLineHeight. Check: python
// tools/daocheck.py <this file>

CGameObjectArray::CGameObjectArray()
{
}

CGameObjectArray::~CGameObjectArray()
{
}

World::World()
{
}

World::~World()
{
}

GraphicsDriver::GraphicsDriver()
{
}

GraphicsDriver::~GraphicsDriver()
{
}

void EclipseGame::InitDebugHooks()
{
}

// folded in the exe with Stub::NoOp (0x005BDCF0)
void GameModeController::PreUpdate()
{
}

// folded in the exe with Stub::ReturnTrue (0x004137C0)
bool CClientExoApp::InitGraphicsDriver()
{
    return true;
}

// folded in the exe with Core::ListQueue<?>::PopFront (0x005671E0)
template <> inline __declspec(noinline) void *Core::ListQueue<void *>::PopFront() throw()
{
    if (!this->empty())
    {
        void *value = this->std::list<void *>::front();
        this->erase(this->begin());
        return value;
    }
    return defaultValue;
}

class Command;

// folded in the exe with Stub::GetDword_0x8 (0x007B51E0)
template <> unsigned int Core::ListQueue<Command *>::GetSize() const
{
    return this->size();
}

void EngineServices::InitHooks()
{
}

// folded in the exe with Stub::ReturnTrue (0x004137C0)
bool SoundProjectMap::Initialize()
{
    return true;
}

int BuildVersion::GetBuildNumber() const
{
    return buildNumber;
}
