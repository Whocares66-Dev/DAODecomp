#include "VC8VectorAccess.h"
#include <vector>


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
