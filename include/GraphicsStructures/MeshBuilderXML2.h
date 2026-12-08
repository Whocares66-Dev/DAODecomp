#pragma once
#include <stddef.h>
#include "XMLParser2/XMLBuilderBase.h"
#include "ECBase/ECDynArray.h"
#include "Gff4/FlatFile.h"
#include "Multithreading/SynchSafePointer.h"
#include <vector>
namespace Graphics { class GraphicsDriver; }

namespace GraphicsStructures
{

class Mesh;
class XMLBuilder;

// The mesh XML (.msh) builder. Bases from RTTI: XMLParser2::XMLBuilderBase,
// XMLParser2::IBuilder. sizeof 0x100: the caller at 0x0055BCEE pushes 0x100 for
// the allocator 0x00413660 and calls the constructor 0x005831F0 on the result.
// vftable 0x00AFA9F0 (8 slots, through RTTI): 0 scalar deleting destructor
// 0x00582CB0, 1 StartElement 0x005812B0, 2 EndElement 0x00580D60, 3
// CharacterData 0x0057FE60, 4..6 XMLBuilderBase's empty hooks (folded no op 8
// 0x00738C90, folded no-op (ret 4) 0x00455850), 7 TakeResult 0x00581200 (its own slot).
// Members are those the constructor 0x005831F0 sets (0x00583213..0x00583291).
class MeshBuilderXML2 : public XMLParser2::XMLBuilderBase
{
  public:
    MeshBuilderXML2(XMLParser2::IXMLParser *parser, Graphics::GraphicsDriver *device); // 0x005831F0
    virtual ~MeshBuilderXML2();                                    // slot 0, 0x00582CB0 (scalar deleting), body
                                                                   // 0x00581550
    virtual void StartElement(const wchar_t *name,
                              const wchar_t **attrs); // slot 1, 0x005812B0
    virtual void EndElement(const wchar_t *name);     // slot 2, 0x00580D60
    virtual void CharacterData(const wchar_t *text,
                               int count);                       // slot 3, 0x0057FE60
    virtual Multithreading::SynchSafePointer<Mesh> TakeResult(); // slot 7, 0x00581200
    void DefineMeshTemplates();                                  // 0x00582CD0, called at the end of the
                                                                 // constructor (0x00583291)

    Multithreading::SynchSafePointer<Mesh> field8; // +0x08: constructor 0x00534A70 (0x00583233)
    Graphics::GraphicsDriver *device;                                  // +0x10: the constructor's second argument (0x0058323C)
    bool field14;                                  // +0x14: cleared at 0x00583248
    char pad15[7];                                 // +0x15
    ECBase::ECDynArray<XMLBuilder *> field1C;      // +0x1C: ECDynArray constructor 0x0040D610 (0x0058324B), 0x10
                                                   // bytes to +0x2C
    bool field2C;                                  // +0x2C: cleared at 0x00583262
    char pad2D[3];                                 // +0x2D
    int field30;                                   // +0x30: zeroed (0x00583265)
    int field34;                                   // +0x34: zeroed
    int field38;                                   // +0x38: zeroed
    int field3C;                                   // +0x3C: zeroed
    int field40;                                   // +0x40: zeroed
    Gff4::FlatFile mesh;                           // +0x44: constructor 0x00A2C3C0 with 'MESH', 'V0.1'
                                                   // (0x00583250, 0x00583255), ends at +0xF0
    ECBase::ECDynArray<unsigned int> chunkOffsets; // +0xF0: the file offset of each MESHGROUP struct;  constructor 0x00519A40 (0x00583285),
                                                   // 0x10 bytes to +0x100
};
} // namespace GraphicsStructures
typedef char MeshBuilderXML2_size[sizeof(GraphicsStructures::MeshBuilderXML2) == 0x100 ? 1 : -1];
typedef char MeshBuilderXML2_off[offsetof(GraphicsStructures::MeshBuilderXML2, mesh) == 0x44 ? 1 : -1];
