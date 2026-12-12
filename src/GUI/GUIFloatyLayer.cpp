#include "PCH/GUIPCH.h"
#include "GUI/GUIFloatyLayer.h"
#include "CCArea.h"
#include "CCObject.h"
#include "CClientExoApp.h"
#include "ECBase/ECDynArray.h"

Messages::ClassInfo GUI::GUIFloatyLayer::s_classInfo = {-1, 0};

// FUNCTION: 0x00724FE0
GUI::GUIFloatyLayer::GUIFloatyLayer() : GUIScene(L"FloatyLayer", L"FloatyLayer", 0, 0, 0)
{
}

// FUNCTION: 0x007250A0 GUI::GUIFloatyLayer::`scalar deleting destructor'

// FUNCTION: 0x007250E0 [thunk]:GUI::GUIFloatyLayer::`vector deleting destructor'

// FUNCTION: 0x007250F0 [thunk]:GUI::GUIFloatyLayer::`vector deleting destructor'

// FUNCTION: 0x00725100 [thunk]:GUI::GUIFloatyLayer::`vector deleting destructor'

// FUNCTION: 0x00725110
Messages::ClassInfo *GUI::GUIFloatyLayer::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00725140
void GUI::GUIFloatyLayer::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GUIScene::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
    }
}

// FUNCTION: 0x00725180
SmartData::SmartObject *GUI::GUIFloatyLayer::Clone()
{
    return new GUIFloatyLayer(*this);
}

// FUNCTION: 0x00725200
void GUI::GUIFloatyLayer::OnShow()
{
    GUIScene::OnShow();
    CCArea *area = g_clientExoApp->GetControlledCreatureArea();
    ECBase::ECDynArray<unsigned int> ids(area->objectIds);
    for (unsigned int i = 0; i < ids.InlineSize(); ++i)
    {
        CCObject *object = g_clientExoApp->GetObjectById(ids[i]);
        if (object != 0)
        {
            object->UpdatePlotMarker();
        }
    }
}
