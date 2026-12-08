#pragma once
namespace Graphics
{
class MemoryFootprintTally;
}
// GraphicsStructures::Morph, from the exe (dev/2026-11-24-cluster-CO6.md):
// 0x180 bytes. The constructor 0x0056EB00: vftable 0x00AF9EE8 at +0 (one slot,
// GetMemoryFootprint 0x00569CD0), vbtable 0x00AF9EF4 at +4; the virtual
// SynchSafePointerList<Morph> at +0x17C (vbtable 0x00AF9EEC) over its virtual
// SynchSafePointerListBase at +0x144 (vftable 0x00AF9EDC: the deleting
// destructor adjustor{324}, IsUnreferenced). Object holds one at +0x27C as
// SynchSafePointer<Morph> (AddMorphTargets 0x0054EE40 news 0x180 bytes).
#include <vector>
#include <xstring>
#include <utility>
#include "Multithreading/SynchSafePointerList.h"
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECStringHashParams.h"
#include "ECBase/ECHashMap.h"
#include "WStringMap.h"
#include "Math/Vector3Decl.h"
namespace GUI { class HeadPreset; }
namespace Graphics { class GraphicsDriver; }

class WideStringStream;
namespace Graphics
{
class MaterialObject;
class MaterialObjectInstance;
class VertexRenderStream;
} // namespace Graphics
namespace Gff4
{
class FlatFile;
class FlatRef;
} // namespace Gff4
namespace Math
{
struct Float4;
class VectorUA4f;
} // namespace Math

namespace GraphicsStructures
{
class ObjectBlueprint;
class ObjectNodeBlueprint;
class VertexElement;
class Morph : public virtual Multithreading::SynchSafePointerList<Morph>
{
  public:
    struct NodeTemplates;

    // 0x24 bytes, vftable 0x00AF9CF0 (IMemoryFootprint's deleting destructor,
    // GetMemoryFootprint). The constructor's default value (0x0056EB96): the
    // Vector3 (0, 0, 0), +0x10..+0x18 0, +0x1C 1, +0x20 0.
    class NodeInfo : public Graphics::IMemoryFootprint
    {
      public:
        // inline: the Morph constructor builds its default value in place
        // (0x0056EB96: fldz, three float stores after both vftable stores, which
        // only a class-type member with its own constructor gives: a Vector3)
        NodeInfo()
            : translation(0.0f, 0.0f, 0.0f), vertexStream(0), vertexDeclaration(0), vertexCount(0),
              hasVertexDeltas(true), material(0)
        {
        }
        // 0x005693A0: copies translation x/y/z as floats (fld/fstp), then remaining fields.
        inline __declspec(noinline) NodeInfo &operator=(const NodeInfo &other)
        {
            translation.x = other.translation.x;
            translation.y = other.translation.y;
            translation.z = other.translation.z;
            vertexStream = other.vertexStream;
            vertexDeclaration = other.vertexDeclaration;
            vertexCount = other.vertexCount;
            hasVertexDeltas = other.hasVertexDeltas;
            material = other.material;
            return *this;
        }
        virtual void GetMemoryFootprint(int *main, int *other); // 0x005690B0
        void VisitResources(Graphics::MemoryFootprintTally *visitor);                     // 0x00569110
        void ApplyMaterialParams(Graphics::MaterialObjectInstance *instance, bool flag);    // 0x005696E0
        void Release(Graphics::GraphicsDriver *manager);                            // 0x00569500 (~Morph passes its manager)
        void Write(Gff4::FlatRef *ref, const ECBase::ECString &name, const NodeTemplates &templates); // 0x0056CEF0
        void WriteXML(WideStringStream *stream,
                      const ECBase::ECString &name);                                 // 0x0056B500
        ECBase::ECDynArray<Math::VectorUA4f> *FindVector4ArrayParameter(const ECBase::ECString *name); // 0x00569090
        Vector3 translation;                                                         // +0x04
        Graphics::VertexRenderStream *vertexStream; // +0x10 (MorphNodeXMLBuilder stores CreateVertexStream's result)
        VertexElement *vertexDeclaration;           // +0x14
        unsigned int vertexCount;                   // +0x18
        bool hasVertexDeltas;                       // +0x1C
        Graphics::MaterialObject *material;         // +0x20 (FindVector4ArrayParameter 0x00569090)
    };

    explicit Morph(Graphics::GraphicsDriver *manager);                          // 0x0056EB00
    virtual ~Morph();                                       // 0x0056EC40
    virtual void GetMemoryFootprint(int *main, int *other); // 0x00569CD0
    void VisitResources(Graphics::MemoryFootprintTally *visitor);                     // 0x00569680
    void AddTargets(const GUI::HeadPreset *preset);                    // 0x005701A0
    void ApplyMaterialParameters(const GUI::HeadPreset *preset);       // 0x00570B30
    bool HasNode(const ECBase::ECString *name);             // 0x00571B30
    ObjectNodeBlueprint *FindBlueprintNode(const Multithreading::SynchSafePointer<ObjectBlueprint> &blueprintHandle,
                                           const ECBase::ECString &name); // 0x0056B400
    bool WriteXML(WideStringStream &stream);                              // 0x0056C6F0
    unsigned char Write(unsigned int platformTag, unsigned char **outData,
                        unsigned int *outSize); // 0x0056FA20
    struct NodeTemplates
    {
        unsigned int node, position, vector, factor;
    };
    static NodeTemplates AddNodeTemplates(Gff4::FlatFile *flatFile); // 0x0056F1B0

    ECBase::ECString name; // +0x08 (AddMorphTargets assigns it with
                           // ECString::operator= 0x004C2AB0)
    typedef ECBase::ECHashMap<ECBase::ECString, NodeInfo> NodeMap;
    NodeMap nodes;                                                          // +0x24 (ApplyMorph's Find on +0x24)
    Graphics::GraphicsDriver *manager;                                      // +0x8C (the constructor's argument)
    ECBase::ECDynArray<ECBase::ECString> partNames;     // +0x90 (count constructor 0x0040D670)
    ECBase::ECDynArray<ECBase::ECString> tintFileNames; // +0xA0
    struct TargetNode
    {
        ObjectNodeBlueprint *node;
    };
    typedef ECBase::ECHashMap<ECBase::ECString, TargetNode> TargetNodeMap;
    typedef std::pair<Multithreading::SynchSafePointer<ObjectBlueprint>, TargetNodeMap> TargetEntry;
    typedef ECBase::ECHashMap<ECBase::ECString, TargetEntry> TargetMap;
    TargetMap targets; // +0xB0
};
} // namespace GraphicsStructures
