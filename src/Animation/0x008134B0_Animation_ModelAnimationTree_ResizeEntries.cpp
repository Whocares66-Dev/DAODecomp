namespace std {
template<class T> struct vector {
	void resize(unsigned int n, T e);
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
	std::vector<Entry> entries;
	void ResizeEntries(unsigned int count);
};
}

// FUNCTION: 0x008134B0
void Animation::ModelAnimationTree::ResizeEntries(unsigned int count)
{
	entries.resize(count, Entry(false, 1.0f));
}
