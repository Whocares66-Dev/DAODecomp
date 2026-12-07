#pragma once
// Verified/updated from exe witnesses (member_witness.py + DefineMMHTemplates
// 0x005A7900). sizeof >= 0x33C (DefinePHYTemplates 0x005AA420 writes a dword at
// +0x338), 0 virtual slots.
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Gff4/FlatFile.h"
#include "Gff4/FlatRef.h"
#include "WStringMap.h"
#include <string>
#include <vector>
#include <stddef.h>
class XML_Document_Node;
class WideStringStream;
namespace Physics
{
class MemoryStream;
}

namespace GraphicsStructures
{
class StreamData;
class MeshChunk;
class VertexElement;
class XMLToGff4Converter;
// nodeStack holds this enum in DAOrigins.exe (its ECDynArray::s_default is 0x00C3239C, distinct from
// ECDynArray<unsigned int>::s_default 0x00C313C0).
enum XMLNodeType
{
    XMLNodeType_None = 0
};
int __stdcall ParseNodeType(const ECBase::ECString &name);  // 0x00597530
int __cdecl GetExportValueId(ECBase::ECString *name);       // 0x0055D770
int __cdecl ParseVertexSemantic(ECBase::ECString *name);    // 0x005B3AF0
int __cdecl ParseVertexElementType(ECBase::ECString *name); // 0x005B3C40
int __cdecl ParsePrimitiveType(ECBase::ECString *name);     // 0x005B3DD0
int __cdecl ParseIndexType(ECBase::ECString *name);         // 0x005B3DF0
class XMLToGff4Converter
{
  public:
    bool BuildMMH(unsigned char **outData, int *outSize,
                  unsigned int platform); // 0x005AB820
    bool BuildPHY(unsigned char **outData, int *outSize, unsigned char *hasPhysics,
                  unsigned int platform); // 0x005AB880
    // Called with this in ecx; this is unused (callers load it before the call).
    int ParseExportControllerType(ECBase::ECString *name);                // 0x00596980
    int ParseShapeType(ECBase::ECString *name);                           // 0x00596C60
    int ParseJointType(ECBase::ECString *name);                           // 0x00596CF0
    int ParseEmitterAttachmentType(ECBase::ECString *name);               // 0x00597000
    void ReadIntListFromStream(WideStringStream *stream, std::vector<unsigned int> *list);     // 0x005B4160
    void ReadFloatListFromStream(WideStringStream *stream, std::vector<float> *list);   // 0x005B4200
    void ReadUShortListFromStream(WideStringStream *stream, std::vector<unsigned short> *list);  // 0x005B42A0
    int GetCurrentNodeType();                                             // 0x00599E80
    void PopNodeType();                                                   // 0x00599F00
    void PushNodeType(const ECBase::ECString &name);                      // 0x0059D380
    void ReadXMLData(XML_Document_Node *node, Gff4::FlatRef *out);                              // 0x0059DD60
    StreamData *ReadXMLStreamData(XML_Document_Node *xmlNode);                         // 0x005B48A0
    void StoreSpawnVolumeData(StreamData *stream, Gff4::FlatRef *dstRef); // 0x0059D560
    XMLToGff4Converter(const char *xml, int size);                        // 0x005A60D0
    ~XMLToGff4Converter();                                                // 0x0057A550
    void DefineMMHTemplates(void *xmlNode,
                            Gff4::FlatFile *flatFile);         // 0x005A7900
    void DefinePHYTemplates(Gff4::FlatFile *flatFile);         // 0x005AA420
    void ReadXMLModelNodes(void *xmlNode, Gff4::FlatRef *ref); // 0x005A78E0
    unsigned char ReadXMLPhysicsNodes(void *xmlNode,
                                      Gff4::FlatRef *ref); // 0x005A78F0
    int ParseCollisionObjectType(const ECBase::ECString &staticValue,
                                 const ECBase::ECString &kinematicValue); // 0x00596C20
    int ParseCollisionGroup(const ECBase::ECString &groupName);           // 0x00596E40
    void ReadXMLCollisionObject(XML_Document_Node *xmlNode,
                                Gff4::FlatRef *flatRef);         // 0x00598CB0
    void ReadFloatFromStream(std::wistream *stream, float *out); // 0x005B4340
    void *ReadByteFromStream(std::wistream &stream,
                             unsigned char &out); // 0x005B3E30
    void ReadXMLJointPulley(XML_Document_Node *node,
                            Gff4::FlatRef *ref); // 0x0059BB60
    void ReadXMLJointD6(XML_Document_Node *xmlNode,
                        Gff4::FlatRef *ref); // 0x0059A400
    void ReadXMLNodeEmitter(XML_Document_Node *node,
                            Gff4::FlatRef *out); // 0x0059FD70
    void ReadXMLNodeCloth(XML_Document_Node *node,
                          Gff4::FlatRef *out);                      // 0x005A28B0
    int ParseEmitterType(ECBase::ECString *name);                               // 0x00596AA0 (ReadXMLNodeEmitter 0x0059FD70
                                                                    // loads ecx=this before the call)
    unsigned char ParseFlipbookType(ECBase::ECString *name);                    // 0x00596AC0
    int ParseOrientationBehavior(ECBase::ECString *name);                       // 0x00596B00
    int ParseParticleInheritance(ECBase::ECString *name);                       // 0x00596B80
    void ReadVector4FromStream(WideStringStream *stream, float *out);           // 0x005B40A0
    void ReadVector3FromStream(WideStringStream *stream, float *out);           // 0x005B4060
    void ReadIntAndVector3FromStream(void *stream, void *out);      // 0x005B4120
    void ReadFloatsFromStream(void *stream, int count, float *out); // 0x005B47C0
    int ParseClothAttachmentType(ECBase::ECString *typeName);                   // 0x00596DF0
    // ret 0xC; the library calls it ObjectNodeClothBlueprint::CookClothMesh, but
    // its only caller ReadXMLNodeCloth (0x005A3F95) passes the converter in ecx
    // and the body reads meshChunk +0xB8 from it.
    Physics::MemoryStream *CookClothMesh(MeshChunk *meshChunk, std::vector<unsigned int> *vertexMasses,
                                         std::vector<unsigned int> *vertexFlags); // 0x00597B20
    Physics::MemoryStream *CookPHYMeshShape(std::vector<float> *vertices, std::vector<unsigned int> *indices, bool convex, int axis,
                                            float extent);           // 0x005996E0
    void ParseVector3Text(const ECBase::ECString &text, float *out); // 0x005B4360
    void ParseVector4Text(const ECBase::ECString &text, float *out); // 0x005B4400
    void ParseIntAndVector3Text(const ECBase::ECString &text,
                                void *out); // 0x005B4720
    void ParseFloatsText(const ECBase::ECString &text, int count,
                         float *out); // 0x005B47F0

    void ReadXMLAgeMap(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);                    // 0x00597F60
    void ReadXMLReflectionMap(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);             // 0x0059FA80
    void ReadXMLNodeEmitterGroup(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);          // 0x005A20C0
    void ReadXMLNodeTerrain(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);               // 0x005A2360
    void ReadXMLAttribute(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);                 // 0x005A24B0
    void ReadXMLNodeWeapontrail(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);           // 0x0059F100
    void ReadXMLNodeCrustHierarchy(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);        // 0x005A2740
    void ReadXMLNamedNode(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);                 // 0x005A2830
    void ReadXMLVertexData(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);                // 0x00597170
    void ReadXMLIndexData(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);                 // 0x00597220
    void ReadXMLAgeMapElement(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);             // 0x00598010
    void ReadXMLSpawnVolume(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);               // 0x005982A0
    void ReadXMLTranslation(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);               // 0x005988F0
    void ReadXMLRotation(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);                  // 0x005989A0
    void ReadXMLScale(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);                     // 0x00598A50
    void ReadXMLVertexMasses(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);              // 0x00598AF0
    void ReadXMLVertexFlags(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);               // 0x00598BD0
    void ReadXMLShapeBox(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);                  // 0x00598FD0
    void ReadXMLShapeCapsule(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);              // 0x00599130
    void ReadXMLShapeSphere(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);               // 0x00599300
    void ReadXMLJointDistance(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);             // 0x00599400
    void ReadXMLBoundingBox(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);               // 0x0059A2E0
    void ReadXMLJointRevolute(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);             // 0x0059C110
    void ReadXMLJointSpherical(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);            // 0x0059C740
    void DeleteAllStreamData(void *arg);                                                       // 0x0059D260
    void ReadPHYMeshShape(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);                 // 0x0059D8F0
    void StorePHYMeshShapeCookedData(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);      // 0x0059DBB0
    void ReadXMLModelHierarchy(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef, bool flag); // 0x0059DE20
    void ReadXMLNodeMesh(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef, bool flag);       // 0x0059E5F0
    void ReadXMLNode(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef, bool flag);           // 0x0059EEC0
    void ReadXMLNodeLight(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef, bool flag);      // 0x0059F320
    void ReadXMLNodeAmbientLight(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);          // 0x0059F8D0
    void ReadXMLIrradianceMap(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);             // 0x0059FB00
    void ReadXMLSplatParticle(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);             // 0x005A1960
    void ReadXMLEmitterAttachment(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);         // 0x005A2190
    void ReadXMLExport(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);                    // 0x005A2580
    void WriteMeshChunk(XML_Document_Node *xmlNode, Gff4::FlatRef *out);                       // 0x005A4070
    void WriteVertexDeclaratorElement(VertexElement *element, Gff4::FlatRef *ref);             // 0x00598ED0
    void ReadXMLClothAttachment(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);           // 0x005A4770
    void ReadXMLShape(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);                     // 0x005A4AD0
    void ReadXMLJoint(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);                     // 0x005A5620
    void ReadXMLModelNodes(XML_Document_Node *xmlNode, Gff4::FlatRef *ref);                    // 0x005A62B0
    unsigned char ReadXMLPhysicsNodes(XML_Document_Node *xmlNode, Gff4::FlatRef *ref);         // 0x005A7090
    void ReadMatrix4FromStream(WideStringStream *stream, float *out);                          // 0x005B40E0
    void ParseMatrix4Text(const ECBase::ECString &text, float *out);                           // 0x005B44A0
    void ParseIntListText(const ECBase::ECString &text, std::vector<unsigned int> *intVector);                      // 0x005B4540
    void ParseFloatText(const ECBase::ECString &text, float *out);                             // 0x005B45E0
    void ParseFloatListText(const ECBase::ECString &text, std::vector<float> *floatVector);                  // 0x005B4680

    XML_Document_Node **root;                  // +0x0
    char pad_0004[0x4];                        // +0x4 nothing proves a field here
    ECBase::ECString s08;                      // +0x8
    ECBase::ECString s24;                      // +0x24
    ECBase::ECString s40;                      // +0x40
    std::vector<unsigned int> v05c;            // +0x5C (storage freed at +0x60 in ~XMLToGff4Converter 0x0057A550)
    std::vector<unsigned int> v06c;            // +0x6C (storage freed at +0x70 in ~XMLToGff4Converter 0x0057A550)
    std::vector<unsigned int> clothPoints;     // +0x7C (cleared in ReadXMLNodeCloth 0x005A28B0)
    std::vector<unsigned int> clothIndices;    // +0x8C (cleared in ReadXMLNodeCloth 0x005A28B0)
    bool f9c;                                  // +0x9C structs.csv
    bool f9d;                                  // +0x9D structs.csv
    char pad_009E[0x2];                        // +0x9E nothing proves a field here
    int unkA0;                                 // +0xA0 (zeroed in the constructor 0x005A60D0)
    bool fA4;                                  // +0xA4 structs.csv
    char pad_00A5[0x3];                        // +0xA5 nothing proves a field here
    ECBase::ECDynArray<StreamData *> v0a8;     // +0xA8
    MeshChunk *meshChunk;                      // +0xB8
    float shapeVolume;                         // +0xBC
    ECBase::ECDynArray<XMLNodeType> nodeStack; // +0xC0 (ECDynArray<XMLNodeType>(0), ICF-folded to 0x0086CEA0)
    unsigned int boneIndexCount;               // +0xD0 (zeroed in the constructor 0x005A60D0)
    WStringMap<Gff4::FlatRef> l0d4;            // +0xD4 (constructed with a null FlatRef default in 0x005A60D0)
    Gff4::FlatFile f108;                       // +0x108
    Gff4::FlatFile f1b4;                       // +0x1B4
    int tmplNode;                              // +0x260
    int tmplMesh;                              // +0x264
    int tmplPointLight;                        // +0x268
    int tmplAmbientLight;                      // +0x26C
    int tmplLightProbe;                        // +0x270
    int tmplIrradiance;                        // +0x274
    int tmplReflection;                        // +0x278
    int tmplEmitter;                           // +0x27C
    int tmplAgeMap;                            // +0x280
    int tmplAgeMapElement;                     // +0x284
    int tmplSplat;                             // +0x288
    int tmplSpawnVolume;                       // +0x28C
    int tmplEmitterAttachmentList;             // +0x290
    int tmplEmitterAttachment;                 // +0x294
    int tmplTerrain;                           // +0x298
    int unk29C;                                // +0x29C
    int tmplCloth;                             // +0x2A0
    int tmplCrust;                             // +0x2A4
    int tmplMeshGroup;                         // +0x2A8
    int tmplVertexDecl;                        // +0x2AC
    int tmplClothAttachmentList;               // +0x2B0
    int tmplClothAttachment;                   // +0x2B4
    char pad_02B8[0x8];                        // +0x2B8
    int tmplTranslation;                       // +0x2C0
    int tmplRotation;                          // +0x2C4
    int tmplScale;                             // +0x2C8
    int tmplAttribute;                         // +0x2CC
    int tmplExport;                            // +0x2D0
    int tmplBoundingBox;                       // +0x2D4
    int tmplBounds;                            // +0x2D8
    int tmplData;                              // +0x2DC
    int tmplUserProp;                          // +0x2E0
    int tmplSnap;                              // +0x2E4
    int tmplEmitterTarget;                     // +0x2E8
    int tmplWeaponTrail;                       // +0x2EC
    int tmplEmitterGroup;                      // +0x2F0
    int tmplPhyCollisionObject;                // +0x2F4 (DefinePHYTemplates 0x005AA420)
    int tmplPhyShape;                          // +0x2F8
    int tmplPhyBox;                            // +0x2FC
    int tmplPhyCapsule;                        // +0x300
    int tmplPhySphere;                         // +0x304
    int tmplPhyMesh;                           // +0x308
    int tmplPhyConvex;                         // +0x30C
    int tmplPhyJoint;                          // +0x310
    int tmplPhyCylinder;                       // +0x314
    int tmplPhyJointD6;                        // +0x318
    int tmplPhyDistance;                       // +0x31C
    int tmplPhyFixed;                          // +0x320
    int tmplPhyPrismatic;                      // +0x324 (jpip)
    int tmplPhy328;                            // +0x328 (indexed by ReadXMLJoint 0x005A5620)
    int tmplPhyPrismaticSpring;                // +0x32C (jprs)
    int tmplPhyPulley;                         // +0x330 (jply)
    int tmplPhyRevolute;                       // +0x334 (jrev)
    int tmplPhySpherical;                      // +0x338 (jsph)
};
} // namespace GraphicsStructures
typedef char
    GraphicsStructures__XMLToGff4Converter_off_root[offsetof(GraphicsStructures::XMLToGff4Converter, root) == 0x0 ? 1
                                                                                                                  : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_s08[offsetof(GraphicsStructures::XMLToGff4Converter, s08) == 0x8
                                                                ? 1
                                                                : -1];
typedef char
    GraphicsStructures__XMLToGff4Converter_off_s24[offsetof(GraphicsStructures::XMLToGff4Converter, s24) == 0x24 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__XMLToGff4Converter_off_s40[offsetof(GraphicsStructures::XMLToGff4Converter, s40) == 0x40 ? 1
                                                                                                                 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_v05c
    [offsetof(GraphicsStructures::XMLToGff4Converter, v05c) == 0x5C ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_v06c
    [offsetof(GraphicsStructures::XMLToGff4Converter, v06c) == 0x6C ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_clothPoints
    [offsetof(GraphicsStructures::XMLToGff4Converter, clothPoints) == 0x7C ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_clothIndices
    [offsetof(GraphicsStructures::XMLToGff4Converter, clothIndices) == 0x8C ? 1 : -1];
typedef char
    GraphicsStructures__XMLToGff4Converter_off_f9c[offsetof(GraphicsStructures::XMLToGff4Converter, f9c) == 0x9C ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__XMLToGff4Converter_off_f9d[offsetof(GraphicsStructures::XMLToGff4Converter, f9d) == 0x9D ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__XMLToGff4Converter_off_fA4[offsetof(GraphicsStructures::XMLToGff4Converter, fA4) == 0xA4 ? 1
                                                                                                                 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_v0a8
    [offsetof(GraphicsStructures::XMLToGff4Converter, v0a8) == 0xA8 ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_nodeStack
    [offsetof(GraphicsStructures::XMLToGff4Converter, nodeStack) == 0xC0 ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_l0d4
    [offsetof(GraphicsStructures::XMLToGff4Converter, l0d4) == 0xD4 ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_f108
    [offsetof(GraphicsStructures::XMLToGff4Converter, f108) == 0x108 ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_f1b4
    [offsetof(GraphicsStructures::XMLToGff4Converter, f1b4) == 0x1B4 ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_tmplNode
    [offsetof(GraphicsStructures::XMLToGff4Converter, tmplNode) == 0x260 ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_tmplData
    [offsetof(GraphicsStructures::XMLToGff4Converter, tmplData) == 0x2DC ? 1 : -1];
typedef char GraphicsStructures__XMLToGff4Converter_off_tmplEmitterGroup
    [offsetof(GraphicsStructures::XMLToGff4Converter, tmplEmitterGroup) == 0x2F0 ? 1 : -1];
typedef char
    GraphicsStructures__XMLToGff4Converter_size[sizeof(GraphicsStructures::XMLToGff4Converter) == 0x33C ? 1 : -1];
