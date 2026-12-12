#pragma once
#include "NoWinClassMacros.h"
// GUI::GUIManager: the GUI's manager singleton. Members are declared as matched
// functions need them. Base SmartData::SmartObject: both constructors
// (0x005229C0, 0x005229F0) call SmartObject's constructor 0x005C5CA0 and store
// GUIManager's four vftables (0x00AF6588, 0x00AF6578, 0x00AF651C, 0x00AF6504)
// at +0, +8, +0x1C, +0x20; nothing else. sizeof 0x58: Get 0x00510CD1 and Clone
// 0x00522B04 allocate 0x58. Primary vftable 0x00AF6588: GetClassInfo
// 0x00522AD0, Clone 0x00522AE0, RegisterClass 0x00522C10, slot 3 the base's
// (Stub::NoOp), slot 4 the deleting destructor 0x00522B50 (destructor
// 0x00522A20). The constructor 0x005229F0 is the copy constructor: Clone passes
// this (0x00522B1E).
#include "SmartData/SmartObject.h"
#include "Diagnostics.h"
#include "ECBase/ECString.h"
namespace GUI
{
// the screen rectangle GetScreenRect returns (by hidden pointer; GUISystem
// keeps a copy at +0xF0)
struct ScreenRect
{
    int left, top, right, bottom;
    ScreenRect() : left(0), top(0), right(0), bottom(0)
    {
    }
};
class GUIManager : public SmartData::SmartObject
{
  public:
    static Messages::ClassInfo s_classInfo;

  private:
    static inline Messages::ClassInfo *StaticClassInfo(); // 0x00522A70

  public:
    GUIManager();                                // 0x005229C0
    GUIManager(const GUIManager &other);         // 0x005229F0
    virtual Messages::ClassInfo *GetClassInfo(); // slot 0, 0x00522AD0
    virtual SmartData::SmartObject *Clone();     // slot 1, 0x00522AE0
    virtual void RegisterClass();                // slot 2, 0x00522C10
    virtual ~GUIManager();                       // slot 4, 0x00522B50 (deleting; body 0x00522A20)
    static GUIManager *Get();                    // 0x00510CA0
    static GUIManager *s_instance;               // 0x00C315EC
    ScreenRect GetScreenRect();                  // 0x00522BB0
    bool Initialize();                           // 0x00522B70
    bool DestroyInstance();                      // 0x00522B90
    void PlaySound(const ECBase::ECString *eventName);             // 0x00522BF0
    void PlayGUISound(int row, const ECBase::ECString &column);
    // this in ecx: GuiFSCommand::StopGUISound 0x0051BCEA (mov ecx,eax after Get),
    // two arguments.
    void StopGUISound(int row, const ECBase::ECString &column); // 0x00522DC0
};

inline GUIManager *GUIManager::Get()
{
    if (s_instance == 0)
    {
        ProfileLoadTag(2);
        GUIManager *p = new GUIManager();
        s_instance = p;
        ProfileLoadTag(2);
    }
    return s_instance;
}
} // namespace GUI
