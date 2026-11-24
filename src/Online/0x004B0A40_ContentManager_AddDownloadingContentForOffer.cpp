#include "ECBase/ECString.h"
#include <vector>
// The consolidated layout headers carry compact versions of their STL dependencies.
#define std AddInItemStd
#define ECBase AddInItemECBase
#include "Legacy/AddInItemStandIns.h"
#undef ECBase
#undef std

class OnlineFeatures;
class AddInRecord;
namespace ECBase { template<class T> struct ECDynArray; }
typedef ECBase::ECDynArray<AddInRecord> AddInRecords;
#define std AddInRecordStd
#define ECBase AddInRecordECBase
#define Get() Get(); OnlineFeatures* GetOnlineFeatures(); AddInRecords* GetAddInManager()
#include "Legacy/AddInRecordStandIns.h"
#undef Get
#undef ECBase
#undef std

extern "C" void _ReadBarrier();
#pragma intrinsic(_ReadBarrier)
namespace ECBase {
typedef AddInItemStd::pair<AddInItemStd::wstring, int> ContentEntry;
template<class T> struct ECDynArray { int unk0; T* first; T* last; int unkC; __forceinline unsigned size() { return first == 0 ? 0 : last-first; } static T s_default; };
__forceinline ECDynArray<ContentEntry>& contents(AddInItem* item) {
    return reinterpret_cast<ECDynArray<ContentEntry>&>(item->v1c0);
}
template<> struct ECDynArray<AddInItem> {
    int unk0;
    AddInItem* first;
    AddInItem* last;
    static AddInItem s_default;
    AddInItem* At(unsigned int index);
    unsigned size() { return first == 0 ? 0 : last - first; }
    __forceinline AddInItem* get(unsigned i) { std::vector<AddInItem>& v = reinterpret_cast<std::vector<AddInItem>&>(*this); if (i < v.size()) return &v[i]; return &s_default; }
};
template<> struct ECDynArray<AddInRecord> {
    int unk0;
    AddInRecord* first;
    AddInRecord* last;
    static AddInRecord s_default;
    unsigned int GetCount();
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline AddInRecord* get(unsigned i, const unsigned& offset) {
        if (i < size()) {
            if (!(i < size())) _invalid_parameter_noinfo();
            return (AddInRecord*)((char*)first + offset);
        }
        return &s_default;
    }
};
}
using namespace ECBase;

extern ECString DAT_00C2B26C;

__forceinline ECString* getSub(AddInItem* it, unsigned j) {
    ECDynArray<ContentEntry>& entries = contents(it);
    if (j < entries.size()) {
        if (!(j < entries.size())) _invalid_parameter_noinfo();
        return reinterpret_cast<ECString*>(&entries.first[j].first);
    }
    return &DAT_00C2B26C;
}
struct OfferManager { ECDynArray<AddInItem>* GetAddInItems(); };

class OnlineFeatures {
public:
    char pad0[0x6d1c];
    OfferManager* offerMgr;
};

class ContentManager {
public:
    int FindDownloadingContent(ECString* contentId);
    int UpdateDownloadProgress(ECString* contentId, int status, int percent, int requestId, bool update, bool refresh);
    void AddDownloadingContentForOffer(const ECString& offerId);
};

// FUNCTION: 0x004B0A40
void ContentManager::AddDownloadingContentForOffer(const ECString& offerId)
{
    if (EclipseGame::Get() != 0) {
        OnlineFeatures* f = EclipseGame::Get()->GetOnlineFeatures();
        
        if (f->offerMgr != 0) {
            ECDynArray<AddInItem>* arr = f->offerMgr->GetAddInItems();
            if (arr != 0) {
                int count = arr->size();
                unsigned search = 0;
                if (0 < count) {
                    while (true) {
                        AddInItem* item = arr->get(search);
                        if (reinterpret_cast<ECString&>(item->w38) == offerId) break;
                        
                        if ((int)++search >= count) return;
                    }
                    unsigned i = search;
                    unsigned j;
                    if (i != (unsigned)-1) {
                        ECDynArray<AddInRecord>* mgr = EclipseGame::Get()->GetAddInManager();
                        AddInItem* a = arr->At(i);
                        int n = contents(a).size();
                        j = 0;
                        if (0 < n) {

                            do {

                                AddInItem* selected = arr->get(i);
                                int found = FindDownloadingContent(getSub(selected, j));
                                bool has = false;
                                unsigned k = 0;
                                if (k < mgr->GetCount()) {
                                    volatile unsigned recordOffset = 0;
                                    do {
                                        selected = arr->get(i);
                                        if (reinterpret_cast<ECString&>(mgr->get(k, (const unsigned&)recordOffset)->w1c) == *getSub(selected, j)) { has = true; break; }

                                        recordOffset += sizeof(AddInRecord);
                                        ++k;
                                    } while (k < mgr->GetCount());
                                }
                                if (found == -1 && !has) {
                                    selected = arr->get(i);
                                    UpdateDownloadProgress(getSub(selected, j), 3, 0, -1, false, true);
                                }

                                j++;
                            } while ((int)j < n);
                        }
                    }
                }
            }
        }
    }
}
