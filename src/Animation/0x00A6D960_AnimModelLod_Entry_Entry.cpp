#include "Resources.h"
#include "AnimModelLod.h"

// FUNCTION: 0x00A6D960
AnimModelLod::Entry::Entry(const ECBase::ECString& name)
	: name(name), resources(0), ptrs(0), ptrA(0), ptrB(0)
{
	unk4C = 0;
	unk50 = false;
	RequestResources();
}
