#include "D3DDriver/D3DGraphicsDriverManager.h"

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x005277D0
void* Eclipse::IGraphicsInternal::GetDisplayEnumerator()
{
    return D3DDriver::D3DGraphicsDriverManager::Get()->BuildExternalDeviceCaps();
}
