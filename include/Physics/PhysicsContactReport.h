#pragma once
// Physics::PhysicsContactReport, the scene's NxUserContactReport (PhysicsScene
// +0xB0), 0x14 bytes:
// - constructor 0x0083A110: the vftable 0x00B277A0, then the contact list with
// ECDynArray<Contact>'s count
//   constructor 0x0046DB60 (count 0);
// - destructor 0x0083A0D0 (deleting 0x0083A0F0): the list's destructor only;
// - onContactNotify 0x0083A170: one Contact per pair, push_back.
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias(                                                                                                 \
    "NxMat34.h",                                                                                                       \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
// PhysX's NxMath.h refuses windows.h's min/max macros (Multithreading/Mutex.h
// brings windows.h): set them aside
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxUserContactReport.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include "ECBase/ECDynArray.h"
#include "Physics/Contact.h"
namespace Physics
{
class PhysicsContactReport : public NxUserContactReport
{
  public:
    PhysicsContactReport();
    virtual ~PhysicsContactReport();
    virtual void onContactNotify(NxContactPair &pair, NxU32 events);
    // onContactNotify asks it first; its body (return true) folded into
    // Stub::ReturnTrue_8 0x00821560. Name INFERRED
    bool AcceptContactPair(NxContactPair &pair, NxU32 events);
    ECBase::ECDynArray<Contact> contacts; // +0x04
};
} // namespace Physics
