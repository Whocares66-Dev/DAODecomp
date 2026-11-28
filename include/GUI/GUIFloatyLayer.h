#pragma once
#include "NoWinClassMacros.h"
// GUI::GUIFloatyLayer: the floaty GUI scene (not the 0x50-byte FloatyLayer
// singleton, which has its own header). Base GUI::GUIScene (RTTI hierarchy).
// sizeof 0xC0: the allocation before its constructor 0x00724FE0 is `push 0xC0`
// (exe_class.py: alloc sizes {192: 1}); it adds no member over GUIScene.
// vftable 0x00B18210 (8 slots, through RTTI): slots 0,1,2,4,5 are its own
// overrides, 3 is Stub::NoOp 0x005BDCF0 as in GUIScene, 6 and 7 are
// GUIScene::Close 0x00A55910 and GUIScene::Hide 0x00A55990 (not overridden).
// The constructor passes L"FloatyLayer" (0x00B18230) for name and filename, 0
// for layer, behaviour mask and movie flags to GUIScene's constructor
// 0x00A55AC0, then stores vftables 0xB18210 (+0), 0xB18200 (+8), 0xB181A4
// (+0x1C), 0xB18190 (+0x20).
#include "GUI/GUIScene.h"

namespace GUI
{
class GUIFloatyLayer : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    GUIFloatyLayer();                            // 0x00724FE0
    virtual Messages::ClassInfo *GetClassInfo(); // slot 0, 0x00725110
    virtual SmartData::SmartObject *Clone();     // slot 1, 0x00725180
    virtual int RegisterClass();                 // slot 2, 0x00725140
    virtual ~GUIFloatyLayer()
    {
    }                      // slot 4, 0x007250A0 (scalar deleting)
    virtual void OnShow(); // slot 5, 0x00725200
};
} // namespace GUI
typedef char GUI__GUIFloatyLayer_size[sizeof(GUI::GUIFloatyLayer) == 0xC0 ? 1 : -1];
