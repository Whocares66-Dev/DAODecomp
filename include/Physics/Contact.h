#pragma once
// Physics::Contact, one contact the scene's contact report records (0x20
// bytes): the two owners, then the contact point and normal.
// PhysicsContactReport::onContactNotify 0x0083A170 fills one per contact pair
// and push_backs it; PhysicsScene::GetContacts 0x00826CD0 copies the list out.
// s_empty is the ECDynArray<Contact> default element.
namespace Physics
{
class Contact
{
  public:
    void *ownerA;                    // +0x00
    void *ownerB;                    // +0x04
    float pointX, pointY, pointZ;    // +0x08
    float normalX, normalY, normalZ; // +0x14
    Contact()
    {
    }
    Contact(const Contact &o)
        : ownerA(o.ownerA), ownerB(o.ownerB), pointX(o.pointX), pointY(o.pointY), pointZ(o.pointZ),
          normalX(o.normalX), normalY(o.normalY), normalZ(o.normalZ)
    {
    }
    static Contact s_empty;
};
} // namespace Physics
