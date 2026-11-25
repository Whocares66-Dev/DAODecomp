#pragma once
// CSpeedTreeRT: the SpeedTree SDK's tree class (statically linked into the exe; its members are the library names
// 0x0090A40A..0x0090A554, e.g. the constructor 0x0090A530 that GraphicsStructures::SpeedTreeModel's constructor
// 0x005355DC calls on its own address). The exe shows no size, so no data is declared here:
// only the members the matched code calls, and the SDK's nested types the exe uses.
class CSpeedTreeRT {
public:
    virtual ~CSpeedTreeRT();  // the one virtual: SpeedTreeModel (the only class derived from it) has a one-slot vftable and its constructor calls 0x0090A530 on offset 0, then stores its own vftable there (0x005355F1)
    CSpeedTreeRT();   // 0x0090A530, called on the model by GraphicsStructures::SpeedTreeModel::SpeedTreeModel (0x005355DC)
    // 0x20 bytes at SpeedTreeModel+0x19C: constructor 0x0090A52A (0x00535607); the eight floats are the structs.csv rows
    // SpeedTreeModel.lightScalarGlobal..billboardScalarZ (+0x19C..+0x1B8, one witness each, see SpeedTreeModel.h)
    struct SLightShaderParams {
        SLightShaderParams();
        float lightScalarGlobal;       // +0x00
        float lightScalarBranch;       // +0x04
        float lightScalarFrond;        // +0x08
        float lightScalarLeaf;         // +0x0C
        float materialAmbientScalar;   // +0x10
        float billboardScalarY;        // +0x14
        float billboardScalarX;        // +0x18
        float billboardScalarZ;        // +0x1C
    };
    // 0x198 bytes: constructed by 0x0090A518 at KindGeometry+0x28 (0x005354A1..0x005354A9; structs.csv KindGeometry.sdkGeometry)
    struct SGeometry {
        SGeometry();   // 0x0090A518
        ~SGeometry();
        char _Bytes[0x198];
    };
    class SLodValues {
    public:
        int branchLod; float kindAlpha0; int frondLod; float kindAlpha1; int leaf0, leaf1; float kindAlpha2, kindAlpha3, fade;
        SLodValues();
    };
    unsigned int GetNumLeafLodLevels() const;  // 0x0090A404 (speedtreert.dll import; the dll's mangled names are ...QBE: const)
    int GetNumBranchLodLevels() const;   // 0x0090A55A
    int GetNumFrondLodLevels() const;    // 0x0090A560
    void GetLodValues(SLodValues*, float);
    void GetBoundingBox(float*);
    int GetNumCollisionObjects();
    void GetCollisionObject(int, int*, float*, float*, float*);
};
