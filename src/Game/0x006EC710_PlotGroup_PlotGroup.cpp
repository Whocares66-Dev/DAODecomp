#include "PlotGroup.h"

// PlotGroup declares no destructor: the compiler-generated one (no vftable stores, as in the exe) is emitted here.
// FUNCTION: 0x006EC710 PlotGroup::~PlotGroup
void EmitPlotGroupDestructor(PlotGroup* object)
{
    object->PlotGroup::~PlotGroup();
}
