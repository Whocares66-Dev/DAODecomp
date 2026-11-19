void* operator_new(unsigned int size);

namespace Eclipse {
class IGraphicsInternal {
public:
    void RegisterObject(void* obj);
};
}

__declspec(align(16)) struct Vec4f {
    float x;
    float y;
    float z;
    float w;
};

namespace Physics {
class ShapePrototype {
public:
    void SetPose(Vec4f* pose, int flag);
};

class CapsuleShapePrototype : public ShapePrototype {
public:
    CapsuleShapePrototype(float radius, float height);
    int pad[0x3c];
};

class RigidBodyPrototype : public Eclipse::IGraphicsInternal {
public:
    RigidBodyPrototype();
    int pad[0x20];
};

class Physics {
public:
    static Eclipse::IGraphicsInternal* MakeCapsuleBody(float radius, float height, float* pos, int flag);
};
}

// FUNCTION: 0x0081C210
Eclipse::IGraphicsInternal* Physics::Physics::MakeCapsuleBody(float radius, float height, float* pos, int flag)
{
    Eclipse::IGraphicsInternal* result = 0;
    ShapePrototype* shape = new CapsuleShapePrototype(radius, height);
    Vec4f pose;
    pose.x = pos[0];
    pose.y = pos[1];
    pose.z = pos[2];
    pose.w = 1.0f;
    shape->SetPose(&pose, flag);
    RigidBodyPrototype* body = new RigidBodyPrototype();
    body->RegisterObject(shape);
    return body;
}
