void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template <class T>
class ECDynArray {
public:
	unsigned size() const {
		return first == 0 ? 0 : (unsigned)(last - first);
	}
	T& vec_at(unsigned int index) {
		if (!(index < size())) {
			_invalid_parameter_noinfo();
		}
		return first[index];
	}
	T& operator[](unsigned int index) {
		if (index < size()) {
			return vec_at(index);
		}
		return s_default;
	}
	int pad0;
	T* first;
	T* last;
	int pad1;
	static T s_default;
};
}

namespace Animation {
class IModelAnimationTree {
public:
};

class ModelAnimationTree : public Animation::IModelAnimationTree {
public:
	class WeightTween {
	public:
		int pad0;
		float weight;
	};
	class Entry {
	public:
		int pad0[2];
		WeightTween tween;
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

	virtual float GetWeight(int index);

	int pad0[3];
	ECBase::ECDynArray<Entry> entries;
};
}

using namespace Animation;

// FUNCTION: 0x00813950
float ModelAnimationTree::GetWeight(int index)
{
	Entry* e = 0;
	if (index != -1) {
		e = &entries[index];
	}
	WeightTween* t = 0;
	if (e != 0) {
		t = &e->tween;
	}
	if (t == 0) {
		return -1.0f;
	}
	return t->weight;
}
