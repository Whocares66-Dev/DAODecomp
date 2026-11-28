#include <vector>
#include "D3DAdapterInfo.h"
#include "D3DDeviceInfo.h"
#include "D3DDeviceCombo.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <d3d9.h>
#include "Graphics/GraphicsDriverManager.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

template <class T> struct StackReference
{
    const T &value;
    StackReference(const T &v) : value(v)
    {
    }
};
namespace Core
{
template <class T> bool __fastcall VectorContains(const std::vector<T> &values, StackReference<T> key);
}
class CD3DEnumeration;
namespace D3DDriver
{
int GetFormatDepthBits(int);
unsigned GetFormatStencilBits(unsigned);
// FUNCTION: 0x008667D0
bool D3DGraphicsDriverManager::ModeSatisfiesRequest(D3DDeviceCombo *combo, int *request, int *options)
{
    if (options[0] == 1 && combo->AdapterOrdinal != request[0])
        return false;
    if (options[1] == 1 && combo->DeviceType != request[1])
        return false;
    if (options[2] == 1 && combo->Windowed != request[12])
        return false;
    if (options[3] == 1 && combo->AdapterFormat != request[2])
        return false;
    if (options[4] == 1 && (request[3] & 0x40) && !(combo->deviceInfo->Caps.DevCaps & 0x10000))
        return false;
    if (options[5] == 1 && request[12] == 0)
    {
        unsigned count = combo->adapterInfo->displayModeList.InlineSize();
        unsigned i = 0;
        if (count > 0)
        {
            do
            {
                D3DDISPLAYMODE m = combo->adapterInfo->displayModeList[i];
                if (m.Format == combo->AdapterFormat && m.Width == request[4] && m.Height == request[5])
                    goto sizeFound;
                ++i;
            } while (i < count);
        }
        return false;
    }
sizeFound:
    if (options[6] == 1 && combo->BackBufferFormat != request[6])
        return false;
    if (options[8] == 1)
    {
        unsigned count = combo->multiSampleTypeList.InlineSize();
        unsigned i = 0;
        if (count > 0)
        {
            do
            {
                D3DMULTISAMPLE_TYPE sample = combo->multiSampleTypeList[i];
                unsigned quality = *combo->multiSampleQualityList.GetOrDefault(i);
                if (sample == request[8] && quality >= (unsigned)request[9])
                    goto samplesFound;
                ++i;
            } while (i < count);
        }
        return false;
    }
samplesFound:
    if (options[10] == 1 && options[11] == 1 && request[14] &&
        Core::VectorContains((const std::vector<unsigned> &)combo->depthStencilFormatList,
                             StackReference<unsigned>((unsigned &)request[14])))
        return false;
    if (options[10] == 1 && request[14])
    {
        bool found = false;
        int bits = GetFormatDepthBits(request[14]);
        unsigned count = combo->depthStencilFormatList.InlineSize();
        unsigned i = 0;
        if (count > 0)
        {
            do
            {
                if (GetFormatDepthBits(combo->depthStencilFormatList[i]) - bits == 0)
                    found = true;
                ++i;
            } while (i < count);
        }
        if (!found)
            return false;
    }
    if (options[11] == 1 && request[14])
    {
        bool found = false;
        unsigned bits = GetFormatStencilBits(request[14]);
        unsigned count = combo->depthStencilFormatList.InlineSize();
        unsigned i = 0;
        if (count > 0)
        {
            do
            {
                if (GetFormatStencilBits(combo->depthStencilFormatList[i]) - bits == 0)
                    found = true;
                ++i;
            } while (i < count);
        }
        if (!found)
            return false;
    }
    if (options[13] == 1)
    {
        unsigned count = combo->adapterInfo->displayModeList.InlineSize();
        unsigned i = 0;
        if (count > 0)
        {
            do
            {
                D3DDISPLAYMODE m = combo->adapterInfo->displayModeList[i];
                if (m.Format == combo->AdapterFormat && m.RefreshRate == (unsigned)request[16])
                    return true;
                ++i;
            } while (i < count);
        }
        return false;
    }
    return true;
}
} // namespace D3DDriver
