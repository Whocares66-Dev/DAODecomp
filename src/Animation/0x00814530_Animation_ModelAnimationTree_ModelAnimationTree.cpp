#include <vector>
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
namespace Multithreading {
}



namespace Animation {
class ModelAnimationTree : public Graphics::IMemoryFootprint {
public:
	class Entry {
	public:
		int pad[4];
	};
	virtual ~ModelAnimationTree();
	virtual void GetMemoryFootprint(int*, int*);
	int pad0[1];
	Multithreading::SynchSafePointer<int> unk8;
	std::vector<Entry> entries;
	int pad1[12];
	std::vector<void*> unk50;
};
}

template<> std::vector<Animation::ModelAnimationTree::Entry>::~vector();
template<> __declspec(noinline) void std::vector<void*>::_Tidy() throw();
using namespace Animation;

// FUNCTION: 0x00814530
ModelAnimationTree::~ModelAnimationTree()
{
}
