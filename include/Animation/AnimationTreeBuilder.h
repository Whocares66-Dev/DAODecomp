#pragma once
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "XMLParser2/XMLBuilderBase.h"
#include <vector>
#include <stddef.h>
namespace Gff4
{
class FlatFile;
struct ImageHeader;
}

namespace Animation
{
class AnimationTreeBuilder : public XMLParser2::XMLBuilderBase
{
  public:
    // The element stride in ECDynArray<Node>::At is 0x4C.
    struct Node
    {
        Node();                  // 0x00816AD0
        Node(const Node &other); // 0x008169F0

        ECBase::ECString name; // +0x00
        ECBase::ECString text; // +0x1C
        float startWeight;
        unsigned int playbackFlags;
        unsigned int firstChildIndex;
        unsigned int childCount;
        unsigned int parentIndex;
    };
    virtual void LinkParents();      // new slot 7, 0x00816DA0
    virtual ~AnimationTreeBuilder(); // 0x008176F0; slot 0 deleting destructor
                                     // 0x00817940
    virtual void StartElement(unsigned short *name,
                              unsigned short **attrs); // override slot 1, 0x00817B40
    virtual void EndElement(unsigned short *name);     // override slot 2, 0x00817CA0
    virtual void CharacterData(const wchar_t *text, int count)
    {
    } // override slot 3, 0x00738C90
    // Slots 4 through 6 fold to no-ops in the builder's executable vftable.
    virtual void StartElement(const ECBase::ECString &, XMLParser2::XMLAttributes &)
    {
    }
    virtual void EndElement(const ECBase::ECString &)
    {
    }
    virtual void CharacterData(WideStringStream &)
    {
    }
    AnimationTreeBuilder(XMLParser2::IXMLParser *parser); // 0x00817AA0
    bool FillGff(Gff4::FlatFile *flatFile);               // 0x00817EB0
    void ParseAttributes(unsigned short **attrs);         // 0x00817120
    bool WriteGff(Gff4::ImageHeader **outData, unsigned int *outSize,
                  unsigned int platform); // 0x008183A0

    ECBase::ECDynArray<Node> nodesA;              // +0x8
    ECBase::ECDynArray<Node> nodesB;              // +0x18
    ECBase::ECDynArray<unsigned int> nodeIndices; // +0x28
    ECBase::ECString text;                        // +0x38
    int xmlElementKind;                           // +0x54
    // All three manager call sites place the builder in a 0x5C-byte stack slot
    // immediately below the /GS cookie.
    char pad58[4];
};
} // namespace Animation
typedef char Animation__AnimationTreeBuilder_Node_size[sizeof(Animation::AnimationTreeBuilder::Node) == 0x4C ? 1 : -1];
typedef char
    Animation__AnimationTreeBuilder_off_nodesA[offsetof(Animation::AnimationTreeBuilder, nodesA) == 0x8 ? 1 : -1];
typedef char
    Animation__AnimationTreeBuilder_off_nodesB[offsetof(Animation::AnimationTreeBuilder, nodesB) == 0x18 ? 1 : -1];
typedef char Animation__AnimationTreeBuilder_off_nodeIndices
    [offsetof(Animation::AnimationTreeBuilder, nodeIndices) == 0x28 ? 1 : -1];
typedef char Animation__AnimationTreeBuilder_off_text[offsetof(Animation::AnimationTreeBuilder, text) == 0x38 ? 1 : -1];
typedef char Animation__AnimationTreeBuilder_off_xmlElementKind
    [offsetof(Animation::AnimationTreeBuilder, xmlElementKind) == 0x54 ? 1 : -1];
typedef char Animation__AnimationTreeBuilder_size[sizeof(Animation::AnimationTreeBuilder) == 0x5C ? 1 : -1];
