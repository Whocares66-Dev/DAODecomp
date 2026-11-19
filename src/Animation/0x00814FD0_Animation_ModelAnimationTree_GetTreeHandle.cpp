#include <new>

namespace Multithreading {
class SynchSafePointer {
public:
	SynchSafePointer(void* p) throw();
};
}

namespace Animation {
class ModelAnimationTree {
public:
	int pad0[2];
	void* GetTreeHandle(void* out);
};
}

// FUNCTION: 0x00814FD0
void* Animation::ModelAnimationTree::GetTreeHandle(void* out)
{
	__assume(out != 0);
	volatile int spare = 0;
	new (out) Multithreading::SynchSafePointer(&pad0[2]);
	return out;
}
