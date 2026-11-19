namespace std { class wstring { public: wchar_t pad[14]; wstring(); wstring(const wstring&); wstring(const char*); ~wstring(); wstring& operator=(const wstring&); wstring substr(unsigned, unsigned = -1) const; }; }
namespace ECBase { class ECString { public: int pad[5]; bool operator!=(const std::wstring&); bool operator==(const std::wstring&); }; }
class CVirtualMachine { public: int StackPopObject(unsigned*); int StackPopInteger(int*); }; extern CVirtualMachine* g_pVirtualMachine;
class CCParty { public: int IsInPartyPool(unsigned); void SetFollowerState(unsigned,int); };
class CCPlayer { public: int pad[22]; CCParty* party; };
class CCCreature { public: int pad[46]; ECBase::ECString name; int unkCC; };
class CCModule { public: std::wstring GetPartyPicker(); };
class CClientExoApp { public: int pad[52]; CCPlayer* player; CCModule* GetModule(); CCCreature* GetCreatureById(unsigned); }; extern CClientExoApp* g_clientExoApp;
class C2DASource { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual int vf14(); virtual void vf18(); virtual void vf1C(); virtual bool vf20(int,unsigned,std::wstring*); };
class GdaStore { public: C2DASource* FindTableByName(const std::wstring*); }; class CRules { public: int pad; GdaStore* gdaStore; }; extern CRules* g_rules;
extern std::wstring g_partyPickerName;
class ScriptBackend { public: void ForScript_SendOnlineTelemetry(int,int,const std::wstring&,int); };
class EclipseGame { public: static EclipseGame* Get(); ScriptBackend* GetOnlineFeatures(); };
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
            std::wstring picker(g_partyPickerName);
            if (g_clientExoApp->GetModule()) picker = g_clientExoApp->GetModule()->GetPartyPicker();
            GdaStore* store = g_rules->gdaStore;
            C2DASource* table = store->FindTableByName(&picker);
            CCCreature* creature = g_clientExoApp->GetCreatureById(object);
            if (event != 0x4e554c4c && creature && creature->unkCC && creature->name != "player" && table) {
                int count = table->vf14();
                for (int i = 0; i < count; ++i) {
                    std::wstring name;
                    if (table->vf20(i,0x88578372,&name) && creature->name == name) {
                        std::wstring part = name.substr(8);
                        EclipseGame::Get()->GetOnlineFeatures()->ForScript_SendOnlineTelemetry(0x47414d45,event,part,0);
                        break;
                    }
                }
            }
        }
        party->SetFollowerState(object,state);
    }
    return 0;
}





