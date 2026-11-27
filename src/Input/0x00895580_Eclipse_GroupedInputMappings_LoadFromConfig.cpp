#include "Eclipse/GroupedInputMappings.h"
#include "IniFile.h"
#include "InputWord.h"

inline IniFile::~IniFile()
{
    Clear();
}

// FUNCTION: 0x00895580
void Eclipse::GroupedInputMappings::LoadFromConfig(const ECBase::ECString& fileName)
{
    IniFile ini;
    for (unsigned int i = 0; i < actions.size(); ++i) {
        if (!(*actions.GetOrDefault(i))->hiddenFromIni) {
            ECBase::ECString val0(L"");
            ECBase::ECString val1(L"");
            unsigned int missing = 0;
            if (ini.ReadIniString(val0, fileName, L"Key Bindings", (*actions.GetOrDefault(i))->GetName() + L"_0")) {
                TakeKey((int*)InputWord().Parse(&val0));
                (*actions.GetOrDefault(i))->SetKey(*reinterpret_cast<InputWord*>(InputWord().Parse(&val0)), 0);
            } else {
                missing = 1;
            }
            if (ini.ReadIniString(val1, fileName, L"Key Bindings", (*actions.GetOrDefault(i))->GetName() + L"_1")) {
                TakeKey((int*)InputWord().Parse(&val1));
                (*actions.GetOrDefault(i))->SetKey(*reinterpret_cast<InputWord*>(InputWord().Parse(&val1)), 1);
            } else {
                missing |= 2;
            }
            GroupedInputs* g = *actions.GetOrDefault(i);
            g->keysToSave = missing;
        }
    }
}
