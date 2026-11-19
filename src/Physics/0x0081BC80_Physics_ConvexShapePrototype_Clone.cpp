namespace Physics {
class ShapePrototype {
public:
    void CopyCommonFieldsTo(void* dest);
};

class ShapeSubobject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void* Slot8();
};

class ConvexShapePrototype : public ShapePrototype {
public:
    ConvexShapePrototype();
    ConvexShapePrototype* Clone();
    char pad0[0xe0];
    int field_0xE0;
    int field_0xE4;
    int field_0xE8;
    int field_0xEC;
    int field_0xF0;
    void* field_0xF4;
    void* field_0xF8;
    ShapeSubobject* field_0xFC;
    int field_0x100;
    char pad1[0x110 - 0x104];
};
}

void* __cdecl operator_new(unsigned int size);
void* __cdecl memcpy(void* dst, const void* src, unsigned int count);

// FUNCTION: 0x0081BC80
Physics::ConvexShapePrototype* Physics::ConvexShapePrototype::Clone()
{
    ConvexShapePrototype* result = new ConvexShapePrototype();
    ShapePrototype::CopyCommonFieldsTo(result);
    result->field_0xE0 = field_0xE0;
    result->field_0xE4 = field_0xE4;
    result->field_0xE8 = field_0xE8;
    result->field_0xEC = field_0xEC;
    result->field_0xF0 = field_0xF0;
    result->field_0x100 = field_0x100;
    if (field_0xFC != 0) {
        result->field_0xFC = (ShapeSubobject*)field_0xFC->Slot8();
    }
    if ((unsigned)field_0xE8 > 0u && (unsigned)field_0xE0 > 0u) {
        result->field_0xF4 = operator_new(field_0xE8 * field_0xE0);
        memcpy(result->field_0xF4, field_0xF4, field_0xE8 * field_0xE0);
    }
    if ((unsigned)field_0xEC > 0u && (unsigned)field_0xE4 > 0u) {
        result->field_0xF8 = operator_new(field_0xEC * field_0xE4 * 3);
        memcpy(result->field_0xF8, field_0xF8, field_0xE4 * field_0xEC * 3);
    }
    return result;
}
