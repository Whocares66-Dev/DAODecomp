#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include <vector>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include <vector>
#include <string>
#include "Multithreading/SynchSafePointer.h"


namespace Multithreading {
}

namespace AnimModelLod {
class Entry {
public:
	Entry(const ECBase::ECString& name);
	void RequestResources();
	ECBase::ECString name;
	ECBase::ECDynArray<int> list;
	ECBase::ECDynArray<Multithreading::SynchSafePointer<int> > ptrs;
	Multithreading::SynchSafePointer<int> ptrA;
	Multithreading::SynchSafePointer<int> ptrB;
	int unk4C;
	bool unk50;
};
}

using namespace AnimModelLod;

// FUNCTION: 0x00A6D960
AnimModelLod::Entry::Entry(const ECBase::ECString& name)
	: name(name), list(0), ptrs(0), ptrA(0), ptrB(0)
{
	unk4C = 0;
	unk50 = false;
	RequestResources();
}
