#include "Multithreading/SynchSafePointerListBase.h"  // verified class header (tools/adopt.py)
namespace Multithreading {


template <class T>
class SynchSafePointer {
public:
	void* target;
	unsigned char weak;
	void MakeWeak();
};
}

// FUNCTION: 0x004FA0E0
void Multithreading::SynchSafePointer<int>::MakeWeak() {
	if (weak == 0) {
		weak = 1;
		void* t = target;
		if (t != 0) {
			int* vbt = *(int**)((char*)t + 4);
			Multithreading::SynchSafePointerListBase* list =
				(Multithreading::SynchSafePointerListBase*)((char*)t + 4 + vbt[1]);
			list->ReleaseStrong();
		}
	}
}
