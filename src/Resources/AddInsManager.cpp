#include "AddInsManager.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "ContentManager.h"
#include <algorithm>
#include "OfferManager.h"
#include "Offer.h"

bool operator==(const AddInRecord& a, const AddInRecord& b);

// From src/Resources/0x005F1280_AddInsManager_ClearAddInSeenFlags.cpp

// FUNCTION: 0x005F1280
void AddInsManager::ClearAddInSeenFlags()
{
    bool changed = false;
    unsigned int count = GetCount();
    unsigned int i = 0;
    while (i < count) {
        changed |= reinterpret_cast<bool&>((*this)[i].b160);
        (*this)[i].b160 = false;
        ++i;
        count = GetCount();
    }
    if (changed) {
        EclipseGame* game = EclipseGame::Get();
        if (game != 0) {
            OnlineFeatures* of = game->GetOnlineFeatures();
            if (of->contentManager != 0) {
                of->contentManager->Refresh(0, 0);
            }
        }
    }
}

// From src/Resources/0x005F18A0_AddInsManager_ContainsAddInRecord.cpp
// FUNCTION: 0x005F18A0
bool AddInsManager::ContainsAddInRecord(const AddInRecord& record)
{
    return std::find(begin(), end(), record) != end();
}

// From src/Resources/0x005F1910_AddInsManager_IndexOfAddInRecord.cpp
// FUNCTION: 0x005F1910
int AddInsManager::IndexOfAddInRecord(const AddInRecord& record)
{
    std::vector<AddInRecord>::iterator it = std::find(begin(), end(), record);
    if (it == end()) {
        return -1;
    }
    return (int)(it - begin());
}

// From src/Resources/0x005FA590_AddInsManager_AddParsedEntry.cpp
// FUNCTION: 0x005FA590
bool AddInsManager::AddParsedEntry()
{
    AddInRecord rec;
    reinterpret_cast<AddInXmlEntry*>(this)->ToAddInRecord(&rec);
    if (!reinterpret_cast<AddInXmlEntry*>(this)->IsComplete()) {
        records10.push_back(rec);
        ResetWorkingEntry();
        return false;
    }
    bool flagA = false;
    bool flagB = false;
    bool flagC = false;
    FindAddInFolder(&entry30, &flagA, &flagB, &flagC);
    if (!flagA) {
        entries20.push_back(entry30);
        records10.push_back(rec);
        ResetWorkingEntry();
        return false;
    }
    if (!flagB) {
        rec.field15d = false;
    }
    if (EclipseGame::Get() != 0) {
        EclipseGame* game = EclipseGame::Get();
        OnlineFeatures* of = game->GetOnlineFeatures();
        if (of->offerMgr != 0) {
            ECBase::ECDynArray<Offer>* list = reinterpret_cast<ECBase::ECDynArray<Offer>*>(of->offerMgr->GetOfferList());
            if (list != 0) {
                unsigned int i = 0;
                if (list->size() > 0) {
                    do {
                        if (reinterpret_cast<ECBase::ECString*>(list->At(i))->EqualsNoCase(&rec.w1c)) {
                            rec.b15f = true;
                        }
                        i = i + 1;
                    } while (i < list->size());
                }
            }
        }
    }
    push_back(rec);
    ResetWorkingEntry();
    return true;
}
