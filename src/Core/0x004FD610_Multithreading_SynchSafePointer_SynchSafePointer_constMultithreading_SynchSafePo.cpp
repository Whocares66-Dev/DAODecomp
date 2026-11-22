#include "Multithreading/SynchSafePointerListBase.h"  // verified class header (tools/adopt.py)
namespace Graphics {
class MaterialShader;
}

namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
	void CopyFrom(const SynchSafePointer<T>& other);
	void* target;
	unsigned char weak;
};

// FUNCTION: 0x004FD610
template <class T>
void SynchSafePointer<T>::CopyFrom(const SynchSafePointer<T>& other) {
	if (this != &other) {
		target = other.target;
		weak = other.weak;
		if (target != 0) {
			int* vbt = *(int**)((char*)target + 0x30);
			SynchSafePointerListBase* list =
				(SynchSafePointerListBase*)((char*)target + 0x30 + vbt[1]);
			list->AddHolder(reinterpret_cast<unsigned int>(this),
				*reinterpret_cast<const bool*>(&weak));
		}
	}
}

template void SynchSafePointer<Graphics::MaterialShader>::CopyFrom(const SynchSafePointer<Graphics::MaterialShader>& other);
}
