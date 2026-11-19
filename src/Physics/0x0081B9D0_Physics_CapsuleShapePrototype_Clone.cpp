// Candidate for 0x0081B9D0 Physics::CapsuleShapePrototype::Clone.

void* __cdecl operator_new(unsigned int size);

namespace Physics {

class ShapePrototype {
public:
    void CopyCommonFieldsTo(void* dest);
};

class CapsuleShapePrototype : public ShapePrototype {
public:
    CapsuleShapePrototype(float radius, float height);
    CapsuleShapePrototype* Clone();

    char pad0[0xe0];
    float field_0xE0;
    float field_0xE4;
    char pad1[0xf0 - 0xe8];
};

}

// FUNCTION: 0x0081B9D0
Physics::CapsuleShapePrototype* Physics::CapsuleShapePrototype::Clone()
{
    CapsuleShapePrototype* dest = new CapsuleShapePrototype(0.0f, 0.0f);
    CopyCommonFieldsTo(dest);
    dest->field_0xE0 = field_0xE0;
    dest->field_0xE4 = field_0xE4;
    return dest;
}
