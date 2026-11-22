#include "Animation/WeightTween.h"  // verified class header (tools/adopt.py)
namespace Stub {
class Guard {
public:
	~Guard();
};
}

namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
	SynchSafePointer(void* object);
	~SynchSafePointer();
	void Release();
	int pad0[2];
};
}

namespace Animation {


class ModelAnimationTree {
public:
	class Entry : public Multithreading::SynchSafePointer<int> {
	public:
		Entry(const Entry& other);
		~Entry();
		Entry& operator=(const Entry& other);
		WeightTween tween;
		Stub::Guard guard;
	};
};
}

using namespace Animation;

// FUNCTION: 0x00811F00
ModelAnimationTree::Entry::Entry(const Entry& other)
	: Multithreading::SynchSafePointer<int>(0)
{
	*this = other;
}
