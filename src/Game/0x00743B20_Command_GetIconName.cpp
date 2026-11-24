#include "Command.h"
#include "ECBase/ECString.h"
#include "LocString.h"

class CCItem {
public:
    ECBase::ECString GetIconName();
};

class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
};

extern CRules* g_rules;
extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x00743B20
ECBase::ECString Command::GetIconName()
{
    unsigned char hasIcon = 0;
    g_rules->GetBool(0x5e, type, 0x749a882a, &hasIcon);
    if (hasIcon) {
        ECBase::ECString result(L"");
        if (type == 0x19) {
            if (data) {
                CClientExoApp* app = g_clientExoApp;
                CCItem* item = app->GetItemById(data->GetObject(1));
                if (item) {
                    result = item->GetIconName();
                } else {
                    int row = data->GetInteger(0);
                    g_rules->GetString(1, row, 0xbcddb871, &result);
                }
            }
        } else {
            g_rules->GetString(0x5e, type, 0xbcddb871, &result);
        }
        return result;
    }
    return ECBase::ECString(L"");
}
