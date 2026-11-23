#include "C2DASource.h"
#define wstring WideBasicString
#include "ECBase/ECString.h"
#undef wstring
// Isolate the legacy dependency declarations supplied by InputWord.h.
#define vector InputWordVector
#define ECBase InputWordECBase
#include "InputWordLegacyTypes.h"
#include "InputWord.h"
#undef ECBase
#undef vector
// CRules.h carries its own shorter C2DASource declaration.
#define C2DASource CRulesC2DASource
#include "CRules.h"
#undef C2DASource
struct LocalTextStorage {};
inline void* operator new(size_t, void* bytes, LocalTextStorage) { return bytes; }
class LocalText {
    __declspec(align(4)) unsigned char bytes[sizeof(ECBase::ECString)];
public:
    __forceinline LocalText() { new (bytes, LocalTextStorage()) ECBase::ECString; }
    ~LocalText() { get().~ECString(); }
    ECBase::ECString& get() { return *reinterpret_cast<ECBase::ECString*>(bytes); }
};
class Stub { public: ECBase::ECString* GetAddress_0xC(); };
class CClientOptions {
public:
    int pad0[0x118/4];
    Stub unk118;
};
extern CRules* g_rules;
extern CClientOptions* g_ClientOptions;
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
        C2DASource* table = (C2DASource*)store->FindTable(0x124);
        if (table) {
            unsigned crc = g_ClientOptions->unk118.GetAddress_0xC()->Crc32();
            if (table->FindColumn(crc) == -1)
                crc = ((ECBase::ECString&)std::wstring(L"EN-US")).Crc32();
            for (int row = 0; row < ((int (__thiscall*)(C2DASource*))(*(void***)table)[5])(table); ++row) {
                LocalText actionStorage;
                ECBase::ECString& action = actionStorage.get();
                bool haveAction = table->GetStringByRowId(row, 0xb49ca166, &action);
                LocalText keyStorage;
                ECBase::ECString& key = keyStorage.get();
                bool haveKey = table->GetStringByRowId(row, crc, &key);
                if (haveAction && haveKey) {
                    if (action.Left(action.size()-2) == L"TeleportPlayer--DEBUG")
                        continue;
                    InputWord word;
                    mappings->SetKey(action.Left(action.size()-2), (InputWord*)word.Parse((InputWordECBase::ECString*)&key), !(action.Right(2) == L"_0"), false);
                }
            }
            SetPerformActionKeys();
        }
    }
}
