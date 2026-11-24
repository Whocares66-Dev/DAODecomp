#include "Stub.h"

#include "ECBase/ECString.h"
#include "ECBase/ECList.h"
#include "ECFileAccess/DirectoryEntry.h"
#include <vector>

// out of line in the exe: the list of directory entries is cleared by a call
template<> void std::list<ECFileAccess::DirectoryEntry>::clear();
// the cursor of ECList::GetFirst is built by a call as well (0x005389F0)
template<> std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair();
// inline here: the entry used as the list's fallback is built in place
__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : unk20(0), unk28(0), unk2C(false) {}

namespace ECFileAccess { bool FindFiles(const ECBase::ECString&, const ECBase::ECString&, std::vector<DirectoryEntry>&, bool); }
class LocString { public: ECBase::ECString* GetText(); };
class CCObject { public: char pad[0xd4]; Stub nameAttribute; };
class CCParty { public: unsigned GetHero(); };
class CCPlayer { public: char pad0[0x58]; CCParty* unk58; };
class CClientExoApp { public: char pad0[0xD0]; CCPlayer* player; void* GetControlledCreature(); CCParty* GetParty(); CCObject* GetObjectById(unsigned); };
CCParty* CClientExoApp::GetParty() { if (player) return player->unk58; return 0; }
extern CClientExoApp* g_clientExoApp;
class SaveGame { public: static ECBase::ECString __stdcall MakeNewHeroFolderName(); static ECBase::ECString __cdecl PlayersFolder(); };
// FUNCTION: 0x00645A60
ECBase::ECString __stdcall SaveGame::MakeNewHeroFolderName() {
 if (!g_clientExoApp->GetControlledCreature()) return ECBase::ECString(L"");
 CClientExoApp* app = g_clientExoApp;
 CCObject* object = app->GetObjectById(g_clientExoApp->GetParty()->GetHero());
 ECBase::ECString hero(*((LocString*)(object->nameAttribute.GetAddress_0xC()))->GetText());
 hero.RemoveInvalidCharacters(false,false,false);
 if (!hero.size()) hero.Assign(L"Hero");
 ECBase::ECString folder = PlayersFolder();
 ECBase::ECList<ECFileAccess::DirectoryEntry> files((ECFileAccess::DirectoryEntry()));
 ECBase::ECString name(hero);
 int counter = 1;
 for (;;) {
 ECBase::ECList<ECFileAccess::DirectoryEntry>::Cursor it;
 ECFileAccess::FindFiles(folder,name,reinterpret_cast<std::vector<ECFileAccess::DirectoryEntry>&>(files),true);
 files.front(&it);
 if (!it.second) return name;
  files.clear();
  {
  ECBase::ECString path = folder + name;
  ECFileAccess::FindFiles(path,"Saves",reinterpret_cast<std::vector<ECFileAccess::DirectoryEntry>&>(files),true);
  files.front(&it);
  if (!it.second) {
   files.clear();
   ECFileAccess::FindFiles(path,"*.gff",reinterpret_cast<std::vector<ECFileAccess::DirectoryEntry>&>(files),true);
   files.front(&it);
   if (!it.second) return name;
  }
  files.clear();
  ECBase::ECString::Format(&name,L"%ls%d",hero.c_str(),counter);
  ++counter;
  }
 }
}
