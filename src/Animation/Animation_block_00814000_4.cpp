#include "VC8VectorAccess.h"
#include <vector>
#include "Resources.h"  // verified class header (tools/adopt.py)
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointerList.h"  // verified class header (tools/adopt.py)
#include <windows.h>
#include "XMLParser2/XMLBuilderBase.h"
#include <wchar.h>

namespace Animation {
class ModelAnimationTree {
public:
	class Entry {
	public:
		Entry(bool exposed, float weight);
		Entry(const Entry& o);
		~Entry();
		int pad0[13];
	};
	int pad0[4];
	std::vector<Entry> entries;
	void GetMemoryFootprint(unsigned int* bytes, unsigned int* other);
};
}

struct Vec16 {
    Vec16() : a(0), b(0), c(0), d(0) {}
    int a, b, c, d;
};

namespace Animation {
class ModelAnimation : public Multithreading::SynchSafePointerList<ModelAnimation>, public Graphics::IMemoryFootprint {
public:
    ModelAnimation(Resources* res1, Resources* res2);
    virtual ~ModelAnimation();
    virtual void GetMemoryFootprint(int* bytes, int* other);
    void Load();
private:
    int basePadding;
    ECBase::ECString name;
    int unk28;
    unsigned char flag2c;
    unsigned char flag2d;
    unsigned char flag2e;
    Resources r30;
    Resources r34;
    Vec16 unk38;
    int unk48;
    int unk4C;
};
}

namespace Animation {

class AnimationTreeBuilder : public XMLParser2::XMLBuilderBase {
public:
    struct Node {
        Node();
        Node(const Node& other);
        ~Node();
        int pad[0x13];
    };
    struct NodeVector {
        NodeVector(unsigned int n);
        ~NodeVector();
        void Resize(unsigned int n);
        Node* Back();
        int pad;
        Node* first;
        Node* last;
        Node* end;
    };

    virtual ~AnimationTreeBuilder();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    void ParseAttributes(unsigned short** attrs);

private:
    NodeVector nodesA;
    NodeVector nodesB;
    std::vector<void*> ptrs;
    int textPad[7];
    int unk54;
};

}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// From src/Animation/0x00814160_Animation_ModelAnimationTree_GetMemoryFootprint.cpp
// FUNCTION: 0x00814160
void Animation::ModelAnimationTree::GetMemoryFootprint(unsigned int* bytes, unsigned int* other)
{
	*bytes = 0;
	*other = 0;
	ModelAnimationTree::Entry* begin = VC8VectorFirst(entries);
	unsigned int count;
	if (begin == 0) {
		count = (unsigned int)begin;
	} else {
		count = VC8VectorLast(entries) - begin;
	}
	*bytes = *bytes + count * 0x34 + 0x60;
}

// From src/Animation/0x00816770_Animation_ModelAnimation_ModelAnimation.cpp
// FUNCTION: 0x00816770
Animation::ModelAnimation::ModelAnimation(Resources* res1, Resources* res2)
    : Multithreading::SynchSafePointerList<ModelAnimation>(), name(), r30(*res1), r34(*res2),
      unk38()
{
    unk28 = 1;
    flag2c = 0;
    flag2d = 0;
    unk48 = 0;
    flag2e = 0;
    Load();
}

// From src/Animation/0x00817B40_Animation_AnimationTreeBuilder_StartElement.cpp
// FUNCTION: 0x00817B40
void Animation::AnimationTreeBuilder::StartElement(unsigned short* name, unsigned short** attrs)
{
    if (wcscmp((const wchar_t*)name, L"ModelAnimationTree") == 0) {
        unk54 = 2;
        goto parse;
    }
    if (wcscmp((const wchar_t*)name, L"AnimationTree") == 0) {
        unk54 = 3;
        goto parse;
    }
    if (wcscmp((const wchar_t*)name, L"AnimationNode") == 0) {
        NodeVector& nodes = nodesB;
        unk54 = 4;
        int count = nodes.first == 0 ? 0 : (int)(nodes.last - nodes.first);
        void* idx = (void*)count;
        _ReadWriteBarrier();
        ptrs.push_back(idx);
        int count2 = nodes.first == 0 ? 0 : (int)(nodes.last - nodes.first);
        nodes.Resize(count2 + 1);
        Node* back = nodes.Back();
        *(int*)((char*)back + 0x48) = -1;
    }
parse:
    ParseAttributes(attrs);
}
