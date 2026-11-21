namespace EC { class ChunkManager; }
namespace GraphicsStructures { class Object; class SpeedTreeForest; }
namespace std {
template<class T> class vector {
public:
    vector(unsigned int n = 0);
    void* _Myfirst;
    void* _Mylast;
    void* _Myend;
    int _Mypad;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

extern unsigned int DAT_00C31990;
extern float DAT_00C31980;
extern float DAT_00C31984;
extern float DAT_00C31988;
extern float DAT_00C3198C;
extern unsigned int DAT_00C1EF50;
extern float DAT_00C1EF40;
extern float DAT_00C1EF44;
extern float DAT_00C1EF48;

#include "ResRef.h"

class TreeInstanceArray {
public:
    int pad0[5];
    TreeInstanceArray(unsigned int n = 0);
    void Clear();
    ~TreeInstanceArray() { Clear(); }
};

namespace Math {
class AABB {
public:
    virtual ~AABB() {}
    int pad0[(0x110 - 4) / 4];
    float unk110;
    float unk114;
    float unk118;
    int unk11C;
    float unk120;
    float unk124;
    float unk128;
    int unk12C;
    float unk130;
    float unk134;
    float unk138;
    int unk13C;
    AABB(): unk110(0.0f), unk114(0.0f), unk118(0.0f),
      unk120(0.0f), unk124(0.0f), unk128(0.0f),
      unk130(0.0f), unk134(0.0f), unk138(0.0f) {}

};
class Vector4f {
public:
    float x, y, z, w;
    Vector4f(): x(0.0f), y(0.0f), z(0.0f) {}
    Vector4f(float a,float b,float c,float d): x(a),y(b),z(c),w(d) {}
    Vector4f(const volatile Vector4f& v) : x(v.x), y(v.y), z(v.z), w(v.w) {}

};
}

namespace Renderer {
class FrameBufferEffects {
public:
    ~FrameBufferEffects();
};
}

__forceinline Math::Vector4f UnitZWNegated() {
    if ((DAT_00C31990 & 1) == 0) {
        DAT_00C31990 = DAT_00C31990 | 1;
        DAT_00C31980 = 0.0f;
        DAT_00C31984 = 0.0f;
        DAT_00C3198C = 0.0f;
        DAT_00C31988 = 1.0f;
    }
    return Math::Vector4f(-DAT_00C31980, -DAT_00C31984, -DAT_00C31988, DAT_00C3198C);
}

__forceinline float ZeroVec3X() {
    if ((DAT_00C1EF50 & 1) == 0) {
        DAT_00C1EF50 = DAT_00C1EF50 | 1;
        DAT_00C1EF40 = 0.0f;
        DAT_00C1EF44 = 0.0f;
        DAT_00C1EF48 = 0.0f;
    }
    return DAT_00C1EF40;
}

class IRoomLayout {
public:
    IRoomLayout();
    virtual ~IRoomLayout();
    virtual bool IsLoaded() = 0;
    virtual void EnsureFrameBufferEffects();
    virtual bool LoadRml(void*, void*) = 0;
    virtual GraphicsStructures::Object* GetSceneObject(unsigned int index);
    virtual unsigned int GetSceneObjectCount();
    virtual void Load(int, void*, bool) = 0;
    virtual void SetState(int, EC::ChunkManager*, int) = 0;
    virtual void Unload(void*, int) = 0;
    virtual int GetIndex() = 0;
    virtual void* GetModelPlacements() = 0;
    virtual unsigned int GetModelPlacementCount() = 0;
    virtual int* GetName();
    virtual float GetFogMaxDistance();
    virtual float GetFogMinDistance();
    virtual float GetFogMaxIntensity();
    virtual void vf40();
    virtual void SetFogMaxDistance(float);
    virtual void SetFogMinDistance(float);
    virtual void SetFogMaxIntensity(float);
    virtual int GetState();
    virtual bool CanSeeRoom(int) = 0;
    virtual void SetSeen(int, int);
    virtual void UpdateDarkness(float);
    virtual void Update(float, void*);
    virtual int GetCollisionTreeForest();
    virtual int GetPlainTreeForest();
    virtual float GetDarknessLevel();
    virtual void SetFadeEnabled(bool);
    virtual bool IsLoadPending();
    virtual void CountModelUses(void*);
    virtual void Show(bool);
    int unk04[3];
    volatile int unk10;
    volatile int roomId;
    int pad18[2];
    volatile float unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    Math::Vector4f dynShadowDirection;
    float unk50;
    float unk54;
    float unk58;
    float unk5C;
    float unk60;
    float unk64;
    float unk68;
    volatile unsigned char dynShadowEnabled;
    ResRef resRef;
    std::vector<unsigned int> visibilityList;
    std::vector<unsigned char> lightVisList;
    std::vector<unsigned int> connectivityList;
    unsigned int unkE0;
    int padE4[3];
    float unkF0;
    float unkF4;
    volatile float unkF8;
    int padFC[2];
    GraphicsStructures::SpeedTreeForest* volatile forest104;
    GraphicsStructures::SpeedTreeForest* volatile forest108;
    TreeInstanceArray treeInstances;
    Math::AABB bounds;
    Renderer::FrameBufferEffects* frameBufferEffects;
    int loadState;
    int requestedState;
    int unk26C;
    unsigned char rmlLoaded;
    int pad274;
    unsigned int roomBits[4];
    unsigned int visibleBits[4];
    unsigned int poolIds[4];
    std::vector<unsigned char> sceneObjects;
    int pad2B8[2];
    Math::Vector4f boundsCenter;
    float boundsRadius;
    unsigned char unk2D4;
};

// FUNCTION: 0x00A29400
IRoomLayout::IRoomLayout()
    : unk10(0), roomId(-1),
      unk20(0.0f), unk24(0.0f), unk28(0.0f), unk30(0.0f), unk34(0.0f), unk38(0.0f), unk3C(0.0f),
      dynShadowDirection(UnitZWNegated()),
      unk50(1.0f), unk54(1.0f), unk58(1.0f),
      unk60((dynShadowEnabled = 1, 500.0f)), unk64(0.0f), unk68(0.1f),
      resRef(),
      visibilityList(0), lightVisList(0), connectivityList(0),
      unkE0(0),
      unkF0(ZeroVec3X()), unkF4(DAT_00C1EF44), unkF8(DAT_00C1EF48),
      forest104(0), forest108(0),
      treeInstances(0),
      bounds(),
      frameBufferEffects(0), loadState(3), requestedState(0), unk26C(0), rmlLoaded(0),
      // Clear both visibility masks before constructing the scene object list.
      sceneObjects((memset(visibleBits, 0, sizeof visibleBits), memset(roomBits, 0, sizeof roomBits), 0)), boundsCenter(), boundsRadius(0.0f), unk2D4(0)
{
    poolIds[0] = 0xffffffff;
    poolIds[2] = 0xffffffff;
    poolIds[1] = 0xffffffff;
    poolIds[3] = 0xffffffff;
}
