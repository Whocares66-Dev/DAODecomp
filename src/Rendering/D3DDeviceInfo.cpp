#include "D3DDeviceInfo.h"
#include "D3DDeviceCombo.h"

// FUNCTION: 0x0086D560
D3DDeviceInfo::~D3DDeviceInfo()
{
    unsigned int count = combos.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        D3DDeviceCombo *p = *combos.GetOrDefault(i);
        delete p;
    }
    combos.Clear(false);
}
