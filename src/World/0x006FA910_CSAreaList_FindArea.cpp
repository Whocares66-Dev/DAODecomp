#include <windows.h>
namespace std {
class wstring {
public:
 int allocator; union { wchar_t buf[8]; wchar_t* ptr; } data; unsigned size_, cap_;
 wstring(); ~wstring(); wstring& operator=(const wstring&);
};
}
namespace ECBase {
class ECString {
public:
 std::wstring text;
 ECString FUN_004C3BC0();
 bool operator==(const ECString&);
};
template<class T> class ECDynArray {
public:
 int unk0; T* first; T* last; int unkC;
 static T s_default;
 int size() const { return first == 0 ? 0 : last-first; }
};
}
class String : public ECBase::ECString {
public:
 ECBase::ECString ToUpperAscii();
};
class CCArea { public: char pad0[0x180];
 String name; };
class CClientExoApp { public: unsigned GetAreaById(unsigned); };
extern CClientExoApp* g_clientExoApp;
class CSAreaList {
public:
 class Entry { public: unsigned id; int pad[17]; };
 int pad0[0x2d]; ECBase::ECDynArray<Entry> entries;
 unsigned FindArea(ECBase::ECString* param);
};
// FUNCTION: 0x006FA910
unsigned CSAreaList::FindArea(ECBase::ECString* param)
{
 CClientExoApp* app = g_clientExoApp;
 String name;
 unsigned i = 0;
 ECBase::ECString key = ((String&)param->FUN_004C3BC0()).ToUpperAscii();
 int off = 0;
 for (; i < (unsigned)entries.size();) {
  Entry* e;
  if (i < (unsigned)entries.size()) e = (Entry*)((char*)entries.first + off);
  else e = &ECBase::ECDynArray<Entry>::s_default;
  unsigned area = app->GetAreaById(e->id);
  if (area) {
   CCArea* found = (CCArea*)area;
   std::wstring* source = &found->name.text;
   name.text.operator=(*source);
   if (name.ToUpperAscii() == key) return area;
  }
  ++i;
  off += 0x48;
 }
 return 0;
}






