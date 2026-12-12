#pragma once
// Physics::Contact, one contact the scene's contact report records (0x20
// bytes): the two owners, then the contact point and normal.
// PhysicsContactReport::onContactNotify 0x0083A170 fills one per contact pair
// and push_backs it; PhysicsScene::GetContacts 0x00826CD0 copies the list out.
// s_empty is the ECDynArray<Contact> default element.
#ifndef WIN32
#define WIN32
#endif
#include <NxVec3.h>

namespace Physics
{
class IPhysicsActor;

class Contact
{
  public:
    IPhysicsActor *ownerA; // +0x00
    IPhysicsActor *ownerB; // +0x04
    NxVec3 point;          // +0x08
    NxVec3 normal;         // +0x14
    static Contact s_empty;
};
} // namespace Physics
