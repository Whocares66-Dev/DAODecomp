#include <windows.h>
#include "ECBase/ECString.h"
#include "Core/ListQueue.h"
#include "ECFileAccess/Aliases.h"
#include "ECLog.h"
#include "NameSlot.h"
#include "EngineServices.h"
#include "Multithreading/Mutex.h"
#include "BuildVersion.h"
#include "RandomGenerator.h"
#include "ECBase/ECDynArray.h"
#include <algorithm>
#include <utility>
#include "Console/Console.h"
#include "GraphicsStructures/Font.h"
#include "CGameObjectArray.h"
#include "World.h"
#include "GraphicsDriver.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "CClientExoApp.h"
#include "GameModeController.h"
#include "SoundProjectMap.h"

// FUNCTION: 0x004796B0
bool __fastcall OpenWebPage(OnlineFeatures *, ECBase::ECString url)
{
    if (url.Find(L"http", 0) >= 0)
    {
        const wchar_t *file = url.c_str();
        if ((unsigned)ShellExecuteW(0, L"open", file, 0, 0, 5) > 0x20)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    return false;
}

// From src/App/0x004D1F80_Core_ListQueue_ExecuteAndDeleteAll.cpp
// Candidate for 0x004D1F80 Core::ListQueue<?>::ExecuteAndDeleteAll.

namespace ECMemory
{
}

namespace Core
{
class QueueItem
{
  public:
    virtual void Execute();
};
} // namespace Core

// FUNCTION: 0x004D1F80
template <> void Core::ListQueue<void *>::ExecuteAndDeleteAll()
{
    while (this->size() != 0)
    {
        Core::QueueItem *item = (Core::QueueItem *)this->PopFront();
        item->Execute();
        ::operator delete(item);
    }
}

// From src/App/0x004C0050_EngineServices_EngineServices.cpp
// Candidate for 0x004C0050 EngineServices::EngineServices. Check: python
// tools/daocheck.py <this file>

// FUNCTION: 0x004C0050
EngineServices::EngineServices()
{
    EngineServices::InitHooks();
    unkE4 = 0;
    log = new ECLog();
    buildVersion = new BuildVersion();
    InitPerformanceFrequency();
    aliases = new ECFileAccess::Aliases();
    for (int i = 0; i < 0x31; ++i)
    {
        names[i] = 0;
    }
    random = new RandomGenerator();
    mutex = new Multithreading::Mutex(true, 0);
}

// From src/App/0x005DF7E0_CClientOptions_VectorIndexOf.cpp
// FUNCTION: 0x005DF7E0
template <>
inline __declspec(noinline) int ECBase::ECDynArray<std::pair<int, int> >::IndexOf(const std::pair<int, int> &value)
{
    std::vector<std::pair<int, int> >::iterator it = std::find(begin(), end(), value);
    if (it == end())
        return -1;
    return (int)(it - begin());
}

void EmitAppFreeFunctionsIndexOf(ECBase::ECDynArray<std::pair<int, int> > *arr, const std::pair<int, int> &val)
{
    arr->IndexOf(val);
}

// From src/App/0x00840D40_Console_Console_GetLineHeight.cpp
// Candidate for 0x00840D40 Console::Console::GetLineHeight. Check: python
// tools/daocheck.py <this file>

// FUNCTION: 0x00840D40
int Console::Console::GetLineHeight()
{
    if (font != 0)
    {
        return static_cast<GraphicsStructures::Font *>(font)->GetGlyphBatch()->GetLineHeight();
    }
    return 0;
}

__declspec(noinline) CGameObjectArray::CGameObjectArray()
{
}

__declspec(noinline) CGameObjectArray::~CGameObjectArray()
{
}

__declspec(noinline) World::World()
{
}

__declspec(noinline) World::~World()
{
}

__declspec(noinline) GraphicsDriver::GraphicsDriver()
{
}

__declspec(noinline) GraphicsDriver::~GraphicsDriver()
{
}

__declspec(noinline) void EclipseGame::InitDebugHooks()
{
}

// folded in the exe with Stub::NoOp (0x005BDCF0)
__declspec(noinline) void GameModeController::PreUpdate()
{
}

// folded in the exe with Stub::ReturnTrue (0x004137C0)
__declspec(noinline) bool CClientExoApp::InitGraphicsDriver()
{
    return true;
}

// folded in the exe with Stub::ReturnTrue (0x004137C0)
__declspec(noinline) bool SoundProjectMap::Initialize()
{
    return true;
}

__declspec(noinline) int BuildVersion::GetBuildNumber() const
{
    return buildNumber;
}

// folded in the exe with Core::ListQueue<?>::PopFront (0x005671E0)
template <> __declspec(noinline) void *Core::ListQueue<void *>::PopFront() throw()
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
template <> __declspec(noinline) unsigned int Core::ListQueue<Command *>::GetSize() const
{
    return this->size();
}
