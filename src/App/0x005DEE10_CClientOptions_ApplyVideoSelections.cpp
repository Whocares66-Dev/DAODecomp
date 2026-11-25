#include "ECBase/ECDynArray.h"
#include "CClientOptions.h"
#include "SmartData/Attribute.h"
#include "SmartData/IAttribute.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Renderer { void __cdecl SetMultisampleRequest(int level); }

extern bool g_useVSync;


// FUNCTION: 0x005DEE10
void CClientOptions::ApplyVideoSelections()
{
    register unsigned i;
    if (screenResIndex.Get() >= 0) {
        int n = resolutions.InlineSize();
        if (screenResIndex.Get() < n) {
            resolutionWidth.Set(resolutions.GetOrDefault(screenResIndex.Get())->first);
            resolutionHeight.Set(resolutions.GetOrDefault(screenResIndex.Get())->second);
        }
    }
    if (refreshRateIndex.Get() >= 0) {
        int n = refreshRates.InlineSize();
        if (refreshRateIndex.Get() < n) {
            i = refreshRateIndex.Get();
            int* e;
            e = refreshRates.GetOrDefault(i);
            refreshRate.Set(*e);
        }
    }
    if (antialiasIndex.Get() >= 0) {
        ECBase::ECDynArray<SmartData::Attribute<int> >* arr = antialiasList.GetValueAddress();
        int n = arr->InlineSize();
        if (antialiasIndex.Get() < n) {
            i = antialiasIndex.Get();
            SmartData::Attribute<int>* e = arr->GetOrDefault(i);
            antialiasingLevel = *e;
            Renderer::SetMultisampleRequest(antialiasingLevel.Get());
        }
    }
    if (anisotropicIndex.Get() >= 0) {
        int n = anisotropicLevels.InlineSize();
        if (anisotropicIndex.Get() < n) {
            i = anisotropicIndex.Get();
            int* e;
            e = anisotropicLevels.GetOrDefault(i);
            anisotropicFilteringLevel.Set(*e);
        }
    }
    g_useVSync = useVSync.Get();
}
