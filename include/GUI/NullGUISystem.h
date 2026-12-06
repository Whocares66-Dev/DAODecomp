#pragma once
// GUI::NullGUISystem: the GUI system that does nothing. 0x58 bytes: the
// allocation at 0x0040647B pushes 0x58 and calls the shared base constructor
// 0x005C5CA0 (SmartObject part, as IGUISystem's size says), then the
// constructor code stores the four vftable pointers at +0x00 (0x00ADDFC4),
// +0x08, +0x1C, +0x20 (0x00406499..0x004064B2); it adds no members. RTTI bases:
// IGUISystem, SmartObject, MessageObserver, MessageReceiver, Observer,
// Attribute<...>, IAttribute, NamedMemberLookup, InternalStorage,
// ObserverNotification, Observable, IObservable. Vftable 0x00ADDFC4 has 86
// slots; slots 0..80 are IGUISystem's (every one points at a stub or the
// IGUISystem functions, so no slot of the base is redeclared here),
// slots 81..85 are NullGUISystem's own:
//   81 0x004137C0 ReturnTrue, 82 0x00738C90 NoOp_8, 83 0x005BDCF0 NoOp, 84
//   0x00455850 NoOp_4, 85 0x00722AE0 ReturnTrue_4.
#include "IGUISystem.h"

namespace GUI
{
class NullGUISystem : public IGUISystem
{
  public:
    NullGUISystem()
    {
    }
    virtual bool vf18() // slot 6: Stub::ReturnTrue 0x004137C0
    {
        return true;
    }
    virtual bool Shutdown()
    {
        return true;
    } // slot 7, 0x004137C0 (Stub::ReturnTrue)
    virtual bool vf144()
    {
        return true;
    } // slot 81, 0x004137C0 (Stub::ReturnTrue)
    virtual void vf148(int, int)
    {
    } // slot 82, 0x00738C90 (Stub::NoOp_8)
    virtual void vf14C()
    {
    } // slot 83, 0x005BDCF0 (Stub::NoOp)
    virtual void vf150(int)
    {
    } // slot 84, 0x00455850 (Stub::NoOp_4)
    virtual bool vf154(int)
    {
        return true;
    } // slot 85, 0x00722AE0 (Stub::ReturnTrue_4)
};
} // namespace GUI
typedef char GUI__NullGUISystem_size[sizeof(GUI::NullGUISystem) == 0x58 ? 1 : -1];
