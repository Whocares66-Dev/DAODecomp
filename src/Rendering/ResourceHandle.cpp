#include "../../include/ResourceHandle.h"
#include "Multithreading/SynchSafePointerListBase.h"  // verified class header (tools/adopt.py)

namespace Multithreading {

}

// From src/Rendering/0x004F4710_ResourceHandle_operator.cpp
// FUNCTION: 0x004F4710
ResourceHandle& ResourceHandle::operator=(const ResourceHandle& other) {
	if (target != other.target) {
		if (target != 0) {
			int* vbt = *(int**)((char*)target + 4);
			Multithreading::SynchSafePointerListBase* list =
				(Multithreading::SynchSafePointerListBase*)((char*)target + 4 + vbt[1]);
			list->Remove((unsigned int)this, weak);
		}
		target = other.target;
		weak = other.weak;
		if (target != 0) {
			int* vbt = *(int**)((char*)target + 4);
			Multithreading::SynchSafePointerListBase* list =
				(Multithreading::SynchSafePointerListBase*)((char*)target + 4 + vbt[1]);
			list->AddHolder((unsigned int)this, weak);
		}
	}
	return *this;
}
