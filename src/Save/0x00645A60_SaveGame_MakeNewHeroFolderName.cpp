
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
#define std DirectoryStd
#include "ECFileAccess/DirectoryEntry.h"
#undef std
#define std ECStringStd
#include "ECBase/ECString.h"
#undef std
struct DirectoryEntryValue : ECFileAccess::DirectoryEntry { DirectoryEntryValue(); DirectoryEntryValue(const DirectoryEntryValue&); };
namespace std {
class wstring { public: int unk0; union { wchar_t buf[8]; wchar_t* ptr; } storage; unsigned size, capacity; wstring(); wstring(const wchar_t*); wstring(const char*); wstring(const wstring&); ~wstring(); wstring operator+(const wstring&) const; const wchar_t* c_str() const { return capacity >= 8 ? storage.ptr : storage.buf; } };
template<class A, class B> struct pair { int first[2]; bool second; pair(); };
template<class T> class vector {};
template<class T> class list { public: char data[0x40]; list(DirectoryEntryValue); ~list(); void clear();  };
}
namespace ECBase { template<class T> class ECList { public: T& front(std::pair<int,bool>&); }; }
namespace ECFileAccess { bool FindFiles(const std::wstring&, const std::wstring&, std::vector<DirectoryEntry>&, bool); }
struct StringPlacement {};
__forceinline void* operator new(unsigned int, void* p, StringPlacement) { return p; }
__forceinline DirectoryStd::wstring::wstring() { __assume(this != 0); new (this, StringPlacement()) std::wstring(); }
__forceinline DirectoryStd::wstring::~wstring() { ((std::wstring*)this)->~wstring(); }
__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : unk20(0), unk28(0), unk2C(false) {}
__forceinline DirectoryEntryValue::DirectoryEntryValue() {}
class LocString { public: std::wstring* GetText(); };
class Stub { public: LocString* GetAddress_0xC(); };
class CCObject { public: char pad[0xd4]; Stub nameAttribute; };
class CCParty { public: unsigned GetHero(); };
class CCPlayer { public: char pad0[0x58]; CCParty* unk58; };
class CClientExoApp { public: char pad0[0xD0]; CCPlayer* player; void* GetControlledCreature(); CCParty* GetParty(); CCObject* GetObjectById(unsigned); };
CCParty* CClientExoApp::GetParty() { if (player) return player->unk58; return 0; }
extern CClientExoApp* g_clientExoApp;
class SaveGame { public: static std::wstring __stdcall MakeNewHeroFolderName(); static std::wstring __cdecl PlayersFolder(); };
// FUNCTION: 0x00645A60
std::wstring __stdcall SaveGame::MakeNewHeroFolderName() {
 if (!g_clientExoApp->GetControlledCreature()) return std::wstring(L"");
 CClientExoApp* app = g_clientExoApp;
 CCObject* object = app->GetObjectById(g_clientExoApp->GetParty()->GetHero());
 std::wstring hero(*object->nameAttribute.GetAddress_0xC()->GetText());
 ((ECBase::ECString*)&hero)->RemoveInvalidCharacters(false,false,false);
 if (!hero.size) ((ECBase::ECString*)&hero)->Assign(L"Hero");
 std::wstring folder = PlayersFolder();
 std::list<ECFileAccess::DirectoryEntry> files((DirectoryEntryValue()));
 std::wstring name(hero);
 int counter = 1;
 for (;;) {
 std::pair<int,bool> it;
 ECFileAccess::FindFiles(folder,name,(std::vector<ECFileAccess::DirectoryEntry>&)files,true);
 ((ECBase::ECList<ECFileAccess::DirectoryEntry>*)&files)->front(it);
 if (!it.second) return name;
  files.clear();
  {
  std::wstring path = folder + name;
  ECFileAccess::FindFiles(path,"Saves",(std::vector<ECFileAccess::DirectoryEntry>&)files,true);
  ((ECBase::ECList<ECFileAccess::DirectoryEntry>*)&files)->front(it);
  if (!it.second) {
   files.clear();
   ECFileAccess::FindFiles(path,"*.gff",(std::vector<ECFileAccess::DirectoryEntry>&)files,true);
   ((ECBase::ECList<ECFileAccess::DirectoryEntry>*)&files)->front(it);
   if (!it.second) return name;
  }
  files.clear();
  ECBase::ECString::Format(&name,(unsigned short*)L"%ls%d",hero.c_str(),counter);
  ++counter;
  }
 }
}





