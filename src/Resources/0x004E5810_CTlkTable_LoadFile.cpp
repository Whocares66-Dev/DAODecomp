#include <new>
namespace std {
struct wstring {
 char pad[28];
 wstring(const char*);
 wstring(const wstring&);
 ~wstring();
 wstring operator+(const wstring&) const;
};
template<class T> struct vector { void push_back(const T&); };
}
class Stub { public: void ClearDword_0x0(); };
class Resources {
public:
 int value;
 __forceinline Resources() { ((Stub*)this)->ClearDword_0x0(); }
 __forceinline ~Resources() { Release(); }
 int State(); void* Data(); int Size(); void Release();
 Resources& operator=(const Resources&);
 static Resources Find(const std::wstring&, unsigned);
};
extern unsigned DAT_00AF046C;
class TlkFile {
public:
 void* data; int size; char pad[28];
 TlkFile(std::wstring);
};
class CTlkTable {
public:
 struct TlkEntry { TlkFile* file; Resources res; bool female; };
 char pad[0x24]; std::vector<TlkEntry> entries;
 bool LoadFile(const std::wstring&, const std::wstring&, bool);
};
// FUNCTION: 0x004E5810
bool CTlkTable::LoadFile(const std::wstring& stem, const std::wstring& name, bool female)
{
 const char* text = "_f";
 if (!female) text = "";
 std::wstring path = stem + name + text;
 Resources res = Resources::Find(path + ".tlk", DAT_00AF046C);
 if (res.State() == 2) {
  TlkFile* tlk = new TlkFile(stem);
  int size = res.Size();
  void* data = res.Data();
  tlk->data = data; tlk->size = size;
  TlkEntry entry;
  entry.file = tlk;
  entry.res = res;
  entry.female = female;
  entries.push_back(entry);
  return true;
 }
 return false;
}

