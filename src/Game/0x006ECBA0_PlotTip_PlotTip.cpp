#include "PlotTip.h"

// PlotTip declares no destructor: the compiler-generated one (no vftable stores, as in the exe) is emitted here.
// FUNCTION: 0x006ECBA0 PlotTip::~PlotTip
void EmitPlotTipDestructor(PlotTip* object)
{
    object->PlotTip::~PlotTip();
}
