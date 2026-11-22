namespace std {
struct wstring { char pad[0x1c]; ~wstring(); };
template<class T> struct vector { int unk0; T* first; T* last; int unk1; };
}
namespace ECBase { class ECString; template<class T> class ECDynArray { public: static std::wstring s_default; }; }
namespace ECResMan {
class ResMan { public: bool IsRimRegistered(void*); int GetRimLoadState(void*); bool ReleaseSource(void*); bool ReleaseRim(void*); };
ResMan* __cdecl Manager();
}
class RIMTreeManager { public: void SendRimUnloaded(const std::wstring&); };
class Core { public: template<class T> T* VectorAtOrEmpty(unsigned index); };
class RIMTree {
public:
 char pad0[0x48]; std::vector<std::wstring> rimNames; RIMTree* parent; RIMTreeManager* manager;
 bool UpdateUnload();
 static std::wstring MakeRimFileName(const std::wstring& name);
 std::wstring GetRimPath(const std::wstring& name);
};
__forceinline const std::wstring& ElemName(std::vector<std::wstring>* names, unsigned i, int off) {
 unsigned n=names->first ? names->last-names->first : 0;
 if (i < n) return *(std::wstring*)((char*)*(std::wstring* volatile*)&names->first+off);
 return ECBase::ECDynArray<ECBase::ECString>::s_default;
}
// FUNCTION: 0x00A58B00
bool RIMTree::UpdateUnload() {
 bool result = true;
 std::vector<std::wstring>* names = &rimNames;
 unsigned count;
 if (names->first == 0) count = 0;
 else count = (unsigned)(((int)((char*)names->last - (char*)names->first)) / 28);
 unsigned i = 0;
 if (count > 0) {
  do {
   std::wstring name = MakeRimFileName(ElemName(names, i, i * 28));
   if (ECResMan::Manager()->IsRimRegistered(&name) == true) {
    int state = ECResMan::Manager()->GetRimLoadState(&name);
    if (state == 2 || state == 1) {
     manager->SendRimUnloaded(ElemName(names, i, i * 28));
     ECResMan::Manager()->ReleaseRim(&name);
     result = false;
    } else if (state == 3) result = false;
    else if (state == 0) {
     std::wstring path = GetRimPath(*((Core*)names)->VectorAtOrEmpty<std::wstring>(i));
     ECResMan::Manager()->ReleaseSource(&path);
    }
   } else {
    std::wstring path = GetRimPath(ElemName(names, i, i * 28));
    ECResMan::Manager()->ReleaseSource(&path);
   }
  } while (++i < count);
 }
 return result;
}
