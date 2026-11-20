__declspec(align(16)) struct Vec4 {
    float x;
    float y;
    float z;
    float w;
    Vec4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}
};

class RenderQuery {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    // slot 0x48 / 4 = 18
    virtual void Project(const Vec4& pos, int& outA, int& outB, bool& outC);
};

class GraphicsDevice {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    // slot 0x24 / 4 = 9
    virtual void* GetDeviceObject();
};

extern GraphicsDevice* g_graphics;

namespace Stub {
class Object {
public:
    RenderQuery* GetDword_0xC0();
};
}

struct WorldObject {
    int pad0[72];   // up to +0x120
    float posX;     // +0x120
    float posY;     // +0x124
    float posZ;     // +0x128
};

class World {
public:
    static int __cdecl ObjectScreenX(WorldObject* object);
};

// FUNCTION: 0x007C4EB0
int __cdecl World::ObjectScreenX(WorldObject* object)
{
    int result = 0;
    int outB = 0;
    bool outC = false;
    Stub::Object* dev = (Stub::Object*)g_graphics->GetDeviceObject();
    RenderQuery* query = dev->GetDword_0xC0();
    query->Project(Vec4(object->posX, object->posY, object->posZ, 1.0f), result, outB, outC);
    return result;
}
