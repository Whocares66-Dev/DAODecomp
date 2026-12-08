#pragma once
// Physics::Contact, one contact the scene's contact report records (0x20
// bytes): the two owners, then the contact point and normal.
// PhysicsContactReport::onContactNotify 0x0083A170 fills one per contact pair
// and push_backs it; PhysicsScene::GetContacts 0x00826CD0 copies the list out.
// s_empty is the ECDynArray<Contact> default element.
namespace Physics
{
class IPhysicsActor;
struct ContactVec3
{
    float x, y, z;
    ContactVec3()
    {
    }
    ContactVec3(const ContactVec3 &o) : x(o.x), y(o.y), z(o.z)
    {
    }
    ContactVec3 &operator=(const ContactVec3 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

class Contact
{
  public:
    IPhysicsActor *ownerA;       // +0x00
    IPhysicsActor *ownerB;       // +0x04
    ContactVec3 point;  // +0x08
    ContactVec3 normal; // +0x14
    static Contact s_empty;
};
} // namespace Physics
