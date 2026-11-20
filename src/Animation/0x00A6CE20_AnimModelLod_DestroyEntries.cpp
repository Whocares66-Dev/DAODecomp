#include <vector>

class AnimModelLod : public std::vector<void*> {
public:
	class Entry {
	public:
		~Entry();
		int pad[0x54 / 4];
	};
	void DestroyEntries(bool eraseAll);
};

// FUNCTION: 0x00A6CE20
void AnimModelLod::DestroyEntries(bool eraseAll)
{
	unsigned int count = (unsigned int)size();
	for (unsigned int i = 0; i < count; ++i) {
		Entry* e = (Entry*)(*this)[i];
		if (e != 0) {
			e->~Entry();
			operator delete(e);
		}
	}
	if (eraseAll) {
		clear();
		std::vector<void*>().swap(*this);
	} else {
		resize(0, 0);
	}
}
