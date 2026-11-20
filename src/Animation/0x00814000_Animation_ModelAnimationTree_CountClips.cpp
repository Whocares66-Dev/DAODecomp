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
		int unk0;
		int pad4[12];
	};

	virtual int CountClips();

	int pad0[3];
	ECBase::ECDynArray<Entry> entries;
};
}

using namespace Animation;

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
