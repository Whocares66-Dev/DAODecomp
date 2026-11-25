#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Physics/DebugLineBatch.h"
#include <windows.h>

// FUNCTION: 0x0053BD30
Physics::DebugLineBatch* Physics::DebugLineBatch::Get()
{
    if (s_instance == 0) {
        DebugLineBatch* p = new DebugLineBatch(
            (int)D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver());
        s_instance = p;
    }
    return s_instance;
}
