#pragma once

#include <stddef.h>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/Event.h"
#include "Multithreading/SynchSafePointer.h"
#include "GraphicsStructures/ConstructTask.h"

namespace GraphicsStructures {

class MorphObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49(void* p, unsigned char flag);
};

class ConstructMorphMergeObjectTask : public GraphicsStructures::ConstructTask {
public:
    virtual ~ConstructMorphMergeObjectTask();                                       // 0x005795F0
    virtual int Execute(float timeout);                                             // 0x00572DC0
    ConstructMorphMergeObjectTask(Multithreading::Event* event,
        ECBase::ECDynArray<ECBase::ECString>* partNames,
        Multithreading::SynchSafePointer<MorphObject> morphHandle,
        unsigned char flag,
        const ECBase::ECString& name,
        int w58, int pool, int w4c, int w50, int w54);                              // 0x005794F0

    Multithreading::Event* field1C;                                                 // +0x1C
    ECBase::ECDynArray<ECBase::ECString>* field20;                                  // +0x20
    Multithreading::SynchSafePointer<MorphObject> field24;                          // +0x24
    unsigned char field2C;                                                          // +0x2C
    char pad_002D[0x3];
    ECBase::ECString field30;                                                       // +0x30
    int field4C;                                                                    // +0x4C
    int field50;                                                                    // +0x50
    int field54;                                                                    // +0x54
    int field58;                                                                    // +0x58
    unsigned int field5C;                                                           // +0x5C
};

typedef char ConstructMorphMergeObjectTask_off_1C[offsetof(ConstructMorphMergeObjectTask, field1C) == 0x1C ? 1 : -1];
typedef char ConstructMorphMergeObjectTask_off_24[offsetof(ConstructMorphMergeObjectTask, field24) == 0x24 ? 1 : -1];
typedef char ConstructMorphMergeObjectTask_off_30[offsetof(ConstructMorphMergeObjectTask, field30) == 0x30 ? 1 : -1];
typedef char ConstructMorphMergeObjectTask_off_5C[offsetof(ConstructMorphMergeObjectTask, field5C) == 0x5C ? 1 : -1];
typedef char ConstructMorphMergeObjectTask_size[sizeof(ConstructMorphMergeObjectTask) == 0x60 ? 1 : -1];

}
