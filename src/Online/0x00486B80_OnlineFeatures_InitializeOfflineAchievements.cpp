extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class string { public: int pad; union { char buf[16]; char* ptr; } storage; unsigned size, capacity; ~string() { if (capacity >= 16) operator delete(storage.ptr); } };
class wstring { public: int pad; union { wchar_t buf[8]; wchar_t* ptr; } storage; unsigned size, capacity; wstring(); wstring(const char*); ~wstring(); wstring& operator=(const wstring&); string FUN_004C3AE0(); const wchar_t* c_str() const { const wchar_t* result=storage.ptr; if(capacity<8) result=storage.buf; return result; } };
template<class T> class vector { public: int pad; T* first; T* last; T* end; T* begin() { T* p=first; if(p>last) _invalid_parameter_noinfo(); return p; } T* finish() { T* p=last; if(first>p) _invalid_parameter_noinfo(); return p; } void resize(unsigned); void push_back(const T&); };
template<class I, class D, class P> void _Sort(I,I,D,P);
template<class I, class P> __forceinline void sort(I first, I last, P pred) { _Sort(first,last,last-first,pred); }
}
namespace ECBase { class ECString: public std::wstring { public: ECString() {} ECString(const char* s):std::wstring(s) {} bool operator==(const ECString&); static void __cdecl Format(void*, const wchar_t*, ...); }; template<class T> class ECDynArray: public std::vector<T> { public: static T s_default; void Clear(bool); T* At(unsigned); __forceinline unsigned size() const { return this->first == 0 ? 0 : (unsigned)(this->last-this->first); } __forceinline T& checked(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return this->first[i]; } __forceinline T& operator[](unsigned i) { if (i < size()) return checked(i); return s_default; } }; }
class LocString { public: LocString(unsigned); std::wstring& GetText(); int stringId, unk4; std::wstring text; int unk24; };
class C2DASource { public: virtual void f0(); virtual void f4(); virtual void f8(); virtual void fc(); virtual void f10(); virtual int GetRowCount(); virtual void f18(); virtual void f1c(); virtual bool GetStringByRowId(int,unsigned,ECBase::ECString*); virtual void f24(); virtual bool GetIntByRowId(int,unsigned,int*); virtual void f2c(); virtual void f30(); virtual void f34(); virtual bool GetIntByIndices(int,int,int*); };
class GdaStore { public: C2DASource* FindTable(unsigned); };
class CRules { public: int pad; GdaStore* gdaStore; }; extern CRules* g_rules;
class Stub { public: static bool ReturnFalse(); };
class EngineServices { public: static int Get(); static void* GetLog(); };
class ECLog { public: static void __cdecl Log(void*,const wchar_t*,int,unsigned short,const wchar_t*,...); };
namespace Core { template<class T> void VectorClear(T*, bool); }
class OnlineFeatures { public:
 struct Achievement { std::wstring name, group; bool unk38; char pad39[3]; int id, row, unk44; std::wstring a,b,c,d,e; char padd4[0x1c]; std::wstring f; bool unk10c,unk10d; char pad10e[2]; int unk110,unk114; bool unk118; char pad119[3]; int unk11c,unk120; };
 void InitializeOfflineAchievements(); char pad0[0x6eec]; bool unk6eec; char pad6eed[3]; ECBase::ECDynArray<Achievement> achievements; ECBase::ECDynArray<Achievement*> list;
};
struct AchievementLess { bool operator()(OnlineFeatures::Achievement*,OnlineFeatures::Achievement*) const; };
// FUNCTION: 0x00486B80
void OnlineFeatures::InitializeOfflineAchievements() {
 C2DASource* table = g_rules->gdaStore->FindTable(0x10c);
 if (table) {
  int count=table->GetRowCount();
  if(count>400) { ECBase::ECString msg; ECBase::ECString::Format(&msg,L"InitializeOfflineAchievements(): Error. Too many achievements! (%d > %d). Skipping additional achievements.",count,400); msg.FUN_004C3AE0(); if(!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(),L".\\OnlineFeatures.cpp",0x13de,0,msg.c_str()); count=400; }
  int id=-1, maxid=0;
  int scanRow=0; if(count>0) { do { if(table->GetIntByIndices(scanRow,0,&id) && id>maxid) maxid=id; ++scanRow; } while(scanRow<count);
  if(maxid>=400) { ECBase::ECString msg; ECBase::ECString::Format(&msg,L"InitializeOfflineAchievements(): Error. Achievement ID is too large! (%d > %d). Skipping additional achievements.",id,400); msg.FUN_004C3AE0(); if(!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(),L".\\OnlineFeatures.cpp",0x13f4,0x2e,msg.c_str()); }
  }
  list.Clear(false);
  ECBase::ECDynArray<Achievement>& items=achievements;
  unsigned achievementCount=items.size();
  if(achievementCount<(unsigned)(maxid+1)) items.resize(maxid+1);
  ECBase::ECString name, group, extra;
  int a=-1,b=-1,c=-1,d=-1,e=-1,f=0,g=0,h=1,j=0,k=-1;
  for(int i=0;i<count;i++) {
   if(!table->GetIntByIndices(i,0,&id) || !table->GetStringByRowId(id,0xbb263395,&name) || !table->GetStringByRowId(id,0x781b98a7,&group)) continue;
   table->GetIntByRowId(id,0xa77dbfd8,&a); table->GetIntByRowId(id,0x50a903b6,&b); table->GetIntByRowId(id,0x364dee94,&c); table->GetIntByRowId(id,0xc2ce7b64,&d); table->GetIntByRowId(id,0x04dda99a,&e); table->GetIntByRowId(id,0x6266d022,&f); table->GetStringByRowId(id,0xbcddb871,&extra); table->GetIntByRowId(id,0x40eaea0e,&g); table->GetIntByRowId(id,0xe43d219b,&h); table->GetIntByRowId(id,0x1b551776,&j); table->GetIntByRowId(id,0x931e39a0,&k);
   items[id].id=id; items[id].name=name; items[id].group=group;
   if(h>=0) {
   if(id < 0 || id >= 400) { ECBase::ECString msg; ECBase::ECString::Format(&msg,L"InitializeOfflineAchievements(): There was an Achievement.2da error. The 2da contains an Invalid ID (%d)! Skipping achievement",id); msg.FUN_004C3AE0(); } else {
      if(name.size>=32) { ECBase::ECString msg; ECBase::ECString::Format(&msg,L"InitializeOfflineAchievements(): There was an Achievement.2da error. AchievementID=%d (%s) in the Achievement.2da is too long (>= 32 characters)! Skipping achievement",id,name.c_str()); msg.FUN_004C3AE0(); }
   else { items.At(id)->row=i; items.At(id)->unk120=k;
   if(group==ECBase::ECString("default")) items.At(id)->unk38=true;
   items.At(id)->a=LocString(a).GetText(); items.At(id)->b=LocString(b).GetText(); items.At(id)->c=LocString(c).GetText(); items.At(id)->d=LocString(d).GetText(); if(e>0) items.At(id)->e=LocString(e).GetText();
   items.At(id)->f=extra; items.At(id)->unk44=f; if(g) items.At(id)->unk10d=true; else items.At(id)->unk10d=false; if(j) items.At(id)->unk118=true; else items.At(id)->unk118=false;
   if(!unk6eec || items.At(id)->unk110==-1) { items.At(id)->unk10c=false; items.At(id)->unk110=h; items.At(id)->unk114=0; }
   Achievement* p=items.At(id); list.push_back(p);
   }
   }


   } else { items[id].unk110=-1; }
  }
 }
 std::sort(list.begin(),list.finish(),AchievementLess()); unk6eec=true;
}

