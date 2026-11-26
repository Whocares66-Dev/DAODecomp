#include "ECBase/ECDynArray.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"
#include <vector>
#include "XMLParser2/XMLBuilderBase.h"
#include "XMLParser2/IBuilder.h"

void __cdecl _invalid_parameter_noinfo();



namespace Animation {
class IModelAnimationTree {
public:
};

class ModelAnimationTree : public Animation::IModelAnimationTree {
public:
	class Entry {
	public:
		int unk0;
		int pad4[12];
	};

	virtual int CountClips();

	int pad0[3];
	ECBase::ECDynArray<Entry> entries;
};
}

using namespace Animation;

struct TrackRef {
	void* vf;
	void* vb;
	unsigned raw;
	unsigned typeWord;
};

namespace Animation {
class ModelAnimation {
public:
	void Load();
	void* MakeTrackRef(void* out, void* arg);
	int pad0[2];
	float clipLength;
};
}

namespace Clip {
class EventKey : public Gff4::StructReader {
public:
    void GetTarget();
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
    virtual ~AnimationTreeBuilder();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void CharacterData(const wchar_t* text, int count);
private:
    std::vector<Node> nodesA;  // +0x08
    std::vector<Node> nodesB;  // +0x18
    std::vector<void*> ptrs;   // +0x28
    ECBase::ECString text;         // +0x38
};

}
template<> __declspec(noinline) void std::vector<void*>::_Tidy() throw();
template<> std::vector<Animation::AnimationTreeBuilder::Node>::~vector();

// From src/Animation/0x00814000_Animation_ModelAnimationTree_CountClips.cpp
// FUNCTION: 0x00814000
int ModelAnimationTree::CountClips()
{
	int count = 0;
	for (unsigned int i = 0; i < entries.size(); ++i) {
		if (entries[i].unk0 != 0)
			++count;
	}
	return count;
}

// From src/Animation/0x00815800_Animation_ModelAnimation_MakeTrackRef.cpp
// FUNCTION: 0x00815800
void* Animation::ModelAnimation::MakeTrackRef(void* out, void* arg)
{
	TrackRef* o = (TrackRef*)out;
	if (arg != 0) {
		Gff4::StructReader* reader = (Gff4::StructReader*)this;
		unsigned tmp;
		unsigned typeWord = *(unsigned short*)reader->GetFieldTypeWord(&tmp, (Gff4::Field*)arg);
		unsigned raw = reader->GetFieldRawDword((Gff4::Field*)arg);
		o->vf = ((void**)this)[0];
		o->typeWord = typeWord;
		o->vb = ((void**)this)[1];
		o->raw = raw;
		return out;
	}
	o->vf = 0;
	o->vb = 0;
	o->typeWord = 0xffffffff;
	o->raw = 0xffffffff;
	return out;
}

// From src/Animation/0x00815950_Clip_EventKey_GetTarget.cpp
// FUNCTION: 0x00815950
void Clip::EventKey::GetTarget()
{
    unsigned int buf[5];
    buf[0] = 0;
    void* field = reinterpret_cast<Gff4::TemplateView*>(GetTemplateView(&buf[1]))->GetFieldByIndex(2);
    ReadDword(static_cast<unsigned int*>(field), &buf[0]);
}

// From src/Animation/0x008176F0_Animation_AnimationTreeBuilder_AnimationTreeBuilder.cpp
// FUNCTION: 0x008176F0
Animation::AnimationTreeBuilder::~AnimationTreeBuilder() {
}
