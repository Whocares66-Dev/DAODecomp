#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/DeviceStatePair.h"
#include "Gff4/ListReader.h"

using namespace ECBase;

// FUNCTION: 0x004F3B40 ECBase::ECDynArray<Graphics::DeviceStatePair>::ECDynArray
template ECDynArray<Graphics::DeviceStatePair>::ECDynArray(unsigned int);

template ECDynArray<Gff4::ListReader>::ECDynArray(unsigned int);
