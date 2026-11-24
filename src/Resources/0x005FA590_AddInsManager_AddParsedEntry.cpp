#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
// Isolate the legacy dependency declarations supplied by the record header.
#define ECString RecordECString
#define wstring RecordWideString
#define vector RecordVector
#define ECDynArray RecordDynArray
#define EclipseGame RecordEclipseGame
#include "Legacy/AddInRecordStandIns.h"  // verified class header (tools/adopt.py)
#undef EclipseGame
#undef ECDynArray
#undef vector
#undef wstring
#undef ECString

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* At(unsigned int index);
};
}

struct Offer {
    int pad[4];
};

class AddInXmlEntry {
public:
    int pad[4];
    void ToAddInRecord(AddInRecord* out);
    bool IsComplete();
};

namespace std {
template<> class vector<Offer, allocator<Offer> > {
public:
    int pad[3];
    void push_back(const Offer& value);
    unsigned int size();
};
template<> class vector<AddInRecord, allocator<AddInRecord> > {
public:
    int pad[3];
    void push_back(const AddInRecord& value);
    unsigned int size();
};
template<> class vector<AddInXmlEntry, allocator<AddInXmlEntry> > {
public:
    int pad[3];
    void push_back(const AddInXmlEntry& value);
    unsigned int size();
};
}

class OfferManager {
public:
    std::vector<Offer>* GetOfferList();
};

class OnlineFeatures {
public:
    int pad[0x6d1c / 4];
    OfferManager* offerMgr;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class AddInsManager {
public:
    std::vector<AddInRecord> records0;
    int pad0[1];
    std::vector<AddInRecord> records10;
    int pad1[1];
    std::vector<AddInXmlEntry> entries20;
    int pad2[1];
    AddInXmlEntry entry30;
    int pad3[(0x2F4 - 0x40) / 4];
    void FindAddInFolder(void* name, bool* a, bool* b, bool* c);
    void ResetWorkingEntry();
    bool AddParsedEntry();
};

// FUNCTION: 0x005FA590
bool AddInsManager::AddParsedEntry()
{
    AddInRecord rec;
    ((AddInXmlEntry*)this)->ToAddInRecord(&rec);
    if (!((AddInXmlEntry*)this)->IsComplete()) {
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
            std::vector<Offer>* list = of->offerMgr->GetOfferList();
            if (list != 0) {
                unsigned int i = 0;
                if (list->size() > 0) {
                    do {
                        if (((ECBase::ECString*)((ECBase::ECDynArray<Offer>*)list)->At(i))->EqualsNoCase((ECBase::ECString*)&rec.w1c)) {
                            rec.b15f = true;
                        }
                        i = i + 1;
                    } while (i < list->size());
                }
            }
        }
    }
    records0.push_back(rec);
    ResetWorkingEntry();
    return true;
}
