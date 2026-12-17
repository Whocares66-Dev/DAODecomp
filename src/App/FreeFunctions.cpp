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
