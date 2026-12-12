#include "GUI/GUIManager.h"
#include "C2DASource.h"
#include "CRules.h"
#include "Eclipse/IGraphicsInternal.h"
#include "GUI/PrintToConsoleMessage.h"
#include "GdaStore.h"
#include "SoundManager.h"
#include "NoWinClassMacros.h"
#include <limits>

Messages::ClassInfo GUI::GUIManager::s_classInfo = {-1, 0};

GUI::GUIManager *GUI::GUIManager::s_instance;

extern Eclipse::IGraphicsInternal *g_graphics;
extern CRules *g_rules;

static inline GUI::ScreenRect ViewportRect(Eclipse::IGraphicsInternal *graphics)
{
    int height = graphics->GetFrequency();
    int width = graphics->vf40();
    GUI::ScreenRect rect;
    rect.bottom = height;
    rect.right = width;
    return rect;
}

// FUNCTION: 0x005229C0
GUI::GUIManager::GUIManager()
{
}

// FUNCTION: 0x005229F0
GUI::GUIManager::GUIManager(const GUIManager &)
{
}

// FUNCTION: 0x00522A20
GUI::GUIManager::~GUIManager()
{
}

// FUNCTION: 0x00522A40 [thunk]:GUI::GUIManager::`vector deleting destructor'

// FUNCTION: 0x00522A50 [thunk]:GUI::GUIManager::`vector deleting destructor'

// FUNCTION: 0x00522A60 [thunk]:GUI::GUIManager::`vector deleting destructor'

// FUNCTION: 0x00522A70 GUI::GUIManager::StaticClassInfo
inline DAO_IMPLEMENT_CLASS_INFO(GUI::GUIManager, SmartData::SmartObject::StaticClassInfo());

// FUNCTION: 0x00522AD0
Messages::ClassInfo *GUI::GUIManager::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00522AE0
SmartData::SmartObject *GUI::GUIManager::Clone()
{
    return new GUI::GUIManager(*this);
}

// FUNCTION: 0x00522B50 GUI::GUIManager::`scalar deleting destructor'

// FUNCTION: 0x00522B70
bool GUI::GUIManager::Initialize()
{
    GUI::RegisterMessageFactories();
    RegisterClass();
    return true;
}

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

// FUNCTION: 0x00522BB0
GUI::ScreenRect GUI::GUIManager::GetScreenRect()
{
    return ViewportRect(g_graphics);
}

// FUNCTION: 0x00522BF0
void GUI::GUIManager::PlaySound(const ECBase::ECString *eventName)
{
    SoundManager::Get()->PlayOneShot(eventName, 0, false, 0);
}

// FUNCTION: 0x00522C10
void GUI::GUIManager::RegisterClass()
{
    Messages::ClassInfo *info = StaticClassInfo();
    if (info->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
    }
}

static inline C2DASource *GetGUISoundTable(int row)
{
    if (row < 0 || !g_rules)
        return 0;
    GdaStore *store = g_rules->gdaStore;
    return store ? store->FindTable(0x98) : 0;
}

static __forceinline void ReadGUISound(C2DASource *table, int row, const ECBase::ECString &column,
                                       ECBase::ECString &sound)
{
    table->GetStringByRowId(row, column.Trim(L" \t").ToLowerAscii().Crc32(), &sound);
    if (sound.size() == 0)
        table->GetStringByRowId(0, column.Trim(L" \t").ToLowerAscii().Crc32(), &sound);
}

// FUNCTION: 0x00522C30
void GUI::GUIManager::PlayGUISound(int row, const ECBase::ECString &column)
{
    C2DASource *table = GetGUISoundTable(row);
    if (!table)
        return;
    ECBase::ECString sound;
    ReadGUISound(table, row, column, sound);
    if (sound.size() != 0)
        SoundManager::Get()->PlayOneShot(&sound, 0, false, 0);
}

// FUNCTION: 0x00522DC0
void GUI::GUIManager::StopGUISound(int row, const ECBase::ECString &column)
{
    C2DASource *table = GetGUISoundTable(row);
    if (!table)
        return;
    ECBase::ECString sound;
    ReadGUISound(table, row, column, sound);
    if (sound.size() != 0)
        SoundManager::Get()->StopByPath(&sound);
}

float DAT_00c315f4 = std::numeric_limits<float>::infinity();
double DAT_00c315f8 = std::numeric_limits<double>::infinity();

// FUNCTION: 0x00ACF4F0 `dynamic initializer for 'DAT_00c315f4''
// FUNCTION: 0x00ACF500 `dynamic initializer for 'DAT_00c315f8''
