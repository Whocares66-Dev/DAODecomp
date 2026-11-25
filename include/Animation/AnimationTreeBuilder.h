#pragma once
// Drafted by tools/gen_headers.py for Animation::AnimationTreeBuilder: verify and fix; every line is from what matched files prove.
// sizeof 0x58 (structs.csv / matched files), 1 virtual slots own, 4 overrides.
#include "XMLParser2/XMLBuilderBase.h"
#include <string>
#include <vector>
#include <stddef.h>
namespace Gff4 { class FlatFile; }

namespace Animation {
class AnimationTreeBuilder : public XMLParser2::XMLBuilderBase {
public:
    // A tree node: 0x4C bytes (the element stride of NodeVector::At 0x00816BA0, imul 0x4C; the default element s_default
    // holds two empty wstrings, 0x00C39780). Its members are not read here.
    struct Node {
        Node();  // 0x00816AD0
        Node(const Node& other);  // 0x008169F0
        ~Node();
        char bytes[0x4C];
    };
    // std::vector<Node>: 0x10 bytes, the spacing of the two vectors at +0x8 and +0x18 in the constructor 0x00817AA0
    // (the constructor 0x00817A00 zeroes +4..+0xC of the vector)
    class NodeVector : public std::vector<Node> {
    public:
        NodeVector(unsigned int count);  // 0x00817A00
        void* At(unsigned int i);  // 0x00816BA0
        Node* Back();  // 0x00816FE0
        void PushBack(const Node& node);  // 0x00817960
        void Resize(unsigned int count);  // 0x00817A70
    };
    virtual void LinkParents();  // new slot 7, 0x00816DA0
    virtual ~AnimationTreeBuilder();  // override slot 0, 0x00817940
    virtual void StartElement(unsigned short* name, unsigned short** attrs);  // override slot 1, 0x00817B40
    virtual void EndElement(unsigned short* name);  // override slot 2, 0x00817CA0
    virtual void CharacterData(const wchar_t* text, int count);  // override slot 3, 0x00738C90
    AnimationTreeBuilder(void* parser);  // 0x00817AA0
    bool FillGff(Gff4::FlatFile* flatFile);  // 0x00817EB0
    void ParseAttributes(unsigned short** attrs);  // 0x00817120
    bool WriteGff(void** outData, unsigned int* outSize, unsigned int platform);  // 0x008183A0

    NodeVector nodesA;  // +0x8
    NodeVector nodesB;  // +0x18
    std::vector<void*> ptrs;  // +0x28
    std::wstring text;  // +0x38
    int unk54;  // +0x54
};
}
typedef char Animation__AnimationTreeBuilder_off_nodesA[offsetof(Animation::AnimationTreeBuilder, nodesA) == 0x8 ? 1 : -1];
typedef char Animation__AnimationTreeBuilder_off_nodesB[offsetof(Animation::AnimationTreeBuilder, nodesB) == 0x18 ? 1 : -1];
typedef char Animation__AnimationTreeBuilder_off_ptrs[offsetof(Animation::AnimationTreeBuilder, ptrs) == 0x28 ? 1 : -1];
typedef char Animation__AnimationTreeBuilder_off_text[offsetof(Animation::AnimationTreeBuilder, text) == 0x38 ? 1 : -1];
typedef char Animation__AnimationTreeBuilder_off_unk54[offsetof(Animation::AnimationTreeBuilder, unk54) == 0x54 ? 1 : -1];
typedef char Animation__AnimationTreeBuilder_size[sizeof(Animation::AnimationTreeBuilder) == 0x58 ? 1 : -1];
