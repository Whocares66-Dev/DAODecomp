#include <Gff4/StructReader.h>
// StructReader supplies the std::wstring layout used by LocString.
#define STDWSTRING_H
#include <LocString.h>
class Plots;
struct PlotNameResult {
 int storage[sizeof(LocString) / sizeof(int)];
 __forceinline PlotNameResult(Plots* plots, Gff4::StructReader* reader, unsigned int index, const LocString& fallback);
 __forceinline ~PlotNameResult() { reinterpret_cast<LocString*>(this)->~LocString(); }
};
class Plots {
public:
 Gff4::StructReader* GetPlotStruct(void* out, unsigned int index);
 PlotNameResult GetPlotName(unsigned int plotIndex);
};
__forceinline PlotNameResult::PlotNameResult(Plots* plots, Gff4::StructReader* reader, unsigned int index, const LocString& fallback) {
 plots->GetPlotStruct(reader, index)->GetLocalisedString(this, 0x32d0, &fallback);
}
// FUNCTION: 0x0075C430
PlotNameResult Plots::GetPlotName(unsigned int plotIndex)
{
 Gff4::StructReader reader;
 return PlotNameResult(this, &reader, plotIndex, LocString());
}
