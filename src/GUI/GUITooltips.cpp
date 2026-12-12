#include "PCH/GUIPCH.h"
#include "GUI/GUITooltips.h"
#include "SmartData/TokenManager.h"

// FUNCTION: 0x007252B0
GUI::GUITooltips::~GUITooltips()
{
}

// FUNCTION: 0x007253E0 [thunk]:GUI::GUITooltips::`vector deleting destructor'

// FUNCTION: 0x007253F0 [thunk]:GUI::GUITooltips::`vector deleting destructor'

// FUNCTION: 0x00725400 [thunk]:GUI::GUITooltips::`vector deleting destructor'

// FUNCTION: 0x00725410
GUI::GUITooltips::GUITooltips()
    : GUIScene(L"Tooltips", L"Tooltips", 8, 0, 0), tooltipText(ECBase::ECString()), tooltipCompare0(ECBase::ECString()),
      tooltipCompare1(ECBase::ECString()), tooltipType(0), hostAnchor(0), tooltipAnchor(0), minTooltipWidth(0.0f),
      maxTooltipWidth(0.0f), hostX(0.0f), hostY(0.0f), hostWidth(0.0f), hostHeight(0.0f)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUITooltips", this);
    AddNamedMember(L"TooltipText", &tooltipText);
    AddNamedMember(L"TooltipCompare0", &tooltipCompare0);
    AddNamedMember(L"TooltipCompare1", &tooltipCompare1);
    AddNamedMember(L"TooltipType", &tooltipType);
    AddNamedMember(L"HostAnchor", &hostAnchor);
    AddNamedMember(L"TooltipAnchor", &tooltipAnchor);
    AddNamedMember(L"MinTooltipWidth", &minTooltipWidth);
    AddNamedMember(L"MaxTooltipWidth", &maxTooltipWidth);
    AddNamedMember(L"HostX", &hostX);
    AddNamedMember(L"HostY", &hostY);
    AddNamedMember(L"HostWidth", &hostWidth);
    AddNamedMember(L"HostHeight", &hostHeight);
}

// FUNCTION: 0x00725B10 GUI::GUITooltips::`scalar deleting destructor'
