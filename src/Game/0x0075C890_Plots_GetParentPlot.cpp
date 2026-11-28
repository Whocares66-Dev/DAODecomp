#include <string>
namespace std
{
template <> wstring::~basic_string();
}
#include "Gff4/StructReader.h"

// The fastcall return slot is passed in ECX, as required by the string ctor.
std::wstring __fastcall FUN_004c0d90();
struct PlotText;
class Plots
{
  public:
    Gff4::StructReader *GetPlotStruct(void *, unsigned int);
    PlotText GetParentPlot(unsigned int);
};
struct PlotText
{
    int storage[sizeof(std::wstring) / sizeof(int)];
    PlotText(Plots *plots, void *buf, unsigned int plot, std::wstring &empty)
    {
        plots->GetPlotStruct(buf, plot)->ReadWStringById(storage, 0x32d9, &empty);
    }
    ~PlotText()
    {
        reinterpret_cast<std::wstring *>(storage)->~basic_string();
    }
};
// FUNCTION: 0x0075C890
PlotText Plots::GetParentPlot(unsigned int plot)
{
    int buf[4];
    return PlotText(this, buf, plot, FUN_004c0d90());
}
