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
	class Entry {
	public:
		int pad0[2];
		int tween;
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
		bool IsActive() const { return alive; }
	};

	virtual bool IsActive(int index);
	Entry* GetEntryAt(int index) {
		Entry* e = 0;
		if (index != -1) {
			if ((unsigned)index < entries.size()) {
				e = entries.first + index;
			} else {
				e = &ECBase::ECDynArray<Entry>::s_default;
			}
		}
		return e;
	}

	int pad0[3];
	ECBase::ECDynArray<Entry> entries;
};
}

using namespace Animation;

// FUNCTION: 0x008139B0
bool ModelAnimationTree::IsActive(int index)
{
	Entry* e = 0;
	if (index != -1) {
		e = &entries[index];
	}
	return e->alive;
}
