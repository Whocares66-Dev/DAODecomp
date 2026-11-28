#include "GUI/GUIFloatyLayer.h"

#include "CCArea.h"
#include "CCObject.h"
#include "CClientExoApp.h"
#include "ECBase/ECDynArray.h"
#include "dao_vc8_intrin.h"

Messages::ClassInfo GUI::GUIFloatyLayer::s_classInfo = {-1, 0};

// FUNCTION: 0x00724FE0
GUI::GUIFloatyLayer::GUIFloatyLayer() : GUIScene(L"FloatyLayer", L"FloatyLayer", 0, 0, 0)
{
}

// FUNCTION: 0x00725110
Messages::ClassInfo *GUI::GUIFloatyLayer::GetClassInfo()
{
    return StaticClassInfo();
}

// The original leaves EAX unspecified when the class is already registered.
#pragma warning(push)
#pragma warning(disable : 4715 4716)
// FUNCTION: 0x00725140
int GUI::GUIFloatyLayer::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            return SmartData::SmartObject::RegisterClass();
        }
    }
}
#pragma warning(pop)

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
        const unsigned int *id = &ids.RawFirstRef()[i];
        _ReadBarrier();
        CCObject *object = g_clientExoApp->GetObjectById(*id);
        if (object != 0)
        {
            object->UpdatePlotMarker();
        }
    }
}

// From src/GUI/0x0063E400_GUI_GUIFloatyLayer_GUIFloatyLayer.cpp
#include <vector>
#include "FloatyLayer.h"
#include "dao_vc8_intrin.h"

static __forceinline int InitializeVisibility(unsigned char &enabled, unsigned char &hidden)
{
    static_cast<unsigned char volatile &>(enabled) = 1;
    static_cast<unsigned char volatile &>(hidden) = 0;
    return 0;
}

// FUNCTION: 0x0063E400
FloatyLayer::FloatyLayer() : stageWidth(InitializeVisibility(pad_0014, hideAllFloaties)), stageHeight(0)
{
}
