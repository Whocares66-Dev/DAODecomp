#include <windows.h>
#include "ECBase/ECString.h"
#include "SoundManager.h"



class String : public ECBase::ECString {
public:
    ECBase::ECString ToLowerAscii();
};


extern const wchar_t DAT_00adee0c[];

// FUNCTION: 0x005B6F60
unsigned int SoundManager::GetMaterialLabelHash(int tableId, int row)
{
    ECBase::ECString name;
    GetStringByRowId(tableId, row, 0xb49ca166, &name);
    if (name.empty()) {
        name = ECBase::ECString("Unknown");
    }
    return ((String&)name.Trim(DAT_00adee0c)).ToLowerAscii().Crc32();
}
