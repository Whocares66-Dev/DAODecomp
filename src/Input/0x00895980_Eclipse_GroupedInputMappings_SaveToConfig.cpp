#include "Eclipse/GroupedInputMappings.h"
#include "EclipseGame.h"
#include "IniFile.h"
#include "InputWord.h"
#include "OnlineFeatures.h"

inline IniFile::~IniFile()
{
    Clear();
}

// FUNCTION: 0x00895980
void Eclipse::GroupedInputMappings::SaveToConfig(const ECBase::ECString& fileName)
{
    IniFile ini;
    bool wrote = false;
    for (unsigned int i = 0; i < actions.size(); ++i) {
        if (!(*actions.GetOrDefault(i))->hiddenFromIni) {
            InputWord key0;
            (*actions.GetOrDefault(i))->GetKeyWord((int*)&key0, 0);
            InputWord key1;
            (*actions.GetOrDefault(i))->GetKeyWord((int*)&key1, 1);
            unsigned int keys = (*actions.GetOrDefault(i))->keysToSave;
            if (keys & 1) {
                ini.WriteIniString(key0.ToIniText(), fileName, L"Key Bindings", (*actions.GetOrDefault(i))->GetName() + L"_0");
                wrote = true;
            }
            if (keys & 2) {
                ini.WriteIniString(key1.ToIniText(), fileName, L"Key Bindings", (*actions.GetOrDefault(i))->GetName() + L"_1");
                wrote = true;
            }
            (*actions.GetOrDefault(i))->keysToSave = 0;
        }
    }
    if (EclipseGame::Get() != 0 && wrote) {
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x474b4d43, &ECBase::ECString(L"1"), 0);
    }
}
