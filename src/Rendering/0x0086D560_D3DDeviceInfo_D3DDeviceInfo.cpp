#include <vector>
#include "ECBase/ECDynArray.h"
#include "D3DDeviceCombo.h"
#include "D3DDeviceInfo.h"
#include <d3d9.h>

extern "C" void __cdecl _invalid_parameter_noinfo();





struct D3DDSMSConflict;




// FUNCTION: 0x0086D560
D3DDeviceInfo::~D3DDeviceInfo()
{
    unsigned int count = combos.size();
    for (unsigned int i = 0; i < count; ++i) {
        D3DDeviceCombo* p = combos.at(i);
        delete p;
    }
    combos.Clear(false);
}
