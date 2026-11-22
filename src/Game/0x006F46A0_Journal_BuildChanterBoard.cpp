namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

struct unk_ptr;

namespace ECBase {
template<class T> class ECDynArray {
public:
    void DestroyAll(char freeStorage);
};
}

class Stub {
public:
    void* GetAddress_0xC();
    void GetAddress_0x30();
};

class LocString {
public:
    LocString* AssignText(const std::wstring& text);
};

class ChanterBoard {
public:
    char pad0[0xd0];
    ChanterBoard();
    void AddEntry(const std::wstring& plotRef, int visibleFlag, int acceptedFlag, bool accepted);
};

class C2DASource {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual unsigned int GetRowCount();
    virtual void vf6();
    virtual void vf7();
    virtual bool GetStringByRowId(int rowId, unsigned int key, std::wstring* out);
    virtual void vf9();
    virtual bool GetIntByRowId(int rowId, unsigned int key, int* out);
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void GetIntByIndices(int index, int column, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRulesData {
public:
    int pad0;
    GdaStore* gdaStore;
};

class CRules {
public:
    CRulesData CRules_data;
};

extern CRules* g_rules;
extern const wchar_t DAT_00AEC7B4[];
std::wstring FUN_004C35F0(const wchar_t* fmt, const std::wstring& arg);

class OnlineFeatures {
public:
    int pad0[0x6d1c / 4];
    void* offerMgr;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    static __forceinline bool Exists() { return Get() != 0; }
    OnlineFeatures* GetOnlineFeatures();
};

namespace SmartData {
class Attribute {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    ChanterBoard* Get();
    int pad[3];
};
}

class Journal {
public:
    char pad0[0xe8];
    SmartData::Attribute chanterBoard;
    void ClearChanterBoard();
    bool IsInCompletedPlots(const std::wstring& resref);
    bool IsInPlotList(const std::wstring& resref);
    void BuildChanterBoard(int requestedBoardId);
};

// FUNCTION: 0x006F46A0
void Journal::BuildChanterBoard(int requestedBoardId)
{
    ClearChanterBoard();
    ChanterBoard** slot;
    ChanterBoard* board = new ChanterBoard;
    slot = (ChanterBoard**)((Stub*)&chanterBoard)->GetAddress_0xC();
    *slot = board;
    chanterBoard.vf9();
    C2DASource* table = g_rules->CRules_data.gdaStore->FindTable(0x73);
    if (table != 0) {
        std::wstring boardName;
        std::wstring description;
        int descriptionId;
        descriptionId = 0;
        int row = requestedBoardId;
        bool validBoard;
        if (table->GetStringByRowId(row, 0xdd5e6f00, &boardName) && table->GetStringByRowId(row, 0xb49ca166, &description) && table->GetIntByRowId(row, 0x46e25c69, &descriptionId)) {
            validBoard = true;
        } else {
            validBoard = false;
        }
        table = g_rules->CRules_data.gdaStore->FindTable(0x74);
        if (validBoard && table != 0) {
            int value = descriptionId;
            if (value != 0) {
                int* p = (int*)((Stub*)((char*)chanterBoard.Get() + 0x74))->GetAddress_0xC();
                p[1] = value;
            } else {
                ((LocString*)((Stub*)((char*)chanterBoard.Get() + 0x74))->GetAddress_0xC())->AssignText(FUN_004C35F0(DAT_00AEC7B4, description));
            }
            ((std::wstring*)((Stub*)((char*)chanterBoard.Get() + 0xA8))->GetAddress_0xC())->operator=(boardName);
            ((ECBase::ECDynArray<unk_ptr>*)((Stub*)((char*)chanterBoard.Get() + 0x58))->GetAddress_0xC())->DestroyAll(0);
            if (EclipseGame::Exists()) {
                OnlineFeatures* f = EclipseGame::Get()->GetOnlineFeatures();
                if (f->offerMgr != 0) {
                    ((Stub*)EclipseGame::Get()->GetOnlineFeatures()->offerMgr)->GetAddress_0x30();
                }
            }
            int rowCount = table->GetRowCount();
            int i = 0;
            if (rowCount > 0) {
                do {
                    int rowId = 0;
                    int boardId = 0;
                    table->GetIntByIndices(i, 0, &rowId);
                    if (table->GetIntByRowId(rowId, 0xe24463ff, &boardId) && boardId == row) {
                        int visibleFlag = 0;
                        int acceptedFlag = 0;
                        std::wstring plotRef;
                        if (table->GetIntByRowId(rowId, 0x9623699d, &visibleFlag)) {
                            if (table->GetIntByRowId(rowId, 0x861798a2, &acceptedFlag)) {
                                if (table->GetStringByRowId(rowId, 0x67cf4c46, &plotRef)) {
                                    if (!IsInCompletedPlots(plotRef)) {
                                        (*slot)->AddEntry(plotRef, visibleFlag, acceptedFlag, IsInPlotList(plotRef));
                                    }
                                }
                            }
                        }
                    }
                    i = i + 1;
                } while (i < rowCount);
            }
        }
    }
}


