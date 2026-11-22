#include "C2DASource.h"  // verified class header (tools/adopt.py)
#pragma auto_inline(off)
#define throw(...)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef throw
#pragma auto_inline(on)
#pragma inline_depth(0)
// CRules carries an older, shorter C2DASource declaration.
#define C2DASource CRulesC2DASource
#include "CRules.h"  // verified class header (tools/adopt.py)
#undef C2DASource
class CVirtualMachine { public: int StackPopObject(unsigned*); int StackPopInteger(int*); }; extern CVirtualMachine* g_pVirtualMachine;
class CCParty { public: int IsInPartyPool(unsigned); void SetFollowerState(unsigned,int); };
class CCPlayer { public: int pad[22]; CCParty* party; };
class CCCreature { public: int pad[46]; ECBase::ECString name; };
// The verified string header omits the existing narrow-character constructor.
struct NarrowStringConstructor { void FUN_004C4140(const char*); void FUN_004C0DB0(); };
struct NarrowString {
    unsigned storage[sizeof(std::wstring) / sizeof(unsigned)];
    char tail[];
    __forceinline NarrowString(const char* s) { ((NarrowStringConstructor*)storage)->FUN_004C4140(s); }
    __forceinline ~NarrowString() { ((NarrowStringConstructor*)storage)->FUN_004C0DB0(); }
    __forceinline std::wstring& value() { return *(std::wstring*)storage; }
};
struct LocalString { std::wstring text; char tail[]; __forceinline LocalString() {} __forceinline LocalString(const std::wstring& s) : text(s) {} __forceinline ~LocalString() {} __forceinline std::wstring& value() { return text; } };
class CCModule { public: std::wstring GetPartyPicker(); };
class CClientExoApp { public: int pad[52]; CCPlayer* player; CCModule* GetModule(); CCCreature* GetCreatureById(unsigned); }; extern CClientExoApp* g_clientExoApp;
namespace ByName { class GdaStore : public ::GdaStore { public: C2DASource* FindTableByName(const std::wstring*); }; }
extern CRules* g_rules;
extern std::wstring g_partyPickerName;
class OnlineFeatures { public: void SendOnlineTelemetry(int,int,const std::wstring&,int); };
class EclipseGame { public: static EclipseGame* Get(); OnlineFeatures* GetOnlineFeatures(); };
class ScriptCommand { public: int SETFOLLOWERSTATE(int,int); };
// FUNCTION: 0x0065E6E0
int ScriptCommand::SETFOLLOWERSTATE(int,int) {
    unsigned object = -1;
    int state = 0;
    if (!g_pVirtualMachine->StackPopObject(&object)) return -639;
    if (!g_pVirtualMachine->StackPopInteger(&state)) return -639;
    CCPlayer* player = g_clientExoApp->player;
    if (player && player->party) {
        CCParty* party = player->party;
        if (EclipseGame::Get()) {
            int event = 0x4e554c4c;
            if (!state) { if (party->IsInPartyPool(object)) event = 0x464c4556; }
            else { if (!party->IsInPartyPool(object)) event = 0x464a4f4e; }
            std::wstring& (std::wstring::*copy)(const std::wstring&) = &std::wstring::operator=;
            LocalString pickerBuffer(g_partyPickerName);
            std::wstring& picker = pickerBuffer.value();
            if (g_clientExoApp->GetModule()) (picker.*copy)(g_clientExoApp->GetModule()->GetPartyPicker());
            GdaStore* store = g_rules->gdaStore;
            C2DASource* table = static_cast<ByName::GdaStore*>(store)->FindTableByName(&picker);
            CCCreature* creature = g_clientExoApp->GetCreatureById(object);
            if (event != 0x4e554c4c && creature && *(int*)((char*)creature + 0xCC) && creature->name.operator!=((ECBase::ECString*)&NarrowString("player").value()) && table) {
                int count = ((int (__thiscall*)(C2DASource*))(*(void***)table)[5])(table);
                for (int i = 0; i < count; ++i) {
                    std::wstring name;
                    if (table->GetStringByRowId(i,0x88578372,&name) && creature->name == (const ECBase::ECString&)name) {
                        std::wstring part = ((const std::wstring&)name).substr(8u, ~0u);
                        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45,event,part,0);
                        break;
                    }
                }
            }
        }
        party->SetFollowerState(object,state);
    }
    return 0;
}






