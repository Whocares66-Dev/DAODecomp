void __cdecl _invalid_parameter_noinfo();

namespace Animation {

class ModelAnimationTree {
public:
	class Entry {
	public:
		int pad0[13];
	};

	int unk0;
	Entry* first;
	Entry* last;

	void EntryRange(void** begin, void** end);
};

}

using namespace Animation;

struct CheckedEntryIterator {
	const ModelAnimationTree* _Mycont;
	ModelAnimationTree::Entry* _Myptr;

	__forceinline CheckedEntryIterator(ModelAnimationTree::Entry* p, const ModelAnimationTree* c) {
		if (!(c != 0 && c->first <= p && p <= c->last)) {
			_invalid_parameter_noinfo();
		}
		_Mycont = c;
		_Myptr = p;
	}

	__forceinline CheckedEntryIterator operator-(int off) const {
		CheckedEntryIterator tmp = *this;
		if (!(tmp._Mycont != 0)) {
			_invalid_parameter_noinfo();
		}
		if (!(tmp._Myptr - off <= tmp._Mycont->last && tmp._Myptr - off >= tmp._Mycont->first)) {
			_invalid_parameter_noinfo();
		}
		tmp._Myptr -= off;
		return tmp;
	}

	__forceinline ModelAnimationTree::Entry& operator*() const {
		if (!(_Mycont != 0)) {
			_invalid_parameter_noinfo();
		}
		if (!(_Myptr < _Mycont->last)) {
			_invalid_parameter_noinfo();
		}
		return *_Myptr;
	}
};

// FUNCTION: 0x008141B0
void ModelAnimationTree::EntryRange(void** begin, void** end)
{
	if (first != 0) {
		int diff = (int)last - (int)first;
		if (diff / 0x34 != 0) {
			CheckedEntryIterator b(first, this);
			*begin = &*b;
			CheckedEntryIterator e(last, this);
			*end = &*(e - 1) + 1;
			return;
		}
	}
	*begin = 0;
	*end = 0;
}
