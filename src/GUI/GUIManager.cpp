#include "Math/MathEpsilon.h"
#include "Math/MathPi.h"
#include <limits>
#include "GUI/GUIManager.h"
#include "Eclipse/IGraphicsInternal.h"
#include "CRules.h"
#include "GdaStore.h"
#include "C2DASource.h"
#include "SoundManager.h"
#include "NoWinClassMacros.h"
#include "GUI/GUIPaperdollFunctions.h"
#include "GUI/PrintToConsoleMessageFunctions.h"
namespace ECBase { class ECString; }

Messages::ClassInfo GUI::GUIManager::s_classInfo = {-1, 0};

GUI::GUIManager *GUI::GUIManager::s_instance;

extern Eclipse::IGraphicsInternal *g_graphics;

static inline GUI::ScreenRect ViewportRect(Eclipse::IGraphicsInternal *graphics)
{
    int height = graphics->GetFrequency();
    int width = graphics->vf40();
    GUI::ScreenRect rect;
    rect.bottom = height;
    rect.right = width;
    return rect;
}

extern CRules *g_rules;

namespace GUI
{
 // 0x00526430
}

// From src/GUI/0x005229C0_GUI_GUIManager_GUIManager.cpp
// FUNCTION: 0x005229C0
GUI::GUIManager::GUIManager()
{
}

// From src/GUI/0x005229F0_GUI_GUIManager_GUIManager.cpp
// FUNCTION: 0x005229F0
GUI::GUIManager::GUIManager(const GUIManager &other)
{
}

// From src/GUI/0x00522A20_GUI_GUIManager_GUIManager.cpp
// FUNCTION: 0x00522A20
GUI::GUIManager::~GUIManager()
{
}

// Keep this out of line and let VC8 defer its code generation. RegisterClass
// saves this across the call.
// FUNCTION: 0x00522A70
inline __declspec(noinline) Messages::ClassInfo *GUI::GUIManager::StaticClassInfo(){
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())}

// From src/GUI/0x00522AD0_GUI_GUIManager_GetClassInfo.cpp
// FUNCTION: 0x00522AD0
Messages::ClassInfo *GUI::GUIManager::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GUI/0x00522AE0_GUI_GUIManager_Clone.cpp
// FUNCTION: 0x00522AE0
SmartData::SmartObject *GUI::GUIManager::Clone()
{
    return new GUI::GUIManager(*this);
}

// From src/GUI/0x00522B70_GUI_GUIManager_Initialize.cpp
// FUNCTION: 0x00522B70
bool GUI::GUIManager::Initialize()
{
    GUI::RegisterMessageFactories();
    this->RegisterClass();
    return true;
}

// From src/GUI/0x00522B90_GUI_GUIManager_DestroyInstance.cpp
// FUNCTION: 0x00522B90
bool GUI::GUIManager::DestroyInstance()
{
    if (s_instance != 0)
    {
        delete s_instance;
    }
    s_instance = 0;
    return true;
}

// From src/GUI/0x00522BB0_GUI_GUIManager_GetScreenRect.cpp
// FUNCTION: 0x00522BB0
GUI::ScreenRect GUI::GUIManager::GetScreenRect()
{
    return ViewportRect(g_graphics);
}

// From src/GUI/0x00522BF0_GUI_GUIManager_PlaySound.cpp
// FUNCTION: 0x00522BF0
void GUI::GUIManager::PlaySound(const ECBase::ECString *eventName)
{
    SoundManager::Get()->PlayOneShot((eventName), 0, 0, 0);
}

// From src/GUI/0x00522C10_GUI_GUIManager_RegisterClass.cpp
// FUNCTION: 0x00522C10
void GUI::GUIManager::RegisterClass()
{
    Messages::ClassInfo *info = StaticClassInfo();
    if (info->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
    }
}

// From src/GUI/0x00522C30_GUI_GUIManager_PlayGUISound.cpp
// FUNCTION: 0x00522C30
void GUI::GUIManager::PlayGUISound(int row, const ECBase::ECString &column)
{
    if (row < 0 || !g_rules)
        return;
    GdaStore *store = g_rules->gdaStore;
    if (!store)
        return;
    C2DASource *table = store->FindTable(0x98);
    if (!table)
        return;
    ECBase::ECString sound;
    ECBase::ECString &name = const_cast<ECBase::ECString &>(column);
    table->GetStringByRowId(row, name.Trim(L" \t").ToLowerAscii().Crc32(), &sound);
    if (!sound.size())
        table->GetStringByRowId(0, name.Trim(L" \t").ToLowerAscii().Crc32(), &sound);
    if (sound.size())
        SoundManager::Get()->PlayOneShot(&sound, 0, false, 0);
}

// From src/GUI/0x00522DC0_GUI_GUIManager_StopGUISound.cpp
// FUNCTION: 0x00522DC0
void GUI::GUIManager::StopGUISound(int row, const ECBase::ECString &column)
{
    if (row < 0 || !g_rules)
        return;
    GdaStore *store = g_rules->gdaStore;
    if (!store)
        return;
    C2DASource *table = store->FindTable(0x98);
    if (!table)
        return;
    ECBase::ECString a;
    ECBase::ECString &name = const_cast<ECBase::ECString &>(column);
    table->GetStringByRowId(row, name.Trim(L" \t").ToLowerAscii().Crc32(), &a);
    if (a.size() == 0)
    {
        table->GetStringByRowId(0, name.Trim(L" \t").ToLowerAscii().Crc32(), &a);
        if (a.size() == 0)
            return;
    }
    SoundManager::Get()->StopByPath(&a);
}

float DAT_00c315f4 = std::numeric_limits<float>::infinity();
double DAT_00c315f8 = std::numeric_limits<double>::infinity();

// FUNCTION: 0x00ACF4F0 `dynamic initializer for 'DAT_00c315f4''
// FUNCTION: 0x00ACF500 `dynamic initializer for 'DAT_00c315f8''
