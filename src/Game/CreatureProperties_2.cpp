#include "ECBase/ECDynArray.h"

struct PRCDownloadingContent;
extern "C" void __cdecl _invalid_parameter_noinfo();

class CreatureProperties {
public:
    void ResetToDefaults();
    void ResetToDefaultsFromTemplate(void* templateStruct, void* context);
};

// From src/Game/0x00642E20_CreatureProperties_GetProperty.cpp
// FUNCTION: 0x00642E20 ECBase::ECDynArray<PRCDownloadingContent*>::At
template void* ECBase::ECDynArray<PRCDownloadingContent*>::At(unsigned int n);

// From src/Game/0x00795E20_CreatureProperties_ResetToDefaultsFromTemplate.cpp
// FUNCTION: 0x00795E20
void CreatureProperties::ResetToDefaultsFromTemplate(void* templateStruct, void* context)
{
    ResetToDefaults();
}
