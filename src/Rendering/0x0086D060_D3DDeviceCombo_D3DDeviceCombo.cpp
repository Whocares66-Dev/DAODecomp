// Candidate for 0x0086D060 D3DDeviceCombo::D3DDeviceCombo.

#include <vector>
#include "D3DDeviceCombo.h"


struct D3DDSMSConflict;


// FUNCTION: 0x0086D060
D3DDeviceCombo::D3DDeviceCombo()
    : depthStencilFormatList(0), multiSampleTypeList(0), multiSampleQualityList(0), presentIntervalList(0), dsmsConflictList(0)
{
}
