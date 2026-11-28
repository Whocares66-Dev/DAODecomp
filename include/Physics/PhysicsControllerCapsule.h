#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "Physics/IPhysicsController.h"
#include <Multithreading/Mutex.h>
namespace Physics
{
class PhysicsScene;
} // namespace Physics
#include "Stub.h"
struct SetMaskArgs
{
    unsigned int w0;
    unsigned int w1;
    unsigned int w2;
    unsigned int w3;
};

struct MaskTarget
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void SetGroupsMaskBits(SetMaskArgs *args);
};

struct MaskHolder
{
    MaskTarget *target;
};

struct MaskSource
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual MaskHolder *GetMaskHolder();
};

namespace Physics
{
class CapsuleNxObject
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void SetFlag(int a, int b); // slot 5 (+0x14)
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual CapsuleNxObject **GetHandle(); // slot 20 (+0x50)
};
} // namespace Physics

namespace Physics
{
class IPhysicsShape
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(int group);
};
} // namespace Physics

namespace Physics
{
class IPhysicsControllerCapsule : public IPhysicsController
{
};
class Holder
{
  public:
    int unk00;
    Stub sub;
};
class ActorUserData
{
  public:
    int unk00;
    void *userData;
};
class CapsuleNxActor
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual int vf4C();
    virtual IPhysicsShape **vf50();
    virtual void SetActorGroup(int);
};
class IPhysicsControllerShape
{
  public:
    virtual void vf00();
    virtual void vf04(float *, unsigned int, float, unsigned char *, float, unsigned int *);
    virtual bool SetPosition(double *);
    virtual void vf0C();
    virtual void vf10();
    virtual int *vf14();
    virtual CapsuleNxActor *vf18();
    virtual void vf1C(float);
    virtual void SetCollision(unsigned char);
    virtual void vf24(int);
    virtual int GetInteraction();
    virtual void vf2C();
    virtual Holder *vf30();
    virtual void vf34();
    virtual float vf38();
    virtual bool SetRadius(float);
    virtual float GetHeight();
    virtual void vf44();
    virtual bool vf48(float);
};
} // namespace Physics
namespace Physics
{
class PhysicsControllerCapsule : public Physics::IPhysicsControllerCapsule
{
  public:
    virtual ~PhysicsControllerCapsule()
    {
    } // slot 0, 0x008386E0
    virtual void GetMemoryFootprint(int *size,
                                    int *extra); // override slot 1, matched, 0x00837CC0
    virtual void vf08();                         /* new slot 2, not yet matched */
    virtual void QueueRelease();                 // new slot 3, matched, 0x00837CE0
    virtual void Move(float *p, unsigned int a2, float a3, unsigned char *a4, float a5,
                      unsigned int *a6);              // new slot 4, matched, 0x00838240
    virtual void SetCollision(unsigned char enabled); // new slot 5, matched, 0x00837D00
    virtual bool GetCollision(int a0);                // new slot 6, matched, 0x00837D20
    virtual bool SetPosition(const float *pos);       // new slot 7, matched, 0x00838310
    virtual float *GetDebugPosition(float *dst);      // new slot 8, matched, 0x00838380
    virtual void SetStepOffset(float offset);         // new slot 9, matched, 0x00837DD0
    virtual void SetCollisionEnabled(int enabled);    // new slot 10, matched, 0x00838410
    virtual void SetInteraction(int value);           // new slot 11, matched, 0x00838460
    virtual int GetInteraction();                     // new slot 12, matched, 0x008384B0
    virtual void ReportSceneChanged();                // new slot 13, matched, 0x00837E20
    virtual void vf38();                              /* new slot 14, not yet matched */
    virtual bool IsCollidingSides();                  // new slot 15, matched, 0x00838220
    virtual bool IsCollidingUp();                     // new slot 16, matched, 0x00838230
    virtual void SetUserObject(void *userObject);     // new slot 17, matched, 0x00837FB0
    virtual void *GetUserObject();                    // new slot 18, matched, 0x00838010
    virtual void SetTrigger(int trigger);             // new slot 19, matched, 0x008385F0
    virtual void SetActorUserData(void *userData);    // new slot 20, matched, 0x00838070
    virtual void SetActorGroup(int group);            // new slot 21, matched, 0x008380C0
    virtual void SetShapesGroup(int arg);             // new slot 22, matched, 0x00838650
    virtual void SetGroupsMask(unsigned int mask);    // new slot 23, matched, 0x00838120
    virtual void vf60();                              /* new slot 24, not yet matched */
    virtual float GetRadius();                        // new slot 25, matched, 0x00837E50
    virtual bool SetRadius(float r);                  // new slot 26, matched, 0x00837EA0
    virtual float GetHeight();                        // new slot 27, matched, 0x00837F00
    virtual bool SetHeight(float h);                  // new slot 28, matched, 0x00837F50
    PhysicsControllerCapsule(PhysicsScene *s, IPhysicsControllerShape *sh);
    PhysicsScene *scene;
    IPhysicsControllerShape *shape;
    unsigned char flag0C;
    union {
        unsigned char flag0D;
        bool unkD;
    };
    union {
        unsigned char flag0E;
        bool unkE;
    };
    union {
        unsigned char flag0F;
        bool unkF;
    };
    char pad_0010[4]; // the constructor (0x00837D60) never writes it and no
                      // virtual reads it; the allocation (0x00821EA9 call) pushes
                      // 0x14
};
} // namespace Physics

typedef char PhysicsControllerCapsule_size[sizeof(Physics::PhysicsControllerCapsule) == 0x14 ? 1 : -1];
