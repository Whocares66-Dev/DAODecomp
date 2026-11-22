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

// FUNCTION: 0x00538F30
void Multithreading::SynchSafePointer<int>::Release() {
	void* t = target;
	if (t != 0) {
		int* vbt = *(int**)((char*)t + 0x4);
		Multithreading::SynchSafePointerListBase* list =
			(Multithreading::SynchSafePointerListBase*)((char*)t + 0x4 + vbt[1]);
		list->Remove((unsigned int)this, weak);
	}
	target = 0;
}
