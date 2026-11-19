namespace std {
template<class T> class vector {
public:
    int pad[3];
    void push_back(T* value);
    unsigned int size();
};
}

namespace ECBase {
class ECString {
    int pad[4];
public:
    bool EqualsNoCase(ECString* other);
};
template<class T> class ECDynArray {
public:
    void* At(unsigned int index);
};
}

struct Offer {
    int pad[4];
};

class AddInRecord {
public:
    char pad0[0x1c];
    ECBase::ECString str1c;
    char pad1[0x15d - 0x1c - sizeof(ECBase::ECString)];
    bool unk15D;
    char pad2;
    bool unk15F;
    char pad3[0x144];
    AddInRecord();
    ~AddInRecord();
};

class AddInXmlEntry {
public:
    int pad[4];
    void ToAddInRecord(AddInRecord* out);
    bool IsComplete();
};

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
        records10.push_back(&rec);
        ResetWorkingEntry();
        return false;
    }
    bool flagA = false;
    bool flagB = false;
    bool flagC = false;
    FindAddInFolder(&entry30, &flagA, &flagB, &flagC);
    if (!flagA) {
        entries20.push_back(&entry30);
        records10.push_back(&rec);
        ResetWorkingEntry();
        return false;
    }
    if (!flagB) {
        rec.unk15D = false;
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
                        if (((ECBase::ECString*)((ECBase::ECDynArray<Offer>*)list)->At(i))->EqualsNoCase(&rec.str1c)) {
                            rec.unk15F = true;
                        }
                        i = i + 1;
                    } while (i < list->size());
                }
            }
        }
    }
    records0.push_back(&rec);
    ResetWorkingEntry();
    return true;
}
