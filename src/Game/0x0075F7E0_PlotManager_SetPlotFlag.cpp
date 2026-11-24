extern "C" void __cdecl _invalid_parameter_noinfo();
#include <windows.h>
#include "ECBase/ECString.h"
// These headers carry independent legacy dependency declarations.
#define _interlockedbittestandset intrin_bittestandset
#define _interlockedbittestandreset intrin_bittestandreset
#include "Gff4/StructReader.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "CRules.h"
#include "C2DASource.h"
#define CClientExoApp ResourceClientExoApp
#define g_clientExoApp g_resourceClientExoApp
#define Stub ResourceStub
#include "Resources.h"
#undef Stub
#undef g_clientExoApp
#undef CClientExoApp
inline Resources::~Resources() { Release(); }
class LocString {
    public:
    int unk0, stringId;
    ECBase::ECString text;
    unsigned char tlkFlag,hasText,isLiteral,pad27;
    ECBase::ECString* GetText();
    bool HasText();
    void SetText(const wchar_t*);
};
namespace ECBase {
    template<class T> struct ECDynArray {
        T* first;
        T* last;
        static T s_default;
        unsigned size() const {
            return first==0 ? 0 : (unsigned)(last-first);
        }
        T& vec_at(unsigned i) {
            if (!(i<size())) _invalid_parameter_noinfo();
            return first[i];
        }
        T& operator[](unsigned i) {
            if(i<size()) return vec_at(i);
            return s_default;
        }
    };
}
class Journal {
    public:
    ECBase::ECString GetStoryPlotResRef();
    void SetStoryText(LocString*);
    void AddPlotDestination(const ECBase::ECString&,const ECBase::ECString&,bool);
    void RemovePlotDestination(const ECBase::ECString&,const ECBase::ECString&);
    bool IsInPlotGroups(void*);
    bool IsInPlotList(const ECBase::ECString&);
    bool IsInCompletedPlots(const ECBase::ECString&);
    void UpdateCodexEntry(void*,int,void*,bool,bool,bool);
    void AddEntry(const ECBase::ECString&,const LocString&,const LocString&,const ECBase::ECString&,const ECBase::ECString&,const ECBase::ECString&);
    void UpdateEntry(const ECBase::ECString&,const LocString&,const LocString&,const ECBase::ECString&,const ECBase::ECString&,const ECBase::ECString&,const ECBase::ECString&,const bool&,const bool&);
    void CompletePlot(void*,bool);
};
class Notifications {
    public:
    void AddUberQuestAlert(void*,void*,int);
    void AddJournalAlert(unsigned,unsigned,bool,unsigned);
};
class CCParty {
    public:
    int pad[0x330/4];
    Notifications notifications;
};
class TutorialControl {
    public:
    void AddTutorial(ECBase::ECString,int);
};
class CCModule {
    public:
    int pad[0x498/4];
    TutorialControl* tutorial;
    TutorialControl* GetTutorialControl() {
        return tutorial;
    }
};
class CClientExoApp {
    public:
    Journal* GetJournal();
    CCParty* GetParty();
    CCModule* GetModule();
};
extern CClientExoApp* g_clientExoApp;
class Stub {
    public:
    bool GetByte_0xC();
};
class CClientOptions {
    public:
    int pad[0x98/4];
    Stub option;
};
extern CClientOptions* g_ClientOptions;
extern CRules* g_rules;
class StringTemporary {
    int storage[7];
    public:
    __forceinline StringTemporary(const wchar_t* const& text) {
        reinterpret_cast<ECBase::ECString*>(storage)->ECBase::ECString::ECString(text);
    }
    __forceinline ~StringTemporary() {
        reinterpret_cast<ECBase::ECString*>(storage)->ECBase::ECString::~ECString();
    }
    __forceinline operator const ECBase::ECString&() const {
        return *reinterpret_cast<const ECBase::ECString*>(storage);
    }
};
class Plots {
    public:
    void* data;
    int size;
    Plots(void* d,int s):data(d),size(s) {
    }
    Gff4::StructReader* FindFlagStruct(Gff4::StructReader*,unsigned,int);
    bool HasFlag(unsigned i,int f) {
        bool result=false;
        Gff4::StructReader reader;
        result=FindFlagStruct(&reader,i,f)->dataPtr!=0;
        return result;
    }
    const wchar_t* GetPlotScript(unsigned);
    const wchar_t* GetPlotGuid(unsigned);
    const wchar_t* GetPlotTemplateResRef(unsigned);
    int GetPlotEntryType(unsigned);
    int GetPlotPriority(unsigned);
    int GetFlagAssistCount(unsigned,int);
    ECBase::ECString GetFlagAssistTag(unsigned,int,unsigned);
    bool GetFlagAssistAdvancesPlot(unsigned,int,unsigned);
    const wchar_t* GetFlagAreaLocationTag(unsigned,int);
    LocString GetFlagJournalText(unsigned,int);
    bool GetFlagEndsPlot(unsigned,unsigned);
    const wchar_t* GetFlagOfferID(unsigned,int);
    ECBase::ECString GetParentPlot(unsigned);
    LocString GetPlotName(unsigned);
    bool GetStoredFlag(const unsigned*,unsigned);
    void SetStoredFlag(unsigned*,unsigned,bool);
    bool RunPlotScript(int,const ECBase::ECString&,const ECBase::ECString&,const ECBase::ECString&,int,int,int,unsigned char,unsigned char);
    bool IsCodexType(int);
    bool IsTutorialType(int);
};
struct PlotEntry {
    unsigned resource, index, words[4];
};
class PlotManager {
    public:
    int pad[0x60/4];
    ECBase::ECDynArray<Resources> resources;
    PlotEntry* FindPlot(void*);
    bool HasFlag(void*,int);
    void SetPlotFlag(void*,int,bool,bool,unsigned);
};
// FUNCTION: 0x0075F7E0
void PlotManager::SetPlotFlag(void* guid,int flag,bool value,bool callScript,unsigned owner) {
    bool old;
    Journal* journal=g_clientExoApp->GetJournal();
    PlotEntry* entry=FindPlot(guid);
    if (!entry || entry->resource == (unsigned)-1) return;
    unsigned index=entry->resource;
    Resources resource(resources[index]);
    Plots plots(resource.Data(),resource.Size());
    if (!plots.HasFlag(entry->index,flag)) return;
    const wchar_t* script=plots.GetPlotScript(entry->index);
    const wchar_t* plotGuid=plots.GetPlotGuid(entry->index);
    ECBase::ECString resref(plots.GetPlotTemplateResRef(entry->index));
    int type=plots.GetPlotEntryType(entry->index);
    int priority=plots.GetPlotPriority(entry->index);
    old=((Plots*)this)->GetStoredFlag(entry->words,flag);
    if (flag>127) {
        if (script && *script) ((Plots*)this)->RunPlotScript(27,StringTemporary(script),resref,StringTemporary(plotGuid),type,flag,owner,value,0);
    }
    else {
        if (script && *script && callScript) ((Plots*)this)->RunPlotScript(27,StringTemporary(script),resref,StringTemporary(plotGuid),type,flag,owner,value,old);
        if(value) {
            int count=plots.GetFlagAssistCount(entry->index,flag);
            for(int i=0;i<count;++i) {
                ECBase::ECString tag=plots.GetFlagAssistTag(entry->index,flag,i);
                if(plots.GetFlagAssistAdvancesPlot(entry->index,flag,i)) journal->AddPlotDestination(tag,StringTemporary(plots.GetPlotGuid(entry->index)),true);
                else journal->RemovePlotDestination(tag,StringTemporary(plots.GetPlotGuid(entry->index)));
            }
        }
        ((Plots*)this)->SetStoredFlag(entry->words,flag,value);
    }
    if(value) {
        if(type==2) {
            ECBase::ECString story(plots.GetPlotTemplateResRef(entry->index));
            if (((ECBase::ECString&)story)==(ECBase::ECString&)journal->GetStoryPlotResRef()) {
                LocString text=plots.GetFlagJournalText(entry->index,flag);
                journal->SetStoryText(&text);
            }
        }
        if(value!=old) {
            ECBase::ECString area(plots.GetFlagAreaLocationTag(entry->index,flag));
            LocString text=plots.GetFlagJournalText(entry->index,flag);
            bool normal=true;
            if(type==12) {
                C2DASource* table=(C2DASource*)g_rules->gdaStore->FindTable(0x74);
                if(table) {
                    // vf14 is the legacy row-count query; its header return is incomplete.
                    typedef int (__thiscall *RowCountQuery)(C2DASource*);
                    int count=reinterpret_cast<RowCountQuery>((*reinterpret_cast<void***>(table))[5])(table);
                    for(int i=0;i<count;++i) {
                        ECBase::ECString s;
                        int n;
                        if(table->GetStringByRowIndex(i,0x67cf4c46,&s) && ((ECBase::ECString&)resref)==(ECBase::ECString&)s && (n=0,table->GetIntByRowIndex(i,0x9623699d,&n)) && n==flag) normal=false;
                    }
                }
            }
            if(type==1 || (type==12 && normal)) {
                ECBase::ECString parent=plots.GetParentPlot(entry->index);
                LocString name=plots.GetPlotName(entry->index);
                ECBase::ECString offer(plots.GetFlagOfferID(entry->index,flag));
                if(name.GetText()->empty()) name.SetText((const wchar_t*)&resref);
                bool group=parent.empty() || journal->IsInPlotGroups(&parent);
                bool alerted=false;
                bool ends=plots.GetFlagEndsPlot(entry->index,flag);
                if(!journal->IsInPlotList(resref) && group && type!=12 && (priority==1 || priority==0) && text.HasText() && !ends) {
                    CCParty* party=g_clientExoApp->GetParty();
                    party->notifications.AddUberQuestAlert(&resref,name.GetText(),priority);
                    alerted=true;
                }
                if(group || journal->IsInPlotList(parent)) {
                    if(text.HasText()) {
                        journal->UpdateEntry(resref,name,text,parent,area,offer,StringTemporary(L""),false,true);
                        if(!alerted && !ends && !journal->IsInCompletedPlots(resref)) {
                            CCParty* party=g_clientExoApp->GetParty();
                            party->notifications.AddJournalAlert((unsigned)&resref,(unsigned)name.GetText(),false,0);
                        }
                    }
                    if(ends) {
                        if(journal->IsInPlotList(resref)) {
                            CCParty* party=g_clientExoApp->GetParty();
                            party->notifications.AddJournalAlert((unsigned)&resref,(unsigned)name.GetText(),group,0);
                        }
                        journal->CompletePlot(&resref,true);
                    }
                }
                else if(text.HasText()) journal->AddEntry(resref,name,text,parent,area,offer);
            }
            else if(((Plots*)this)->IsCodexType(type) && text.HasText()) {
                bool notify=!((Plots*)this)->IsTutorialType(type);
                bool uber=priority==1 || priority==0;
                journal->UpdateCodexEntry(&resref,flag,&text,true,notify,uber);
            }
            if(((Plots*)this)->IsTutorialType(type)) {
                if(g_ClientOptions->option.GetByte_0xC()) g_clientExoApp->GetModule()->GetTutorialControl()->AddTutorial(*(ECBase::ECString*)guid,flag);
                if(HasFlag(guid,flag+1)) SetPlotFlag(guid,flag+1,true,false,-1);
            }
        }
    }
}
