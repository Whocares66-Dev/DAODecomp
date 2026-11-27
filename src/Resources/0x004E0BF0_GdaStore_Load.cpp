#include <windows.h>
#include "GdaStore.h"
#include "M2DA.h"
#include "ECBase/ECString.h"
#include "ECResMan/ResMan.h"
#include "ECResMan/ResourceSource.h"

template<> void std::list<ECBase::ECString>::push_back(const ECBase::ECString&);
template<> void std::list<ECBase::ECString>::clear();

extern ECBase::ECString g_emptyString;

// FUNCTION: 0x004E0BF0
void GdaStore::Load()
{
    Sleep(100);
    DeleteIndexedTables();
    ECResMan::NameList names;
    ECResMan::Manager()->ListNames(&names, L"", L"GDA", 0, g_emptyString);
    if (names.items.size() != 0) {
        M2DA* m = new M2DA(L"M2DA_");
        unk30 = m;
        if (unk30 == 0) {
            return;
        }
        m->AddMatchingParts((ECBase::ECList<ECBase::ECString>*)&names, false);
        tableSlotCount = unk30->vf14();
        tableSlots = new C2DASource*[tableSlotCount];
        ECBase::ECString worksheet;
        ECResMan::NameList one;
        for (int i = 0; i < tableSlotCount; ++i) {
            tableSlots[i] = 0;
            int id;
            if (GetRowWorksheet(i, &worksheet) == true && worksheet.length() > 0 && GetRowId(i, &id) == true) {
                if ((unsigned int)(id - 0x2711) <= 0x3e6) {
                    one.items.clear();
                    one.items.push_back(worksheet + L".gda");
                    BuildTable(i, &worksheet, &one);
                } else {
                    BuildTable(i, &worksheet, &names);
                }
            }
        }
    }
}
