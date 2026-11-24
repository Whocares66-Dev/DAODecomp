#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointerListBase.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
namespace Multithreading {
}

// FUNCTION: 0x004D74A0
Multithreading::SynchSafePointer<int>& Multithreading::SynchSafePointer<int>::operator=(const SynchSafePointer& other) {
	if (target != other.target) {
		if (target != 0) {
			int* vbt = *(int**)((char*)target + 0x30);
			Multithreading::SynchSafePointerListBase* list =
				(Multithreading::SynchSafePointerListBase*)((char*)target + 0x30 + vbt[1]);
			list->RemoveHolder((unsigned int)this, weak);
		}
		target = other.target;
		weak = other.weak;
		if (target != 0) {
			int* vbt = *(int**)((char*)target + 0x30);
			Multithreading::SynchSafePointerListBase* list =
				(Multithreading::SynchSafePointerListBase*)((char*)target + 0x30 + vbt[1]);
			list->AddHolder(this, weak);
		}
	}
	return *this;
}
