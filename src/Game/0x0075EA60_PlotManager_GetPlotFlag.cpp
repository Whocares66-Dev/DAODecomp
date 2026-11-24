#include "Resources.h"
void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
 T* first; T* last;
 static T s_default;
 unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
 T& vec_at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 T& operator[](unsigned i) { if (i < size()) return vec_at(i); return s_default; }
};
}
inline Resources::~Resources() { Release(); }
class StringTemporary {
 int storage[7];
public:
 __forceinline StringTemporary(const wchar_t* const& text) { reinterpret_cast<ECBase::ECString*>(storage)->ECBase::ECString::ECString(text); }
 __forceinline ~StringTemporary() { reinterpret_cast<ECBase::ECString*>(storage)->ECBase::ECString::~ECString(); }
 __forceinline operator const ECBase::ECString&() const { return *reinterpret_cast<const ECBase::ECString*>(storage); }
};
class Plots {
public:
 void* data; int size;
 Plots(void* d, int s) : data(d), size(s) {}
 const wchar_t* GetPlotGuid(unsigned int);
 const wchar_t* GetPlotTemplateResRef(unsigned int);
 const wchar_t* GetPlotScript(unsigned int);
 int GetPlotEntryType(unsigned int);
 bool GetStoredFlag(const unsigned int*, unsigned int);
 bool RunPlotScript(int, const ECBase::ECString&, const ECBase::ECString&, const ECBase::ECString&, int, int, int, unsigned char, unsigned char);
};
struct PlotRef { unsigned index; unsigned plotIndex; unsigned words[4]; };
class PlotManager {
public:
 int pad0[0x60/4]; ECBase::ECDynArray<Resources> resources;
 PlotRef* FindPlot(void*);
 bool GetPlotFlag(void*, int, char, int);
};
// FUNCTION: 0x0075EA60
bool PlotManager::GetPlotFlag(void* guid, int flag, char runScript, int owner) {
 PlotRef* entry = FindPlot(guid);
 if (entry) {
 unsigned idx = entry->index;
 if (idx == 0xffffffff) return ((Plots*)this)->GetStoredFlag(entry->words, flag);
 Resources res(resources[idx]);
 Plots pl(res.Data(), res.Size());
 const wchar_t* script = pl.GetPlotScript(entry->plotIndex);
 const wchar_t* tmpl = pl.GetPlotTemplateResRef(entry->plotIndex);
 const wchar_t* guidStr = pl.GetPlotGuid(entry->plotIndex);
 int entryType = pl.GetPlotEntryType(entry->plotIndex);
 if (flag > 0x7f) {
  if (script && *script) {
   StringTemporary a(guidStr);
   StringTemporary b(tmpl);
   StringTemporary c(script);
   return ((Plots*)this)->RunPlotScript(0x1c, c, b, a, entryType, flag, owner, 0, 0);
  }
 } else {
  if (script && *script && runScript) {
   StringTemporary a(guidStr);
   StringTemporary b(tmpl);
   StringTemporary c(script);
   ((Plots*)this)->RunPlotScript(0x1c, c, b, a, entryType, flag, owner, 0, 0);
  }
  return ((Plots*)this)->GetStoredFlag(entry->words, flag);
 }
 }
 return false;
}
