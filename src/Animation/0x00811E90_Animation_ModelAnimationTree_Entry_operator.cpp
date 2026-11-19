class ResourceHandle {
public:
	ResourceHandle& operator=(const ResourceHandle& other);
	int pad0[2];
};

namespace Animation {
class ModelAnimationTree {
public:
	class Entry : public ResourceHandle {
	public:
		Entry& operator=(const Entry& other);
		int unk8;
		int weight;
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
};
}

using namespace Animation;

// FUNCTION: 0x00811E90
ModelAnimationTree::Entry& ModelAnimationTree::Entry::operator=(const Entry& other)
{
	ResourceHandle::operator=(other);
	unk8 = other.unk8;
	weight = other.weight;
	unk10 = other.unk10;
	unk14 = other.unk14;
	unk18 = other.unk18;
	unk1C = other.unk1C;
	rate = other.rate;
	unk24 = other.unk24;
	unk28 = other.unk28;
	clipId = other.clipId;
	playhead = other.playhead;
	unk30 = other.unk30;
	alive = other.alive;
	return *this;
}
