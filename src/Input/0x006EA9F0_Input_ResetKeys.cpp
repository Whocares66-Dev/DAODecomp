namespace std {
struct wstring {
    int unk0;
    wchar_t buffer[8];
    unsigned size, capacity;
    wstring();
    wstring(const wchar_t*);
    ~wstring();
};
}
namespace ECBase {
class ECString : public std::wstring {
public:
    ECString() {}

    ECString(const wchar_t* s);
    unsigned Crc32();
    ECString Left(unsigned n);
    ECString Right(unsigned n);
    bool operator==(const wchar_t*);
};
}
class C2DASource {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08();
    virtual void vf0C(); virtual void vf10();
    virtual int RowCount();
    virtual int FindColumn(unsigned);
    virtual void vf1C();
    virtual bool GetStringByRowId(int, unsigned, ECBase::ECString*);
};
class GdaStore { public: C2DASource* FindTable(unsigned); };
class CRules { public: int unk0; GdaStore* gdaStore; };
class Stub { public: ECBase::ECString* GetAddress_0xC(); };
class CClientOptions {
public:
    int pad0[0x118/4];
    Stub unk118;
};
extern CRules* g_rules;
extern CClientOptions* g_ClientOptions;
class InputWord { public: unsigned value; InputWord* Parse(const ECBase::ECString&); };
namespace Eclipse {
class GroupedInputMappings {
public:
    static GroupedInputMappings* Get();
    void ClearKeys();
    void SetKey(const ECBase::ECString&, InputWord*, int, bool);
};
}
class Input {
public:
    static void ResetKeys();
    static void SetDefaultKeyBindings();
    static void SetPerformActionKeys();
};
// FUNCTION: 0x006EA9F0
void Input::ResetKeys() {
    Eclipse::GroupedInputMappings* mappings = Eclipse::GroupedInputMappings::Get();
    mappings->ClearKeys();
    SetDefaultKeyBindings();
    GdaStore* store;
    if (g_rules && (store = g_rules->gdaStore) != 0) {
        C2DASource* table = store->FindTable(0x124);
        if (table) {
            unsigned crc = g_ClientOptions->unk118.GetAddress_0xC()->Crc32();
            if (table->FindColumn(crc) == -1)
                crc = ((ECBase::ECString&)std::wstring(L"EN-US")).Crc32();
            for (int row = 0; row < table->RowCount(); ++row) {
                ECBase::ECString action;
                bool haveAction = table->GetStringByRowId(row, 0xb49ca166, &action);
                ECBase::ECString key;
                bool haveKey = table->GetStringByRowId(row, crc, &key);
                if (haveAction && haveKey) {
                    if (action.Left(action.size-2) == L"TeleportPlayer--DEBUG")
                        continue;
                    InputWord word;
                    mappings->SetKey(action.Left(action.size-2), word.Parse(key), !(action.Right(2) == L"_0"), false);
                }
            }
            SetPerformActionKeys();
        }
    }
}

