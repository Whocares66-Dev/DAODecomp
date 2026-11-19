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
		~Entry();
		Stub::Guard guard;
	};
};
}

using namespace Animation;

// FUNCTION: 0x00811E30
ModelAnimationTree::Entry::~Entry()
{
}
