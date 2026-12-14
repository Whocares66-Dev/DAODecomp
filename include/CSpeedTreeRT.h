#pragma once
// CSpeedTreeRT: the SpeedTree SDK's tree class (statically linked into the exe;
// its members are the library names 0x0090A40A..0x0090A554, e.g. the
// constructor 0x0090A530 that GraphicsStructures::SpeedTreeModel's constructor
// 0x005355DC calls on its own address). The exe shows no size, so no data is
// declared here: only the members the matched code calls, and the SDK's nested
// types the exe uses.
namespace GraphicsStructures
{
struct LeafLod;
}
class CSpeedTreeAllocator;

class CSpeedTreeRT
{
  public:
    virtual ~CSpeedTreeRT(); // the one virtual: SpeedTreeModel (the only class
                             // derived from it) has a one-slot vftable and its
                             // constructor calls 0x0090A530 on offset 0, then
                             // stores its own vftable there (0x005355F1)
    CSpeedTreeRT();          // 0x0090A530, called on the model by
                             // GraphicsStructures::SpeedTreeModel::SpeedTreeModel
                             // (0x005355DC)
    // the SDK's own deallocation (import thunk 0x0090A554): SpeedTreeModel's
    // scalar deleting destructor 0x00536E60 frees the model with it (0x00536E70)
    static void operator delete(void *p);
    enum ELightingMethod
    {
    };
    enum EWindMethod
    {
    };
    // 0x20 bytes at SpeedTreeModel+0x19C: constructor 0x0090A52A (0x00535607);
    // the eight floats are the structs.csv rows
    // SpeedTreeModel.lightScalarGlobal..billboardScalarZ (+0x19C..+0x1B8, one
    // witness each, see SpeedTreeModel.h)
    struct SLightShaderParams
    {
        SLightShaderParams();
        float lightScalarGlobal;     // +0x00
        float lightScalarBranch;     // +0x04
        float lightScalarFrond;      // +0x08
        float lightScalarLeaf;       // +0x0C
        float materialAmbientScalar; // +0x10
        float billboardScalarY;      // +0x14
        float billboardScalarX;      // +0x18
        float billboardScalarZ;      // +0x1C
    };
    // 0x198 bytes: constructed by 0x0090A518 at KindGeometry+0x28
    // (0x005354A1..0x005354A9; structs.csv KindGeometry.sdkGeometry)
    struct SGeometry
    {
        SGeometry(); // 0x0090A518
        ~SGeometry();
        struct IndexedGeometry
        {
            unsigned int unk00;
            const int *stripCounts;
            const int *const *stripLengths;
            const void *const *const *strips;
            unsigned int vertexCount;
            const unsigned int *colors; // +0x14, WriteVertices color case at 0x0053402B
            const float *normals, *binormals, *tangents, *positions;
            const float *windWeights[2];               // +0x28, +0x2C: WriteVertices 0x005340DA..0x005340DD
            const unsigned char *windMatrixIndices[2]; // +0x30, +0x34: WriteVertices 0x005340E0..0x005340E3
            unsigned int pad38[2];
            // BuildGeometry maps the final TEXCOORD to slot 7 (0x00533D33).
            const float *texCoords[8]; // +0x40..+0x5C, indexed at 0x0053415E
        } indexed[2];
        unsigned int unkC0;
        GraphicsStructures::LeafLod *leafLods;
        float billboardWidth, billboardHeight;
        unsigned int billboardCount;
        const float *billboardData;
        unsigned int padD8[8];
        float billboardScale;
        unsigned int padFC[39];
        // The SDK's 360-degree billboard scratch (constructor 0x0090A48E, an import
        // thunk: ??0S360Billboard@SGeometry@CSpeedTreeRT@@QAE@XZ, slot 0x00ADA3FC).
        // UpdateShaderConstants (0x00530DB0) reads three pointers from it at +0x1C,
        // +0x20, +0x24 (the four-vector normal, binormal and tangent tables, see
        // SpeedTreeModel.h); it is a 16-byte-aligned local there. Its size is not
        // proven (at least 0x28): the bytes before the pointers are padding.
        struct __declspec(align(16)) S360Billboard
        {
            S360Billboard(); // 0x0090A48E (imported)
            unsigned int pad00[7];
            float *normals;   // +0x1C
            float *binormals; // +0x20
            float *tangents;  // +0x24
        };
    };
    // The SDK's map bank (constructor 0x0090A47C, destructor 0x0090A470: import
    // thunks of ??0SMapBank@CSpeedTreeRT@@QAE@XZ and
    // ??1SMapBank@CSpeedTreeRT@@QAE@XZ, slots 0x00ADA3F0 and 0x00ADA3E8).
    // SetupMaterials (0x0052F9C0) keeps one as a local, filled by GetMapBank, and
    // reads a char* at +0x1C (the shadow map path). The size is not proven (at
    // least 0x20); the rest is padding.
    struct SMapBank
    {
        SMapBank();  // 0x0090A47C (imported)
        ~SMapBank(); // 0x0090A470 (imported)
        const char **branchMaps;
        unsigned int leafMapCount;
        const char ***leafMaps;
        unsigned int unk0C;
        const char ***frondMaps;
        const char **compositeMaps;
        const char **billboardMaps; // +0x18, BuildBillboards reads the diffuse and normal map paths.
        char *shadow;               // +0x1C
    };
    struct SLodValues
    {
        int branchLod;
        float branchAlpha;
        int frondLod;
        float frondAlpha;
        int leafLod0, leafLod1;
        float leafAlpha0, leafAlpha1, billboardFade;
        SLodValues();
    };
    void GetGeometry(SGeometry &geometry, unsigned int kind); // 0x0090A3FE
    void GetMapBank(SMapBank &maps) const;                    // 0x0090A476
    EWindMethod GetBranchWindMethod() const;                  // 0x0090A4B8
    ELightingMethod GetBranchLightingMethod() const;          // 0x0090A4BE
    int GetNumLeafLodLevels() const;                          // 0x0090A404 (speedtreert.dll import)
    int GetNumBranchLodLevels() const;                        // 0x0090A55A
    int GetNumFrondLodLevels() const;                         // 0x0090A560
    void DeleteBranchGeometry();                              // 0x0090A416
    void DeleteFrondGeometry();                               // 0x0090A410
    void DeleteLeafGeometry();                                // 0x0090A40A
    void GetLodValues(SLodValues &, float);
    void GetBoundingBox(float *) const;
    int GetNumCollisionObjects();
    enum ECollisionObjectType
    {
        CO_SPHERE,
        CO_CAPSULE,
        CO_BOX
    };
    void GetCollisionObject(unsigned int, ECollisionObjectType &, float *, float *, float *);
    bool LoadTree(const unsigned char *data, unsigned int size);
    static const char *GetCurrentError();
    static void SetNumWindMatrices(int n);
    void SetBranchLightingMethod(ELightingMethod m);
    void SetLeafLightingMethod(ELightingMethod m);
    void SetFrondLightingMethod(ELightingMethod m);
    void SetBranchWindMethod(EWindMethod m);
    void SetLeafWindMethod(EWindMethod m);
    void SetFrondWindMethod(EWindMethod m);
    void SetTreeSize(float a, float b);
    bool Compute(const float *p, unsigned a, bool b);
    const float *GetBranchMaterial() const;
    const float *GetLeafMaterial() const;
    const float *GetFrondMaterial() const;
    void GetLightShaderParams(SLightShaderParams &p) const;
    void SetLeafRockingState(bool on);
    static void __cdecl SetDropToBillboard(bool on);
    static void SetTextureFlip(bool on);
    static void SetAllocator(CSpeedTreeAllocator *allocator);                 // 0x0090A3F8
    float GetLeafLightingAdjustment() const;                                  // 0x0090A482
    static void GetCamera(float *position, float *direction);                 // 0x0090A440
    static void GetCameraAngles(float &azimuth, float &pitch);                // 0x0090A434
    static void SetCamera(const float *position, const float *direction);     // 0x0090A446
    static void UpdateBillboardLighting(SGeometry::S360Billboard &billboard); // 0x0090A488
    void DeleteTransientData();                                               // 0x0090A4A0
};
