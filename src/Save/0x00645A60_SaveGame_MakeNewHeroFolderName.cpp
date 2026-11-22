__forceinline void* __cdecl operator new(unsigned int, void* p) { return p; }
namespace std {
class wstring { public: int unk0; union { wchar_t buf[8]; wchar_t* ptr; } storage; unsigned size, capacity; wstring(); wstring(const wchar_t*); wstring(const char*); wstring(const wstring&); ~wstring(); wstring operator+(const wstring&) const; const wchar_t* c_str() const { return capacity >= 8 ? storage.ptr : storage.buf; } };
template<class A, class B> struct pair { int first[2]; bool second; pair(); };
template<class T> class vector {};
template<class T> class list { public: char data[0x40]; list(T); ~list(); void clear(); T& front(std::pair<int,bool>&); };
}
class ECFileAccess { public: struct DirectoryEntry { std::wstring name; int unk1C; unsigned __int64 unk20; unsigned unk28; bool unk2C; DirectoryEntry() : unk20(0), unk28(0), unk2C(false) {} }; static bool FindFiles(const std::wstring&, const std::wstring&, std::vector<DirectoryEntry>&, bool); };
namespace ECBase {
class ECString { public: std::wstring text; bool RemoveInvalidCharacters(bool,bool,bool); void Assign(const wchar_t*); static void __cdecl Format(std::wstring*, const wchar_t*, ...); };
}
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
 std::list<ECFileAccess::DirectoryEntry> files((ECFileAccess::DirectoryEntry()));
 std::wstring name(hero);
 int counter = 1;
 for (;;) {
 std::pair<int,bool> it;
 ECFileAccess::FindFiles(folder,name,(std::vector<ECFileAccess::DirectoryEntry>&)files,true);
 files.front(it);
 if (!it.second) return name;
  files.clear();
  {
  std::wstring path = folder + name;
  ECFileAccess::FindFiles(path,"Saves",(std::vector<ECFileAccess::DirectoryEntry>&)files,true);
  files.front(it);
  if (!it.second) {
   files.clear();
   ECFileAccess::FindFiles(path,"*.gff",(std::vector<ECFileAccess::DirectoryEntry>&)files,true);
   files.front(it);
   if (!it.second) return name;
  }
  files.clear();
  ECBase::ECString::Format(&name,L"%ls%d",hero.c_str(),counter);
  ++counter;
  }
 }
}
