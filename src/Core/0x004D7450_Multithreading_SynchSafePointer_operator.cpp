#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointerListBase.h"  // verified class header (tools/adopt.py)
namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
	void* target;
	bool weak;
	SynchSafePointer& operator=(void* object);
};
}

// FUNCTION: 0x004D7450
Multithreading::SynchSafePointer<int>& Multithreading::SynchSafePointer<int>::operator=(void* object) {
	if (target != object) {
		if (target != 0) {
			int* vbt = *(int**)((char*)target + 0x30);
			Multithreading::SynchSafePointerListBase* list =
				(Multithreading::SynchSafePointerListBase*)((char*)target + 0x30 + vbt[1]);
			list->RemoveHolder((unsigned int)this, weak);
		}
		target = object;
		weak = 0;
		if (object != 0) {
			int* vbt = *(int**)((char*)object + 0x30);
			Multithreading::SynchSafePointerListBase* list =
				(Multithreading::SynchSafePointerListBase*)((char*)object + 0x30 + vbt[1]);
			list->AddHolder(this, 0);
		}
	}
	return *this;
}
