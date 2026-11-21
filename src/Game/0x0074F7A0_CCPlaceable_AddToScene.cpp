#include <xmmintrin.h>
struct __declspec(align(16)) Vec4f { float x, y, z, w; };

struct __declspec(align(16)) CellLocation { Vec4f pos; float x, y, z, w; int area; };

namespace SmartData {
class Attribute {
public:
    void* Get();
    int unk0;
};
}

class C2DASource {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24();
    virtual bool GetIntByRowId(unsigned int row, unsigned int column, int* out);  // slot 10 (+0x28)
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int pad0;
    GdaStore* gdaStore;
};
extern CRules* g_rules;

namespace Pathfinding {
class World {
public:
    bool GetCellData(void* location, void* soundOut, void* lightSubsetOut);
};
}

class CClientExoApp {
public:
    char pad0[0x118];
    Pathfinding::World* pathfindingWorld;
};
extern CClientExoApp* g_clientExoApp;

class AnimObj {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(int arg);
    virtual void vf3C(); virtual void vf40(); virtual void vf44(); virtual void vf48();
    virtual void vf4C(); virtual int vf50();
    virtual void vf54(); virtual void vf58();
    virtual void vf5C(float v);
};

class SEffectsHolder {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20();
    virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual void vf30();
    virtual void vf34(); virtual void vf38(); virtual void vf3C(); virtual void vf40();
    virtual void vf44(); virtual void vf48(); virtual void vf4C(); virtual void vf50();
    virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual int GetAnimation();  // slot 24 (+0x60)
};

class CCObject {
public:
    void AddToScene(void* scene);
};

class CCPlaceable {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual int GetArea();  // slot 40 (+0xA0)
    virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual void vfC0(); virtual void vfC4(); virtual void vfC8(); virtual void vfCC();
    virtual void vfD0(); virtual void vfD4(); virtual void vfD8(); virtual void vfDC();
    virtual void vfE0(); virtual void vfE4(); virtual void vfE8(); virtual void vfEC();
    virtual void vfF0(); virtual void vfF4(); virtual void vfF8(); virtual void vfFC();
    virtual void vf100();
    virtual void AddToScene(void* scene);  // slot 65 (+0x104)

    char pad0[0x60];
    SEffectsHolder effects;
    char pad1[0x120 - 0x70 - 8];
    Vec4f position;
    char pad2[0x4F0 - 0x130];
    unsigned short appearance;
    char pad3[0x658 - 0x4F2];
    unsigned short state;
    char pad4[0x6D8 - 0x65A];
    int collisionMask;

    void UpdateDoorCollision(bool param_1);
    void ApplyWalkPatch(unsigned short param_1, int param_2);
};

// FUNCTION: 0x0074F7A0
void CCPlaceable::AddToScene(void* scene)
{
    ((CCObject*)this)->AddToScene(scene);
    int local_48 = 0;
    C2DASource* table = g_rules->gdaStore->FindTable(0x5d);
    unsigned short app = appearance;
    if (table->GetIntByRowId(app, 0xe19f98b1, &local_48)) {
        if (local_48 != 0 || collisionMask == -1) {
            int anim = effects.GetAnimation();
            if (anim != 0) {
                int r = *(int*)(*(int*)(anim + 0x18) + 4);
                if (r != 0) {
                    char* obj = (char*)r - 8;
                    if (obj != 0) {
                        AnimObj* piVar3 = *(AnimObj**)(obj + 0x1bc);
                        if (piVar3 != 0) {
                            if (local_48 != 0) {
                                piVar3->vf5C(0.2f);
                            }
                            if (collisionMask == -1) {
                                collisionMask = piVar3->vf50();
                                ApplyWalkPatch(state, 0);
                            }
                        }
                    }
                }
            }
        }
    }
    AnimObj* piVar3 = (AnimObj*)effects.GetAnimation();
    if (piVar3 != 0) {
        int local_44 = -1;
        Pathfinding::World* world = g_clientExoApp->pathfindingWorld;
        int area = GetArea();
        if (area != 0 && world != 0) {
            CellLocation cell;
            cell.x = 0.0f;
            cell.y = 0.0f;
            cell.z = 0.0f;
            cell.area = (int)((SmartData::Attribute*)(area + 4))->Get();
            *(__m128*)&cell.pos = *(__m128*)&position;
            world->GetCellData(&cell, 0, &local_44);
        }
        piVar3->vf38(local_44);
    }
    UpdateDoorCollision(false);
}
