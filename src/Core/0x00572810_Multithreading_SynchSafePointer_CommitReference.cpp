#include "Multithreading/SynchSafePointerListBase.h"  // verified class header (tools/adopt.py)
namespace Multithreading {


template <class T>
class SynchSafePointer {
public:
	void* target;
	unsigned char weak;
	void CommitReference();
};
}

// FUNCTION: 0x00572810
void Multithreading::SynchSafePointer<int>::CommitReference() {
	if (weak == 1) {
		void* t = target;
		weak = 0;
		if (t != 0) {
			int* vbt = *(int**)((char*)t + 4);
			Multithreading::SynchSafePointerListBase* list =
				(Multithreading::SynchSafePointerListBase*)((char*)t + 4 + vbt[1]);
			list->AcquireStrong();
		}
	}
}
