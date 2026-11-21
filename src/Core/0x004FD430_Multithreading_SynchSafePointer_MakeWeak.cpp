#include "Multithreading/SynchSafePointerListBase.h"  // verified class header (tools/adopt.py)
namespace Graphics {
class MaterialShader;
}

namespace Multithreading {


template <class T>
class SynchSafePointer {
public:
	void* target;
	unsigned char weak;
	void MakeWeak();
};
}

// FUNCTION: 0x004FD430
void Multithreading::SynchSafePointer<Graphics::MaterialShader>::MakeWeak() {
	if (weak == 0) {
		weak = 1;
		if (target != 0) {
			int* vbt = *(int**)((char*)target + 0x30);
			Multithreading::SynchSafePointerListBase* list =
				(Multithreading::SynchSafePointerListBase*)((char*)target + 0x30 + vbt[1]);
			list->ReleaseStrong();
		}
	}
}
