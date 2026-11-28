#include "PlotTip.h"

// FUNCTION: 0x006EC9B0
PlotTip::PlotTip(void *tip, unsigned int objectId, bool active)
    : object(objectId), tooltip(*static_cast<const ECBase::ECString *>(tip)), activeQuest(active)
{
    AddNamedMember(L"Object", &object);
    AddNamedMember(L"Tooltip", &tooltip);
    AddNamedMember(L"ActiveQuest", &activeQuest);
}

// FUNCTION: 0x006ECBA0 PlotTip::~PlotTip
void EmitPlotTipDestructor(PlotTip *object)
{
    object->PlotTip::~PlotTip();
}
