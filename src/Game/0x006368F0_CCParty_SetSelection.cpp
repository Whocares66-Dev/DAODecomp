#include <string>
template<> std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::~basic_string();
template<> std::wstring& std::basic_string<wchar_t>::operator=(const std::wstring&);
#include <vector>
#include "PlayerSteering.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std { template<> class vector<unsigned int> { public: int unk0; unsigned int* first; unsigned int* last; unsigned int* end; unsigned int size(); void push_back(const unsigned int&); }; }
namespace ECBase {
template<class T> struct ECDynArray : std::vector<T> {
 static T s_default;
 void Clear(bool);
 __forceinline unsigned int count() { if (!this->first) return 0; return (this->last-this->first); }
 __forceinline T& checked(unsigned int i) { if (!(i < count())) _invalid_parameter_noinfo(); return this->first[i]; }
 __forceinline T& operator[](unsigned int i) { if (i < count()) return checked(i); return s_default; }
};

}
namespace std {  }
namespace SmartData { template<class T> struct Attribute { int data[4]; int Get(); }; }

class CCCreature { public: char pad0[0x764]; PlayerSteering* playerSteering; char pad1[0xba8-0x768]; ECBase::ECDynArray<unsigned int> triggerSet; void SetLookAtOffset(float,float); void RefreshInputEffectGroups(); };
class CCTrigger { public:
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
virtual void vf10();
virtual void vf11();
virtual void vf12();
virtual void vf13();
virtual void vf14();
virtual void vf15();
virtual void vf16();
virtual void vf17();
virtual void vf18();
virtual void vf19();
virtual void vf20();
virtual void vf21();
virtual void vf22();
virtual void vf23();
virtual void vf24();
virtual void vf25();
virtual void vf26();
virtual void vf27();
virtual void vf28();
virtual void vf29();
virtual void vf30();
virtual void vf31();
virtual void vf32();
virtual void vf33();
virtual void vf34();
virtual void vf35();
virtual void vf36();
virtual void vf37();
virtual void vf38();
virtual void vf39();
virtual void vf40();
virtual void vf41();
virtual void vf42();
virtual void vf43();
virtual void vf44();
virtual void vf45();
virtual void vf46();
virtual void vf47();
virtual void vf48();
virtual void vf49();
virtual void vf50();
virtual void vf51();
virtual void vf52();
virtual void vf53();
virtual void vf54();
virtual void vf55();
virtual void vf56();
virtual void vf57();
virtual void vf58();
virtual void vf59();
virtual void vf60();
virtual void vf61();
virtual void vf62();
virtual void vf63();
virtual void vf64();
virtual void vf65();
virtual void vf66();
virtual void vf67();
virtual void vf68();
virtual void vf69();
virtual void vf70();
virtual void vf71();
virtual void vf72();
virtual void vf73();
virtual void vf74();
virtual void vf75();
virtual void vf76();
virtual void vf77();
virtual void vf78();
virtual void vf79();
virtual void vf80();
virtual void vf81();
virtual void vf82();
virtual void vf83();
virtual void vf84();
virtual void vf85();
virtual void vf86();
virtual void vf87();
virtual void vf88();
virtual void vf89();
virtual void vf90();
virtual void vf91();
virtual void vf92();
virtual void vf93();
virtual void vf94();
virtual void vf95();
virtual void vf96();
virtual void vf97();
virtual void vf98();
virtual void vf99();
virtual void vf100();
virtual void vf101();
virtual void vf102();
virtual void vf103();
virtual void vf104();
virtual void vf105();
virtual void vf106();
virtual void vf107();
virtual void vf108();
virtual void vf109();
virtual void vf110();
virtual void vf111();
virtual void vf112();
virtual void vf113();
virtual void vf114();
virtual void vf115();
virtual void vf116();
virtual void vf117();
virtual void vf118();
virtual void vf119();
virtual void vf120();
virtual void OnEnter(int); virtual void OnExit(int); };
class TutorialControl { public: void SendEvent(int, void*); };
class CCModule { public: char pad[0x498]; TutorialControl* tutorial; };
class CClientExoApp { public: CCCreature* GetCreatureById(unsigned int); CCTrigger* GetTriggerById(unsigned int); CCModule* GetModule(); };
extern CClientExoApp* g_clientExoApp;
class PartyFollow { public: void ResetCatchUp(class CCParty*); };
namespace GUI { class GUIManager { public: static GUIManager* Get(); void PlayGUISound(int, std::wstring*); }; }
class CCParty { public:
 char pad0[0x184]; ECBase::ECDynArray<unsigned int> selectedIds;
 SmartData::Attribute<ECBase::ECDynArray<CCCreature*> > selectedCreatures; char pad1[0x1e8-0x1a4]; SmartData::Attribute<unsigned int> leader; char pad2[0x22c-0x1f8]; PartyFollow* partyFollow;
 void FillSelectedCreatures(SmartData::Attribute<ECBase::ECDynArray<CCCreature*> >*, ECBase::ECDynArray<unsigned int>&, unsigned char);
 unsigned char SetSelection(unsigned int, unsigned char, int);
};
// VC8 used integer-aligned temporary storage for this literal.
class WideLiteralTemporary {
    int storage[sizeof(std::wstring)/sizeof(int)];
public:
    __forceinline explicit WideLiteralTemporary(const wchar_t* const& text) {
        reinterpret_cast<std::wstring*>(storage)->std::basic_string<wchar_t>::basic_string(text);
    }
    __forceinline ~WideLiteralTemporary() { reinterpret_cast<std::wstring*>(storage)->~basic_string(); }
    std::wstring* operator&() { return reinterpret_cast<std::wstring*>(storage); }
};

// FUNCTION: 0x006368F0
unsigned char CCParty::SetSelection(unsigned int id, unsigned char click, int arg) {
 unsigned char result = 0;
 if (selectedIds.count()) {
  if (selectedIds.count() == 1 && selectedIds[0] == id) return 0;
  CCCreature* creature = g_clientExoApp->GetCreatureById(selectedIds[0]);
  if (creature) {
   ECBase::ECDynArray<unsigned int>* triggers = &creature->triggerSet;
   if (triggers) for (unsigned int i=0; i<triggers->size(); ++i) {
    CCTrigger* trigger = g_clientExoApp->GetTriggerById((*triggers)[i]);
    if (trigger) trigger->OnExit(1);
   }
   unsigned int& previous = selectedIds[0]; unsigned int next = id;
   if (previous != (volatile unsigned int&)id) { creature->playerSteering->Reset(); creature->SetLookAtOffset(0.0f,0.0f); }
  }
  selectedIds.Clear(false);
 }
 if (id != (unsigned int)-1) {
  CCCreature* creature = g_clientExoApp->GetCreatureById(id);
  if (creature) {
   selectedIds.push_back(id);
   ECBase::ECDynArray<unsigned int>* triggers = &creature->triggerSet;
   if (triggers) for (unsigned int i=0; i<triggers->size(); ++i) {
    CCTrigger* trigger = g_clientExoApp->GetTriggerById((*triggers)[i]);
    if (trigger) trigger->OnEnter(1);
   }
   result = 1; creature->RefreshInputEffectGroups();
  }
  if (id != (unsigned int)leader.Get() && g_clientExoApp->GetModule() && g_clientExoApp->GetModule()->tutorial)
  { TutorialControl* tutorial = g_clientExoApp->GetModule()->tutorial; tutorial->SendEvent(0x424, 0); }
 }
 FillSelectedCreatures(&selectedCreatures, selectedIds, 0);
 if (partyFollow) partyFollow->ResetCatchUp(this);
 if (result == 1 && click == 1) { WideLiteralTemporary column(L"Click"); GUI::GUIManager::Get()->PlayGUISound(0x2b, &column); }
 return result;
}



