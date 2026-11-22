#include <windows.h>
#include <xstring>
// Retain the external string operations used by this caller.
#pragma push_macro("size_type")
#define size_type size_type; basic_string& operator=(const basic_string&) __pragma(pop_macro("size_type"))
#pragma push_macro("throw")
#define throw(...) ; void unused_destructor_body() __pragma(pop_macro("throw"))
#include "ECBase/ECString.h"
#pragma strict_gs_check(on)
namespace ECBase {
template<class T> class ECDynArray {
public:
 int unk0; T* first; T* last; int unkC;
 static T s_default;
 int size() const { return first == 0 ? 0 : last-first; }
};
}
class FilterString : public ECBase::ECString {
public:
 std::wstring FUN_004C3BC0();
};
class String : public std::wstring {
public:
 std::wstring ToUpperAscii();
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
 std::wstring key = ((String&)((FilterString*)param)->FUN_004C3BC0()).ToUpperAscii();
 int off = 0;
 for (; i < (unsigned)entries.size();) {
  Entry* e;
  if (i < (unsigned)entries.size()) e = (Entry*)((char*)entries.first + off);
  else e = &ECBase::ECDynArray<Entry>::s_default;
  unsigned area = app->GetAreaById(e->id);
  if (area) {
   CCArea* found = (CCArea*)area;
   std::wstring* source = &found->name;
   ((std::wstring&)name).operator=(*source);
   if (((ECBase::ECString&)name.ToUpperAscii()) == (const ECBase::ECString&)key) return area;
  }
  ++i;
  off += 0x48;
 }
 return 0;
}






