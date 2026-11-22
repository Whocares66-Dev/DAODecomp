#include <intrin.h>
namespace std { class wstring { public: int pad[7]; ~wstring(); }; }
namespace ECBase { class ECString : public std::wstring { public: bool operator==(const ECString&); }; }
class String { public: int pad[7]; ECBase::ECString ToLowerAscii(); };
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector { public: int unk0; T* first; T* last;
__forceinline unsigned size() const { return first == 0 ? 0U : (unsigned)(last-first); }
__forceinline T& operator[](unsigned i) { if (!(i<size())) _invalid_parameter_noinfo(); return first[i]; }
}; }
namespace ECBase {
class AddInRecord { public: int pad0[7]; String name; char pad1[0x15e-0x38]; bool unk15e; char pad2; bool unk160; char pad3[0x2a4-0x161]; };
template<class T> class ECDynArray { public: std::vector<T> values; unsigned GetCount(); static T s_default;
__forceinline T& operator[](unsigned i) { if (i < values.size()) return values[i]; return s_default; }
}; }
class ContentManager { public: void Refresh(char,char); };
class OnlineFeatures { public: char pad0[0x6d20]; ContentManager* contentManager; };
class EclipseGame { public: static EclipseGame* Get(); OnlineFeatures* GetOnlineFeatures(); };
class AddInsManager : public ECBase::ECDynArray<ECBase::AddInRecord> { public: void MarkAddInSeen(String* uid, bool quiet); };
// FUNCTION: 0x005F10B0
void AddInsManager::MarkAddInSeen(String* uid, bool quiet) {
 if (!quiet) {
  quiet=false;
  unsigned i=0;
  if(GetCount()>0) {
   do {
    if ((*this)[i].name.ToLowerAscii() == uid->ToLowerAscii()) {
     quiet |= !(*this)[i].unk160;
     (*this)[i].unk160=true;
     (*this)[i].unk15e=true;
    }
    ++i;
   } while(i<GetCount());
   if(quiet) { EclipseGame* game=EclipseGame::Get(); if(game) { OnlineFeatures* of=game->GetOnlineFeatures(); if(of->contentManager) of->contentManager->Refresh(0,0); } }
  }
 }
}


