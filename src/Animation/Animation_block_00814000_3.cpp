#include "ECBase/ECDynArray.h"
#include "Resources.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointerListBase.h"  // verified class header (tools/adopt.py)
#include <vector>
#include "XMLParser2/XMLBuilderBase.h"  // verified class header (tools/adopt.py)

void __cdecl _invalid_parameter_noinfo();



namespace Animation {
class IModelAnimationTree {
public:
};

class ModelAnimationTree : public Animation::IModelAnimationTree {
public:
	class Entry {
	public:
		int pad0[2];
		int pad1[1];
		float weight;
		int unk10;
		int unk14;
		int unk18;
		int unk1C;
		float rate;
		float unk24;
		int unk28;
		unsigned short clipId;
		unsigned short playhead;
		unsigned short unk30;
		bool alive;
	};

	virtual void ClearClipIds();

	int pad0[3];
	ECBase::ECDynArray<Entry> entries;
};
}

using namespace Animation;

namespace Multithreading {
unsigned __fastcall GetVectorByteSize_0x8(const SynchSafePointerListBase* holders);
}

namespace Animation {
class ModelAnimation {
public:
    void GetMemoryFootprint(unsigned int* bytes, unsigned int* other);
private:
    int pad0;
    int* unk4;
    char pad1[0x18];
    int unk20;
    char pad2[0x10];
    int unk34;
    char pad3[0x14];
    int unk4C;
};
}

namespace Animation {
class AnimationTreeBuilder : public XMLParser2::XMLBuilderBase {
public:
    struct NodeVector {
        NodeVector(unsigned int n);
        ~NodeVector();
        int pad[4];
    };
    struct Node {
        Node();
        Node(const Node& other);
        ~Node();
        int pad[0x13];
    };
    AnimationTreeBuilder(XMLParser2::IXMLParser* parser);
    virtual ~AnimationTreeBuilder();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void CharacterData(const wchar_t* text, int count);
private:
    NodeVector nodesA;         // +0x08
    NodeVector nodesB;         // +0x18
    ECBase::ECDynArray<void*> ptrs;   // +0x28
    ECBase::ECString text;         // +0x38
    int unk54;                 // +0x54
};
}

// From src/Animation/0x008140E0_Animation_ModelAnimationTree_ClearClipIds.cpp
// FUNCTION: 0x008140E0
void ModelAnimationTree::ClearClipIds()
{
	unsigned count = entries.size();
	for (unsigned i = 0; i < count; ++i) {
		entries[i].clipId = 0xffff;
	}
}

// From src/Animation/0x008158E0_Animation_ModelAnimation_GetMemoryFootprint.cpp
// FUNCTION: 0x008158E0
void Animation::ModelAnimation::GetMemoryFootprint(unsigned int* bytes, unsigned int* other)
{
    *bytes = 0;
    *other = 0;
    int* q = unk4;
    Multithreading::SynchSafePointerListBase* s = reinterpret_cast<Multithreading::SynchSafePointerListBase*>(reinterpret_cast<char*>(this) + 4 + q[1]);
    *bytes = *bytes + Multithreading::GetVectorByteSize_0x8(s) + 0x88;
    *bytes = *bytes + unk20 * 2;
    if (unk34 != 0) {
        Resources* r = reinterpret_cast<Resources*>(&unk34);
        *bytes = *bytes + r->Size();
    }
    Resources* r2 = reinterpret_cast<Resources*>(reinterpret_cast<char*>(this) + 0x30);
    *bytes = *bytes + r2->Size();
    *bytes = unk4C * 0x20 + *bytes;
}

// From src/Animation/0x00817AA0_Animation_AnimationTreeBuilder_AnimationTreeBuilder.cpp
// FUNCTION: 0x00817AA0
Animation::AnimationTreeBuilder::AnimationTreeBuilder(XMLParser2::IXMLParser* parser)
    : XMLParser2::XMLBuilderBase(parser), nodesA(0), nodesB(0), ptrs(0) {
    unk54 = 1;
}
