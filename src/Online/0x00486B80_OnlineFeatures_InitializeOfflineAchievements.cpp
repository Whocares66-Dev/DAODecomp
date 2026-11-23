#define C2DASource CRulesC2DASource
#include "CRules.h"  // verified class header (tools/adopt.py)
#undef C2DASource
#include "C2DASource.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class I, class D, class P> void _Sort(I,I,D,P);
template<class I, class P> __forceinline void sort(I first, I last, P pred) { _Sort(first,last,last-first,pred); }
}
namespace ECBase { template<class T> class ECDynArray: public std::vector<T> { public: static T s_default; void Clear(bool); T* At(unsigned); T* begin() { T* p=this->_Myfirst; if(p>this->_Mylast) _invalid_parameter_noinfo(); return p; } T* finish() { T* p=this->_Mylast; if(this->_Myfirst>p) _invalid_parameter_noinfo(); return p; } __forceinline unsigned size() const { return this->_Myfirst == 0 ? 0 : (unsigned)(this->_Mylast-this->_Myfirst); } __forceinline T& checked(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return this->_Myfirst[i]; } __forceinline T& operator[](unsigned i) { if (i < size()) return checked(i); return s_default; } }; }
// The conversion returns a standard string in caller-provided storage.
class OfflineNarrowString {
 char storage[sizeof(std::string)];
public:
 __forceinline ~OfflineNarrowString() {
  std::string& text = *(std::string*)storage;
  if (text.capacity() >= 16) operator delete((void*)text.c_str());
 }
};
// ABI surface used by this caller; storage comes from the verified string class.
class OfflineString : public ECBase::ECString {
public:
 OfflineString() {}
 OfflineString(const char*);
 ~OfflineString();
 OfflineString& FUN_004C2AB0(const ECBase::ECString&);
 OfflineNarrowString FUN_004C3AE0();
};
class LocalString : public OfflineString { public: char gs[0]; LocalString() {} LocalString(const char* s):OfflineString(s) {} ~LocalString(); };
class OfflineTemporaryString {
 char storage[sizeof(ECBase::ECString)];
 void FUN_004C4140(const char*);
public:
 OfflineTemporaryString(const char* s) { FUN_004C4140(s); }
 ~OfflineTemporaryString();
 const ECBase::ECString& value() const { return *(const ECBase::ECString*)storage; }
};
class LocString { public: LocString(unsigned); ECBase::ECString& GetText(); char storage[0x28]; ~LocString() { ((OfflineString*)(storage+8))->~OfflineString(); } };
extern CRules* g_rules;
class Stub { public: static bool ReturnFalse(); };
class EngineServices { public: static int Get(); static void* GetLog(); };
class ECLog { public: static void __cdecl Log(void*,const wchar_t*,int,unsigned short,const wchar_t*,...); };
namespace Core { template<class T> void VectorClear(T*, bool); }
class OnlineFeatures { public:
 struct Achievement { OfflineString name, group; bool unk38; char pad39[3]; int id, row, unk44; OfflineString a,b,c,d,e; char padd4[0x1c]; OfflineString f; bool unk10c,unk10d; char pad10e[2]; int unk110,unk114; bool unk118; char pad119[3]; int unk11c,unk120; };
 void InitializeOfflineAchievements(); char pad0[0x6eec]; bool unk6eec; char pad6eed[3]; ECBase::ECDynArray<Achievement> achievements; ECBase::ECDynArray<Achievement*> list;
};
template<> void std::vector<OnlineFeatures::Achievement>::resize(unsigned);
template<> void std::vector<OnlineFeatures::Achievement*>::push_back(OnlineFeatures::Achievement* const&);
struct AchievementLess { bool operator()(OnlineFeatures::Achievement*,OnlineFeatures::Achievement*) const; };
// FUNCTION: 0x00486B80
void OnlineFeatures::InitializeOfflineAchievements() {
 C2DASource* table = (C2DASource*)g_rules->gdaStore->FindTable(0x10c);
 if (table) {
  int count=((int (__thiscall*)(C2DASource*))(*(void***)table)[5])(table);
  if(count>400) { LocalString msg; ECBase::ECString::Format(&msg,(unsigned short*)L"InitializeOfflineAchievements(): Error. Too many achievements! (%d > %d). Skipping additional achievements.",count,400); msg.FUN_004C3AE0(); if(!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(),L".\\OnlineFeatures.cpp",0x13de,0,msg.c_str()); count=400; }
  int id=-1, maxid=0;
  int scanRow=0; if(count>0) { do { if(table->GetIntByIndices(scanRow,0,&id) && id>maxid) maxid=id; ++scanRow; } while(scanRow<count);
  if(maxid>=400) { LocalString msg; ECBase::ECString::Format(&msg,(unsigned short*)L"InitializeOfflineAchievements(): Error. Achievement ID is too large! (%d > %d). Skipping additional achievements.",id,400); msg.FUN_004C3AE0(); if(!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(),L".\\OnlineFeatures.cpp",0x13f4,0x2e,msg.c_str()); }
  }
  list.Clear(false);
  ECBase::ECDynArray<Achievement>& items=achievements;
  unsigned achievementCount=items.size();
  if(achievementCount<(unsigned)(maxid+1)) items.resize(maxid+1);
  LocalString name, group, extra;
  int a=-1,b=-1,c=-1,d=-1,e=-1,f=0,g=0,h=1,j=0,k=-1;
  for(int i=0;i<count;i++) {
   if(!table->GetIntByIndices(i,0,&id) || !table->GetStringByRowId(id,0xbb263395,&name) || !table->GetStringByRowId(id,0x781b98a7,&group)) continue;
   table->GetIntByRowId(id,0xa77dbfd8,&a); table->GetIntByRowId(id,0x50a903b6,&b); table->GetIntByRowId(id,0x364dee94,&c); table->GetIntByRowId(id,0xc2ce7b64,&d); table->GetIntByRowId(id,0x04dda99a,&e); table->GetIntByRowId(id,0x6266d022,&f); table->GetStringByRowId(id,0xbcddb871,&extra); table->GetIntByRowId(id,0x40eaea0e,&g); table->GetIntByRowId(id,0xe43d219b,&h); table->GetIntByRowId(id,0x1b551776,&j); table->GetIntByRowId(id,0x931e39a0,&k);
   items[id].id=id; items[id].name.FUN_004C2AB0(name); items[id].group.FUN_004C2AB0(group);
   if(h>=0) {
   if(id < 0 || id >= 400) { LocalString msg; ECBase::ECString::Format(&msg,(unsigned short*)L"InitializeOfflineAchievements(): There was an Achievement.2da error. The 2da contains an Invalid ID (%d)! Skipping achievement",id); msg.FUN_004C3AE0(); } else {
      if(name.size()>=32) { LocalString msg; ECBase::ECString::Format(&msg,(unsigned short*)L"InitializeOfflineAchievements(): There was an Achievement.2da error. AchievementID=%d (%s) in the Achievement.2da is too long (>= 32 characters)! Skipping achievement",id,name.c_str()); msg.FUN_004C3AE0(); }
   else { items.At(id)->row=i; items.At(id)->unk120=k;
   if(group==OfflineTemporaryString("default").value()) items.At(id)->unk38=true;
   items.At(id)->a.FUN_004C2AB0(LocString(a).GetText()); items.At(id)->b.FUN_004C2AB0(LocString(b).GetText()); items.At(id)->c.FUN_004C2AB0(LocString(c).GetText()); items.At(id)->d.FUN_004C2AB0(LocString(d).GetText()); if(e>0) items.At(id)->e.FUN_004C2AB0(LocString(e).GetText());
   items.At(id)->f.FUN_004C2AB0(extra); items.At(id)->unk44=f; if(g) items.At(id)->unk10d=true; else items.At(id)->unk10d=false; if(j) items.At(id)->unk118=true; else items.At(id)->unk118=false;
   if(!unk6eec || items.At(id)->unk110==-1) { items.At(id)->unk10c=false; items.At(id)->unk110=h; items.At(id)->unk114=0; }
   Achievement* p=items.At(id); list.push_back(p);
   }
   }


   } else { items[id].unk110=-1; }
  }
 }
 std::sort(list.begin(),list.finish(),AchievementLess()); unk6eec=true;
}

