#include "Multithreading/SynchSafePointerListBase.h"  // verified class header (tools/adopt.py)
namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
	void* target;
	bool weak;
	void Release();
};
}

// FUNCTION: 0x004D7310
void Multithreading::SynchSafePointer<int>::Release() {
	void* t = target;
	if (t != 0) {
		int* vbt = *(int**)((char*)t + 0x30);
		Multithreading::SynchSafePointerListBase* list =
			(Multithreading::SynchSafePointerListBase*)((char*)t + 0x30 + vbt[1]);
		list->RemoveHolder((unsigned int)this, weak);
	}
	target = 0;
}
