namespace std {
template<class T> struct vector {
	T* first;
	T* last;
	T* end;
};
}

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
	int pad0[5];
	std::vector<Entry> entries;
	void GetMemoryFootprint(unsigned int* bytes, unsigned int* other);
};
}

// FUNCTION: 0x00814160
void Animation::ModelAnimationTree::GetMemoryFootprint(unsigned int* bytes, unsigned int* other)
{
	*bytes = 0;
	*other = 0;
	ModelAnimationTree::Entry* begin = entries.first;
	unsigned int count;
	if (begin == 0) {
		count = (unsigned int)begin;
	} else {
		count = entries.last - begin;
	}
	*bytes = *bytes + count * 0x34 + 0x60;
}
