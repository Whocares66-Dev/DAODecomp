// The original translation unit of the object 0x006C50B0..0x006C5110 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GameModeLoadingState.h"
#include "ECBase/ECString.h"

#include "D3DDriver/D3DBatch.h"
#include "ECBase/ECDynArray.h"
#include <d3d9.h>
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DStateCache.h"
#include "D3DDriver/D3DBatchIndex.h"
#include "Graphics/Batch.h"

namespace D3DDriver
{
unsigned GetPrimitiveCount(unsigned count, unsigned primitiveType);

}

extern "C" void __cdecl _invalid_parameter_noinfo();

extern "C" void __cdecl _invalid_parameter_noinfo(void);

// From src/GameModes/0x006C50B0_GameModeLoadingState_Begin.cpp
// FUNCTION: 0x006C50B0
void GameModeLoadingState::Begin()
{
    if (this->begun == 0)
    {
        this->failCode = 0;
        this->saveSlot = 0;
        this->saveKind = 0;
        ((ECBase::ECString *)&this->copyToPath)->Assign(L"");
        ((ECBase::ECString *)&this->moduleName)->Assign(L"");
        this->listSwapStep = 0;
        this->gameLoadStep = 0;
        this->saveStep = 0;
        this->areaStep = 0;
        this->loadedFromSave = 0;
        this->begun = 1;
    }
}

// FUNCTION: 0x006C5100
void GameModeLoadingState::SetAreaStep(int value)
{
    areaStep = value;
}

// Folded by ICF in the exe with GameModeLoadingState::SetAreaStep / Stub::SetDword_0x74 (0x006C5100).
void D3DDriver::D3DBatchIndex::SetStartIndex(unsigned int index)
{
    startIndex = index;
}

// Empty base virtual (slot 6) for Graphics::Batch; overridden by D3DBatchIndex::SetStartIndex above.
void Graphics::Batch::SetStartIndex(unsigned int)
{
}
