namespace Eclipse {
class IGraphicsInternal {
public:
    void RegisterObject(unsigned int obj);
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
    void SetPose(Vec4f* pose, void* rotation);
};

class BoxShapePrototype : public ShapePrototype {
public:
    BoxShapePrototype(float* src);
    int pad0[0xf0 / 4];
};

class RigidBodyPrototype : public Eclipse::IGraphicsInternal {
public:
    RigidBodyPrototype();
    int pad0[0x80 / 4];
};

class Physics {
public:
    static void* __cdecl MakeBoxBodyPrototype(void* shapeArg, float* position, void* rotation);
};
}

// FUNCTION: 0x0081C130
void* __cdecl Physics::Physics::MakeBoxBodyPrototype(void* shapeArg, float* position, void* rotation)
{
    Eclipse::IGraphicsInternal* body = 0;
    ShapePrototype* shape = new BoxShapePrototype((float*)shapeArg);
    Vec4f pose;
    pose.x = position[0];
    pose.y = position[1];
    pose.z = position[2];
    pose.w = 1.0f;
    shape->SetPose(&pose, rotation);
    body = new RigidBodyPrototype();
    body->RegisterObject((unsigned int)shape);
    return body;
}
