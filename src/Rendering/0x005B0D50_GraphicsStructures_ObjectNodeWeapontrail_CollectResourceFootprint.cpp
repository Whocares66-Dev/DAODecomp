#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {

class VisObj {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void Visit5(void* visitor);
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void Visit14(void* visitor);
};

class ObjectNodeWeapontrail : public ObjectNode {
public:
    int pad180[(0x1b4-0x180)/4];
    VisObj* field1b4;
    VisObj* field1b8;
    void CollectResourceFootprint(void* visitor);
};

}

// FUNCTION: 0x005B0D50
void GraphicsStructures::ObjectNodeWeapontrail::CollectResourceFootprint(void* visitor)
{
    ObjectNode::CollectResourceFootprint(visitor);
    if (field1b4 != 0) {
        field1b4->Visit5(visitor);
    }
    if (field1b8 != 0) {
        field1b8->Visit5(visitor);
    }
    if (drawBatch != 0) {
        reinterpret_cast<VisObj*>(drawBatch)->Visit14(visitor);
    }
}
