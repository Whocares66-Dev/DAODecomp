#include "Resources.h" // verified class header (tools/adopt.py)

namespace GUI
{
class DragonAgeGUISystem
{
  public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual bool vfunc6();
};
} // namespace GUI

class CClientExoApp
{
  public:
    char pad0[0x158];
    GUI::DragonAgeGUISystem *guiSystem;

    bool InitializeGUISounds();
};

// From src/App/0x005D44F0_CClientExoApp_InitializeGUISounds.cpp
// FUNCTION: 0x005D44F0
bool CClientExoApp::InitializeGUISounds()
{
    return guiSystem->vfunc6();
}
