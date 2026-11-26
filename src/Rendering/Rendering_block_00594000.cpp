#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "Physics/ClothMeshPrototype.h"  // verified class header (tools/adopt.py)
#include "Physics/MemoryStream.h"  // verified class header (tools/adopt.py)
#include <string>
#include <new>
#include "Physics/PhysicsManager.h"
#include "XML_Document_Node.h"  // verified class header (tools/adopt.py)
#include "Gff4/FlatRef.h"  // verified class header (tools/adopt.py)

namespace GraphicsStructures {
class ModelHierarchyReader {
public:
    char pad0[0x24];
    Multithreading::SynchSafePointer<void> blueprint;  // +0x24 (an ObjectBlueprint)
    void* ReadObjectBlueprint(void* structReader);
    bool FinishOwnBlueprint();
    bool ReadGff4(const void* image, unsigned int size);
};
}

static __forceinline bool CheckHeader(const void* image, unsigned int size)
{
    if (image == 0 || size <= 0x1c) return false;
    if (*(const int*)image != 0x20464647) return false;
    if (*(const int*)((const char*)image + 4) == 0x302e3456) return true;
    return false;
}

namespace ECBase {

}

namespace GraphicsStructures {
unsigned char __stdcall ParseFlipbookType(void* name);
}

namespace ECBase {

}

namespace GraphicsStructures {
int __stdcall ParseOrientationBehavior(void* name);
}

namespace ECBase {

}

namespace GraphicsStructures {
int __stdcall ParseParticleInheritance(void* name);
}

namespace ECBase {

}

namespace GraphicsStructures {
int __stdcall ParseCollisionObjectType(void* staticValue, void* kinematicValue);
}

namespace ECBase {

}

namespace GraphicsStructures {
int __stdcall ParseShapeType(void* typeName);
}

namespace ECBase {

}

namespace GraphicsStructures {
int __stdcall ParseJointType(void* typeName);
}

namespace ECBase {

}

namespace GraphicsStructures {
int __stdcall ParseClothAttachmentType(void* typeName);
}

// The original narrow-string constructor is absent from the verified string header.
// Keep its external ABI and the lifetime of the 0x1C-byte temporary explicit.
class CollisionGroupName {
    int storage[sizeof(std::wstring) / sizeof(int)];
    void FUN_004C4140(const char* text);
    void FUN_004C0DB0();
public:
    __forceinline CollisionGroupName(const char* text) { FUN_004C4140(text); }
    __forceinline ~CollisionGroupName() { FUN_004C0DB0(); }
};
namespace GraphicsStructures {
int __stdcall ParseCollisionGroup(void* groupName);
}

namespace GraphicsStructures {
int __stdcall ParseEmitterAttachmentType(void* name);
}

// The literal is the caller's temporary (no /GS buffer cookie).
static __forceinline bool EqualsNoCase(ECBase::ECString* name, const ECBase::ECString& other)
{
    return name->EqualsNoCase((ECBase::ECString*)&other);
}

namespace ECBase {  }
namespace GraphicsStructures { int __stdcall ParseNodeType(ECBase::ECString* name); }

struct MeshChunk {
    int pad0[8];
    void* vertexData;   // +0x20
    int pad1[2];
    int unk2c;          // +0x2c
    int pad2;
    int unk34;          // +0x34
    int unk38;          // +0x38
    int unk3c;          // +0x3c
    int pad3[3];
    int unk4c;          // +0x4c
};

struct Range {
    int pad;
    char* first;        // +4
    char* last;         // +8
};

namespace GraphicsStructures {
unsigned int GetVertexStride(void* elements);
}
void __cdecl _invalid_parameter_noinfo();

namespace GraphicsStructures {
class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
public:
    ObjectNodeBlueprint();
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    int pad[(0xb8 - 4) / 4];
    MeshChunk* meshChunk;   // +0xb8
    int pad2[(0x130 - 0xbc) / 4];
};

class ClothDescription {
public:
    ~ClothDescription();
};

class ClothSimObject {
public:
    virtual ~ClothSimObject();
};

class ObjectNodeClothBlueprint : public GraphicsStructures::ObjectNodeBlueprint {
public:
    ObjectNodeClothBlueprint();
    virtual ~ObjectNodeClothBlueprint();
    virtual void* Instantiate(void** cursor, void* a2, void* owner, void* a4, void* a5, void* a6);
    virtual unsigned int GetNodeSize();
    std::wstring w130;
    std::wstring w14C;
    std::wstring w168;
    char b184;
    char pad185[3];
    int pad188[2];
    ClothDescription* clothDesc;
    ClothSimObject* sim;
    int i190;

    void* CookClothMesh(void* meshData, void* points, void* indices);
};
}

// Field view of the prototype header's opaque payload, starting after its vptr.
struct ClothMeshPayload {
    int unk04, count08, stride0c, unk10, unk14, unk18, flags1c, unk20, unk24;
    char* points28;
    char* indices2c;
    int unk30;
    float tolerance34;
};

// Use scalar storage so the opaque header padding does not introduce a GS buffer.
struct ClothMeshStorage {
    int vptr;
    ClothMeshPayload data;
    ClothMeshStorage(float tol) {
        new (this) Physics::ClothMeshPrototype;
    data.unk04 = 0;
    data.count08 = 0;
    data.stride0c = 0;
    data.unk10 = 0;
    data.unk14 = 0;
    data.unk18 = 0;
    data.flags1c = 0;
    data.unk20 = 0;
    data.unk24 = 0;
    data.points28 = 0;
    data.indices2c = 0;
    data.unk30 = 0;
    data.tolerance34 = tol;
    }
    ~ClothMeshStorage() {
        reinterpret_cast<Physics::ClothMeshPrototype*>(this)->Physics::ClothMeshPrototype::~ClothMeshPrototype();
    }
    Physics::ClothMeshPrototype* get() { return reinterpret_cast<Physics::ClothMeshPrototype*>(this); }
};

extern ECBase::ECString g_emptyString;


namespace GraphicsStructures {
void __stdcall ReadXMLAgeMap(void* xmlNode, void* flatRef);
}

// From src/Rendering/0x00596830_GraphicsStructures_ModelHierarchyReader_ReadGff4.cpp
// FUNCTION: 0x00596830
bool GraphicsStructures::ModelHierarchyReader::ReadGff4(const void* image, unsigned int size)
{
    int reader[4];
    unsigned int viewStorage[2];
    Gff4::ImageView& view = *(Gff4::ImageView*)viewStorage;
    view.unk0 = (unsigned int)image;
    view.unk4 = size;
    bool valid = image != 0 && size > 0x1c && *(const int*)image == 0x20464647 && *(const int*)((const char*)image + 4) == 0x302e3456;
    if (!valid) {
        return false;
    }
    view.GetRootStructReader(reader);
    blueprint = ReadObjectBlueprint(reader);
    if (blueprint.target == 0) {
        return false;
    }
    return FinishOwnBlueprint();
}

// From src/Rendering/0x00596AC0_GraphicsStructures_ParseFlipbookType.cpp
// FUNCTION: 0x00596AC0
unsigned char __stdcall GraphicsStructures::ParseFlipbookType(void* name)
{
    ECBase::ECString* s = (ECBase::ECString*)name;
    unsigned char r = 0;
    if (s->EqualsNoCase(L"ContactSheet")) {
        r = 1;
    } else if (s->EqualsNoCase(L"Volume")) {
        r = 2;
    }
    return r;
}

// From src/Rendering/0x00596B00_GraphicsStructures_ParseOrientationBehavior.cpp
// FUNCTION: 0x00596B00
int __stdcall GraphicsStructures::ParseOrientationBehavior(void* name)
{
    ECBase::ECString* s = (ECBase::ECString*)name;
    if (s->EqualsNoCase(L"None"))
        return 0;
    if (s->EqualsNoCase(L"BillboardToEmitterZ"))
        return 1;
    if (s->EqualsNoCase(L"BillboardToWorldZ"))
        return 2;
    if (s->EqualsNoCase(L"AlignedToParticleDirection"))
        return 3;
    return s->EqualsNoCase(L"AlignedToWorldZ") ? 4 : 0;
}

// From src/Rendering/0x00596B80_GraphicsStructures_ParseParticleInheritance.cpp
// FUNCTION: 0x00596B80
int __stdcall GraphicsStructures::ParseParticleInheritance(void* name)
{
    ECBase::ECString* s = (ECBase::ECString*)name;
    if (s->EqualsNoCase(L"None"))
        return 0;
    if (s->EqualsNoCase(L"InheritFromEmitter"))
        return 1;
    if (s->EqualsNoCase(L"InheritFromParent"))
        return 2;
    if (s->EqualsNoCase(L"InheritFromObjectBase"))
        return 3;
    if (s->EqualsNoCase(L"InheritFromParentToolsetHack"))
        return 4;
    return s->EqualsNoCase(L"InheritFromObjectBaseToolsetHack") ? 5 : 0;
}

// From src/Rendering/0x00596C20_GraphicsStructures_ParseCollisionObjectType.cpp
// FUNCTION: 0x00596C20
int __stdcall GraphicsStructures::ParseCollisionObjectType(void* staticValue, void* kinematicValue)
{
    ECBase::ECString* s = (ECBase::ECString*)staticValue;
    if (s->EqualsNoCase(L"true") != 0) {
        return 2;
    }
    ECBase::ECString* k = (ECBase::ECString*)kinematicValue;
    char r = k->EqualsNoCase(L"true");
    return (r != 0) ? 1 : 0;
}

// From src/Rendering/0x00596C60_GraphicsStructures_ParseShapeType.cpp
// FUNCTION: 0x00596C60
int __stdcall GraphicsStructures::ParseShapeType(void* typeName)
{
    ECBase::ECString* s = (ECBase::ECString*)typeName;
    if (s->EqualsNoCase(L"Box"))
        return 2;
    if (s->EqualsNoCase(L"Capsule"))
        return 3;
    if (s->EqualsNoCase(L"Sphere"))
        return 1;
    if (s->EqualsNoCase(L"Mesh"))
        return 5;
    return s->EqualsNoCase(L"Convex") ? 4 : -1;
}

// From src/Rendering/0x00596CF0_GraphicsStructures_ParseJointType.cpp
// FUNCTION: 0x00596CF0
int __stdcall GraphicsStructures::ParseJointType(void* typeName)
{
    ECBase::ECString* s = (ECBase::ECString*)typeName;
    if (s->EqualsNoCase(L"Cylindrical")) {
        return 0;
    }
    if (s->EqualsNoCase(L"6DOF")) {
        return 1;
    }
    if (s->EqualsNoCase(L"Distance")) {
        return 2;
    }
    if (s->EqualsNoCase(L"Fixed")) {
        return 3;
    }
    if (s->EqualsNoCase(L"PointInPlane")) {
        return 4;
    }
    if (s->EqualsNoCase(L"PointOnLine")) {
        return 5;
    }
    if (s->EqualsNoCase(L"Prismatic")) {
        return 6;
    }
    if (s->EqualsNoCase(L"Pulley")) {
        return 7;
    }
    if (s->EqualsNoCase(L"Revolute")) {
        return 8;
    }
    return s->EqualsNoCase(L"Spherical") ? 9 : -1;
}

// From src/Rendering/0x00596DF0_GraphicsStructures_ParseClothAttachmentType.cpp
// FUNCTION: 0x00596DF0
int __stdcall GraphicsStructures::ParseClothAttachmentType(void* typeName)
{
    ECBase::ECString* s = (ECBase::ECString*)typeName;
    if (s->EqualsNoCase(L"CollidingShapes")) {
        return 1;
    }
    if (s->EqualsNoCase(L"Shape")) {
        return 2;
    }
    return s->EqualsNoCase(L"Vertex") ? 3 : 0;
}

// From src/Rendering/0x00596E40_GraphicsStructures_ParseCollisionGroup.cpp
// FUNCTION: 0x00596E40
int __stdcall GraphicsStructures::ParseCollisionGroup(void* groupName)
{
    ECBase::ECString* s = (ECBase::ECString*)groupName;
    bool b;
    {
        CollisionGroupName t("None");
        b = s->EqualsNoCase((ECBase::ECString*)&t);
    }
    if (b) {
        return 0;
    }
    {
        CollisionGroupName t("Particles");
        b = s->EqualsNoCase((ECBase::ECString*)&t);
    }
    if (b) {
        return 1;
    }
    {
        CollisionGroupName t("Cloth");
        b = s->EqualsNoCase((ECBase::ECString*)&t);
    }
    if (b) {
        return 2;
    }
    {
        CollisionGroupName t("Creatures");
        b = s->EqualsNoCase((ECBase::ECString*)&t);
    }
    if (b) {
        return 3;
    }
    {
        CollisionGroupName t("Controllers");
        b = s->EqualsNoCase((ECBase::ECString*)&t);
    }
    return b ? 4 : 0;
}

// From src/Rendering/0x00597000_GraphicsStructures_ParseEmitterAttachmentType.cpp
// FUNCTION: 0x00597000
int __stdcall GraphicsStructures::ParseEmitterAttachmentType(void* name)
{
    bool bVar1;
    bVar1 = EqualsNoCase((ECBase::ECString*)name, "AllShapes");
    if (bVar1) {
        return 1;
    }
    bVar1 = EqualsNoCase((ECBase::ECString*)name, "Node");
    if (bVar1) {
        return 2;
    }
    bVar1 = EqualsNoCase((ECBase::ECString*)name, "Shape");
    if (bVar1) {
        return 3;
    }
    bVar1 = EqualsNoCase((ECBase::ECString*)name, "ParentCrust");
    return bVar1 ? 4 : 1;
}

// From src/Rendering/0x00597530_GraphicsStructures_ParseNodeType.cpp
// FUNCTION: 0x00597530
int __stdcall GraphicsStructures::ParseNodeType(ECBase::ECString* name) {
    if (name->EqualsNoCase(L"ModelHierarchy")) return 1;
    if (name->EqualsNoCase(L"NodeMesh") || name->EqualsNoCase(L"MeshHierarchy")) return 2;
    if (name->EqualsNoCase(L"Node") || name->EqualsNoCase(L"BoneHierarchy")) return 3;
    if (name->EqualsNoCase(L"NodePointLight") || name->EqualsNoCase(L"NodeLightHierarchy")) return 4;
    if (name->EqualsNoCase(L"NodeAmbientLight")) return 5;
    if (name->EqualsNoCase(L"NodeLightProbe")) return 6;
    if (name->EqualsNoCase(L"NodeEmitter")) return 7;
    if (name->EqualsNoCase(L"AgeMap")) return 8;
    if (name->EqualsNoCase(L"AgeMapElement")) return 9;
    if (name->EqualsNoCase(L"SpawnVolume")) return 10;
    if (name->EqualsNoCase(L"Flipbook")) return 11;
    if (name->EqualsNoCase(L"SplatParticle")) return 32;
    if (name->EqualsNoCase(L"EmitterAttachments")) return 12;
    if (name->EqualsNoCase(L"EmitterAttachment")) return 13;
    if (name->EqualsNoCase(L"NodeTerrain")) return 14;
    if (name->EqualsNoCase(L"NodeCloth")) return 15;
    if (name->EqualsNoCase(L"MeshGroup")) return 16;
    if (name->EqualsNoCase(L"ClothAttachments")) return 17;
    if (name->EqualsNoCase(L"Attachment")) return 18;
    if (name->EqualsNoCase(L"VertexMasses")) return 19;
    if (name->EqualsNoCase(L"VertexFlags")) return 20;
    if (name->EqualsNoCase(L"Translation")) return 21;
    if (name->EqualsNoCase(L"Rotation")) return 22;
    if (name->EqualsNoCase(L"Scale")) return 31;
    if (name->EqualsNoCase(L"Attribute")) return 23;
    if (name->EqualsNoCase(L"Export")) return 24;
    if (name->EqualsNoCase(L"BoundingBox")) return 25;
    if (name->EqualsNoCase(L"Data")) return 26;
    if (name->EqualsNoCase(L"NodeCrustHierarchy")) return 27;
    if (name->EqualsNoCase(L"NodeUsePoint")) return 28;
    if (name->EqualsNoCase(L"NodeSnaptoPoint")) return 29;
    return name->EqualsNoCase(L"NodeEmitterTarget") ? 30 : 0;
}

// From src/Rendering/0x00597B20_GraphicsStructures_ObjectNodeClothBlueprint_CookClothMesh.cpp
// FUNCTION: 0x00597B20
void* GraphicsStructures::ObjectNodeClothBlueprint::CookClothMesh(void* meshData, void* points, void* indices)
{
    float tol = 0.0001f;
    ClothMeshStorage proto(tol);
    ClothMeshPayload& data = proto.data;
    data.unk04 = this->meshChunk->unk4c;
    void* elements = this->meshChunk->vertexData;
    data.stride0c = GraphicsStructures::GetVertexStride(elements);
    data.unk14 = this->meshChunk->unk38;
    data.count08 = this->meshChunk->unk2c / 3;
    data.unk10 = (this->meshChunk->unk34 != 0) ? 4 : 2;
    data.unk18 = this->meshChunk->unk3c;

    Range* pts = (Range*)points;
    int n;
    if (pts->first == 0 || (n = (pts->last - pts->first) >> 2) == 0) {
        data.points28 = 0;
    } else {
        data.unk20 = 4;
        if (!((unsigned)n > 0u)) {
            _invalid_parameter_noinfo();
        }
        data.points28 = pts->first;
    }

    Range* ind = (Range*)indices;
    int m;
    if (ind->first == 0 || (m = (ind->last - ind->first) >> 2) == 0) {
        data.indices2c = 0;
    } else {
        data.unk24 = 4;
        if (!((unsigned)m > 0u)) {
            _invalid_parameter_noinfo();
        }
        data.indices2c = ind->first;
    }
    data.unk30 = 0;
    int k;
    if (ind->first == 0 || (k = (ind->last - ind->first) >> 2) == 0) {
        data.flags1c = data.flags1c & 0xfffffeff;
    } else {
        data.flags1c = data.flags1c | 0x100;
    }

    Physics::MemoryStream* stream = new Physics::MemoryStream();
    if (stream == 0) return 0;
    {
        bool ok = Physics::PhysicsManager::Get()->CookClothMesh(proto.get(), stream);
        if (!ok) {
            delete stream;
            stream = 0;
        }
    }
    return stream;
}

// From src/Rendering/0x00597F60_GraphicsStructures_ReadXMLAgeMap.cpp
// FUNCTION: 0x00597F60
void __stdcall GraphicsStructures::ReadXMLAgeMap(void* xmlNode, void* flatRef)
{
    int tmp[4];
    Gff4::FlatRef* flat = (Gff4::FlatRef*)flatRef;
    // One full expression, as the original: the literal's temporary string lives until SetDwordField has returned.
    flat->SetDwordField(((Gff4::TemplateView*)flat->GetTemplateView(tmp))->FindFieldById(0x1797),
        (unsigned int*)&(xmlNode = (void*)((ECBase::ECString*)&((XML_Document_Node*)xmlNode)->GetAttribute(L"Count", g_emptyString))->WideToLong()));
}
