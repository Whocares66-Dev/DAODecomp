// VC8's intrinsics and SDK disagree about these two declarations.
#define _interlockedbittestandset intrin_interlockedbittestandset
#define _interlockedbittestandreset intrin_interlockedbittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset

// Keep the headers' incompatible legacy dependency stand-ins separate.
#define wstring ECStringWString
#include "ECBase/ECString.h"
#undef wstring
#define ECString ResourcesECString
#include "Resources.h"
#undef ECString
inline Resources::~Resources() { Release(); }
#include "Gff4/TemplateView.h"
#define wstring StructReaderWString
#define TemplateView StructReaderTemplateView
#include "Gff4/StructReader.h"
#undef TemplateView
#undef wstring

void __cdecl _invalid_parameter_noinfo();
namespace ECBase { template<class T> class ECDynArray { public: T* first; T* last; static T s_default; unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); } T& vec_at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; } T& operator[](unsigned i) { if (i < size()) return vec_at(i); return s_default; } }; }
__forceinline unsigned int ReadPlotDword(Gff4::StructReader* reader, unsigned int id, unsigned int fallback) {
 Gff4::TemplateView view;
 unsigned int* field = (unsigned int*)((Gff4::TemplateView*)reader->GetTemplateView(&view))->FindFieldById(id);
 return reader->ReadDword(field, &fallback);
}
__forceinline const wchar_t* ReadPlotString(Gff4::StructReader* reader, unsigned int id, const wchar_t* fallback) {
 Gff4::TemplateView view;
 void* field = ((Gff4::TemplateView*)reader->GetTemplateView(&view))->FindFieldById(id);
 return (const wchar_t*)reader->ReadStringPtr(field, &fallback);
}
class Plots { public: void* data; int size; Plots(void* d,int s):data(d),size(s) {} Gff4::StructReader* GetPlotStruct(void*, unsigned int); std::wstring GetParentPlot(unsigned int); };
struct PlotRef { unsigned index, plotIndex; };
class PlotManager { public: int pad0[0x60/4]; ECBase::ECDynArray<Resources> resources; PlotRef* FindPlot(void*); ECBase::ECString GetRootPlotResRef(void*); };
// FUNCTION: 0x0075F160
ECBase::ECString PlotManager::GetRootPlotResRef(void* guid) {
 ECBase::ECString result;
 PlotRef* plot = FindPlot(guid);
 while (plot != 0 && plot->index != 0xffffffff) {
  Resources resource(resources[plot->index]);
  Plots plots(resource.Data(), resource.Size());
  Gff4::StructReader reader;
  unsigned int plotIndex = plot->plotIndex;
  if (ReadPlotDword(plots.GetPlotStruct(&reader, plotIndex), 0x32de, 0) != 0xe) {
   Gff4::StructReader reader2;
   int index2 = plot->plotIndex; result.Assign(ReadPlotString(plots.GetPlotStruct(&reader2, index2), 3, 0));
  }
  std::wstring parent = plots.GetParentPlot(plot->plotIndex);
  plot = FindPlot(&parent);
 }
 return result;
}
