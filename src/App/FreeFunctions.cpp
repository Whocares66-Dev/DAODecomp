#include "PCH/AppPCH.h"
#include "BuildVersion.h"
#include "CGameObjectArray.h"
#include "World.h"
#include "GraphicsDriver.h"
#include "EclipseGame.h"
#include "CClientExoApp.h"
#include "GameModeController.h"
#include "SoundProjectMap.h"
#include "Destroyer.h"

class Command;

// FUNCTION: 0x004D1F80
template <> void Core::ListQueue<Destroyer::DestroyerHelperBase *>::ExecuteAndDeleteAll()
{
    while (this->size() != 0)
    {
        Destroyer::DestroyerHelperBase *item = this->PopFront();
        item->Destroy();
        ::operator delete(item);
    }
}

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
