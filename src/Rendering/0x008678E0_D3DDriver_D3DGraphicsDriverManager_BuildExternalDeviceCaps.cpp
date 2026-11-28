#include <d3d9.h>
#include "Graphics/ExternalDeviceCaps.h"

using Graphics::DisplayModeEntry;

typedef ECBase::ECDynArray<unsigned int> UIntVec;
template <> void UIntVec::Clear(bool);
class Core
{
  public:
    template <class T> void VectorClear(bool release);
};
template <> void std::vector<unsigned int>::push_back(const unsigned int &);
template <> __declspec(noalias) void std::vector<DisplayModeEntry>::push_back(const DisplayModeEntry &);
template <> std::vector<D3DMULTISAMPLE_TYPE>::vector(const std::vector<D3DMULTISAMPLE_TYPE> &);
template <> __declspec(nothrow) void std::vector<D3DMULTISAMPLE_TYPE>::_Tidy();

#include "CD3DEnumeration.h"
#include "D3DAdapterInfo.h"
#include "D3DDeviceInfo.h"
#include "D3DDeviceCombo.h"

struct DriverCaps
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned int GetMaxAnisotropy();
};
struct D3DGraphicsDriver
{
#define V4(n)                                                                                                          \
    virtual void a##n();                                                                                               \
    virtual void b##n();                                                                                               \
    virtual void c##n();                                                                                               \
    virtual void d##n();
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6) V4(7) V4(8) V4(9) virtual void e1();
    virtual void e2();
    virtual DriverCaps *GetCaps();
    char pad[0x128];
    int *adapterOrdinal;
};

namespace Graphics
{

class GraphicsDriverManager
{
  public:
    GraphicsDriverManager()
    {
    }
    virtual ~GraphicsDriverManager();
    virtual void AcquireGraphicsDriver() = 0;
    virtual void ReleaseDriver() = 0;
    virtual bool Initialize() = 0;
    virtual void Shutdown();
    virtual void vf14() = 0;
    virtual void DestroyDriver() = 0;
    virtual void GetCurrentDriver() = 0;
    virtual ExternalDeviceCaps *BuildExternalDeviceCaps();
    virtual void vf24();
    ExternalDeviceCaps caps;
    int direct3D9;
    int capabilitiesManager;
};

} // namespace Graphics

static __forceinline D3DMULTISAMPLE_TYPE &SampleAt(std::vector<D3DMULTISAMPLE_TYPE> &samples, unsigned int index)
{
    if (index < samples.size())
    {
        return samples[index];
    }
    return ECBase::ECDynArray<D3DMULTISAMPLE_TYPE>::s_default;
}

namespace D3DDriver
{

class D3DGraphicsDriverManager : public Graphics::GraphicsDriverManager
{
  public:
    D3DGraphicsDriverManager();
    virtual void GetEnumeration();
    virtual void ApplyCreationParameterDefaults();
    virtual void ModeSatisfiesRequest();
    virtual void ScoreModeAgainstRequest();
    virtual void FitCreationParametersToMode();
    virtual void ResetDevice();
    virtual void FindClosestDisplayResolution();
    virtual void FindBestCreationParameters();
    virtual ~D3DGraphicsDriverManager();
    virtual void AcquireGraphicsDriver();
    virtual void ReleaseDriver();
    virtual bool Initialize();
    virtual void Shutdown();
    virtual void vf14();
    virtual void DestroyDriver();
    virtual void GetCurrentDriver();
    virtual Graphics::ExternalDeviceCaps *BuildExternalDeviceCaps();
    virtual void vf24();
    bool initialized;
    CD3DEnumeration *enumeration;
    D3DGraphicsDriver *driver;
    int driverRefCount;
    int bestAdapterIndex;
    int bestDeviceIndex;
    int bestComboIndex;
    int pad50[15];
    unsigned int videoMemoryMiB;
};

// FUNCTION: 0x008678E0
Graphics::ExternalDeviceCaps *D3DGraphicsDriverManager::BuildExternalDeviceCaps()
{
    Graphics::ExternalDeviceCaps *c = &caps;
    c->multisampleTypes.Clear(false);
    ((Core *)&c->displayModes)->VectorClear<DisplayModeEntry>(false);
    c->maxAnisotropy = 0;
    caps.maxAnisotropy = driver->GetCaps()->GetMaxAnisotropy();
    if (enumeration != 0)
    {
        for (unsigned ai = 0; ai < enumeration->adapterInfoList.size(); ai++)
        {
            int *adapterOrdinal = driver->adapterOrdinal;
            if (*adapterOrdinal == enumeration->adapterInfoList[ai]->AdapterOrdinal)
            {
                unsigned n = enumeration->adapterInfoList[ai]->displayModeList.size();
                for (unsigned j = 0; j < n; j++)
                {
                    DisplayModeEntry b;
                    b.width = enumeration->adapterInfoList[ai]->displayModeList[j].Width;
                    b.height = enumeration->adapterInfoList[ai]->displayModeList[j].Height;
                    b.refreshRate = enumeration->adapterInfoList[ai]->displayModeList[j].RefreshRate;
                    caps.displayModes.push_back(b);
                }
            }
        }
        std::vector<D3DMULTISAMPLE_TYPE> ms(enumeration->adapterInfoList[bestAdapterIndex]
                                                ->deviceInfoList[bestDeviceIndex]
                                                ->combos[bestComboIndex]
                                                ->multiSampleTypeList);
        for (unsigned i = 0; i < ms.size(); i++)
        {
            switch ((unsigned)SampleAt(ms, i))
            {
#define CASE(n)                                                                                                        \
    case n: {                                                                                                          \
        unsigned v = n;                                                                                                \
        caps.multisampleTypes.push_back(v);                                                                            \
        break;                                                                                                         \
    }
                CASE(0)
                CASE(2)
                CASE(3)
                CASE(4)
                CASE(5) CASE(6) CASE(7) CASE(8) CASE(9) CASE(10) CASE(11) CASE(12) CASE(13) CASE(14) CASE(15) CASE(16)
            }
        }
    }
    return c;
}

} // namespace D3DDriver
