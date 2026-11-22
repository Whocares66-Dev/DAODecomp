#include "Multithreading/SynchSafePointerListBase.h"  // verified class header (tools/adopt.py)
namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
	SynchSafePointer(void* object);
	void* target;
	unsigned char weak;
};
}

// FUNCTION: 0x004D7420
Multithreading::SynchSafePointer<int>::SynchSafePointer(void* object) {
	target = object;
	weak = 0;
	if (object != 0) {
		int* vbt = *(int**)((char*)object + 0x30);
		Multithreading::SynchSafePointerListBase* list =
			(Multithreading::SynchSafePointerListBase*)((char*)object + 0x30 + vbt[1]);
		list->AddHolder(reinterpret_cast<unsigned int>(this), false);
	}
}
