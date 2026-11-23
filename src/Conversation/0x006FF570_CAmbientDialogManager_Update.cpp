#include <string>
template<> std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::~basic_string();
template<> std::wstring& std::basic_string<wchar_t>::operator=(const std::wstring&);
#include <string.h>
#include <vector>
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#include "CGameObject.h"  // verified class header (tools/adopt.py)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#define DAO_ADOPT_AREA_LOAD_TYPES
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "AmbientDialogEntry.h"
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#undef DAO_ADOPT_AREA_LOAD_TYPES
void __cdecl _invalid_parameter_noinfo();
void operator delete(void*) throw();
namespace std {

template<class T> class list { public:
 struct Node { Node* next; Node* prev; unsigned first; T second; };
 int unk; Node* head; unsigned count;
 void _Tidy() throw(); ~list() throw(){_Tidy();}
};
}
namespace std {
template<> __forceinline vector<list<AmbientDialogEntry*>::Node*>::~vector() throw() { if(_Myfirst) operator delete(_Myfirst); _Myfirst=0;_Mylast=0;_Myend=0; }
}
namespace stdext {
struct HashEmpty { HashEmpty(){} }; struct HashAlloc { HashAlloc(){} };
template<class K,class V> class _Hash { public:
 typedef typename std::list<V>::Node Node;
 typedef std::list<V> List;
 struct iterator {
 List* owner; Node* node;
 iterator():owner(0),node(0){}
 iterator(List* o,Node* n):owner(o),node(n){}
 iterator& operator=(const iterator& x){memcpy(this,&x,sizeof(*this));return *this;}
 iterator(const iterator& x){memcpy(this,&x,sizeof(*this));}
 Node* operator->() const {if(!owner) _invalid_parameter_noinfo(); if(node==owner->head) _invalid_parameter_noinfo(); return node;}
 iterator& operator++(){if(!owner) _invalid_parameter_noinfo(); if(node==owner->head) _invalid_parameter_noinfo(); node=node->next; return *this;}
 bool operator!=(const iterator& x) const {if(!owner || owner!=x.owner) _invalid_parameter_noinfo(); return node!=x.node;}
 };
 int unk; List list; std::vector<Node*> buckets; unsigned mask, maxidx;
 __forceinline ~_Hash() throw() {}
 __declspec(noinline) _Hash(const HashEmpty& = HashEmpty(), const HashAlloc& = HashAlloc()){Initialize();}
 void Initialize();
 
 iterator begin(){return iterator(&list,list.head->next);} iterator finish(){return iterator(&list,list.head);} bool empty(){return list.count==0;}
};
template<class K,class V> class hash_map: public _Hash<K,V> { public:
 void _Copy(const hash_map&);
 iterator lower_bound(const K& key);
 hash_map():_Hash<K,V>(HashEmpty(),HashAlloc()) {}
 __forceinline ~hash_map() throw() {}
 hash_map& operator=(const hash_map& x) { if(this!=&x) _Copy(x); return *this; }
};
}
namespace ECBase {
template<class K,class V> class ECHashMap:public stdext::hash_map<K,V>{public:
 typedef stdext::hash_map<K,V> Base;
 K defaultKey; V defaultValue;
 ECHashMap(): defaultKey(0),defaultValue(0){}
 __forceinline ~ECHashMap() throw() {}
 ECHashMap& operator=(const ECHashMap& x) { Base::operator=(x); return *this; }
 struct iterator {
  typename Base::iterator position; bool valid;
  iterator():valid(false){}
  V& Value(ECHashMap* parent) const { return valid?position->second:parent->defaultValue; }
  const K& Key(ECHashMap* parent) const {return valid?position->first:parent->defaultKey;}
  void Next(ECHashMap* parent) {if(valid){++position;if(!(position!=parent->finish()))valid=false;}}
 };
 bool First(iterator& it){if(this->empty()){it.valid=false;return false;}it.position=this->begin();it.valid=true;return true;}
 __forceinline bool Contains(const K& key){if(this->empty())return false; typename Base::List* owner=&this->list; typename Base::Node* last=owner->head; typename Base::iterator found=this->lower_bound(key); if(!found.owner || found.owner!=owner)_invalid_parameter_noinfo();if(found.node!=last)return true;return false;}
};
template<class T> class ECDynArray {public: char unk; T* first; T* last; T* end; void SwapRemoveAt(unsigned);
 unsigned size() const {return first==0?0:unsigned(last-first);}
 bool empty()const{return size()==0;}
 T& operator[](unsigned n){if(!empty()){if(!(n<size()))_invalid_parameter_noinfo();return first[n];}return defaultValue;}
 static T defaultValue;
}; }
class AnimBase {public: bool HasVoice(); bool IsVoiceFinished();};
#define V(n) virtual void vf##n();
class CCObject {public: V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39) V(40) V(41) V(42) V(43) virtual void vf44(int,float,float,int); char pad[0x6c]; __forceinline SEffectsHolder* Effects() { return reinterpret_cast<SEffectsHolder*>((char*)this + 0x70); }};
class PausedFlag {public: char pad[12]; bool value; __declspec(noinline) bool GetByte_0xC() const {return value;}};
class GameMode {public: V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) virtual bool ReturnFalse_54();};
class GameModeController {public: char pad[0x74]; GameMode* currentModeObject; __forceinline bool CanUpdate(){return currentModeObject->ReturnFalse_54();}};
class CClientExoApp {public: char pad[0xd8]; PausedFlag pausedFlag; char pad2[0x114-0xd8-sizeof(PausedFlag)]; GameModeController* gameModeController; CGameObject* GetGameObjectById(int);};
extern CClientExoApp* g_clientExoApp;
namespace GUI {class GUIFloatyLayer {public: void RemoveFloaty(unsigned int*);};} class FloatyLayer:public GUI::GUIFloatyLayer {public: static FloatyLayer* Get();};
class Conversation {public: Conversation(); bool Open(unsigned,unsigned,void*); bool Start(); bool PlayStartLine(); bool Advance(int); char pad[0x40]; int startStrref; char pad2[0xa0-0x44];};
class SavedBark {public: unsigned owner,other; std::wstring name; int strref;};
typedef ECBase::ECHashMap<unsigned,AmbientDialogEntry*> Map;
class CAmbientDialogManager {public: bool gateWasShut; char pad[3]; ECBase::ECHashMap<unsigned,AmbientDialogEntry*> entries; ECBase::ECDynArray<SavedBark*> savedBarks; static CAmbientDialogManager* s_instance; static __declspec(noinline) CAmbientDialogManager* Get(){return s_instance;} void ResetEntryTimers(); bool PlayLine(void*); void EndEntry(unsigned,bool); void Update(float); __forceinline bool UpdateGate(CClientExoApp* app){if(!app->pausedFlag.GetByte_0xC() && g_clientExoApp->gameModeController->CanUpdate()){gateWasShut=false;return true;} if(!gateWasShut) ResetEntryTimers(); gateWasShut=true; return false;}};
// FUNCTION: 0x006FF570
void CAmbientDialogManager::Update(float dt) {
 CClientExoApp* app=g_clientExoApp;
 if(!UpdateGate(app)) return;
 {

  Map copy;
  copy=Get()->entries;
  Map::iterator it;
  if (copy.First(it)) {
   do {
    const unsigned& key=it.Key(&copy);
    if (Get()->entries.Contains(key)) {
     AmbientDialogEntry* entry=it.Value(&copy);
     if(entry) {
      if(entry->armed) { if(entry->IsReady() && !PlayLine(entry)) EndEntry(entry->owner,false); }
      else {
       entry->timer-=dt;
       CGameObject* gameObject=g_clientExoApp->GetGameObjectById(entry->speaker);
       CCObject* object; if(!gameObject) object=0; else object=reinterpret_cast<CCObject*>(gameObject->vf18());
       if(entry->timer<=0.0f) {
        if(object) { AnimBase* anim=reinterpret_cast<AnimBase*>(object->Effects()->GetAnimation()); if(anim->HasVoice() && !anim->IsVoiceFinished()) goto nextEntry; }
        FloatyLayer::Get()->RemoveFloaty((unsigned*)entry->floatyId); entry->floatyId=-1;
        if(entry->revertAnim && gameObject) object->vf44(1,1.0f,-2.0f,1);
        if(!entry->conversation->Advance(-1)) EndEntry(entry->owner,false);
       }
      }
     }
    }
nextEntry:
    _ReadWriteBarrier();
    it.Next(&copy);
   } while(it.valid);
  }
  while(!savedBarks.empty()) {
   Conversation* c=0;
   SavedBark* bark=savedBarks[0];
   if(bark) { c=new Conversation; if(c && c->Open(bark->owner,bark->other,&bark->name)) { c->startStrref=bark->strref; c->Start(); c->PlayStartLine(); } delete bark; }
   savedBarks.SwapRemoveAt(0);
  }
 }
}

