#include "Graphics/MaterialVertexShader.h"
#include "Multithreading/SynchSafePointerBodies.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointerListBase.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"

namespace Multithreading {
}

// From src/Core/0x004D7420_Multithreading_SynchSafePointer_SynchSafePointer.cpp
// FUNCTION: 0x004D7420 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::SynchSafePointer
template Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::SynchSafePointer(void*);

// From src/Core/0x004D7450_Multithreading_SynchSafePointer_operator.cpp
// FUNCTION: 0x004D7450 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::operator=
template Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>& Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::operator=(Graphics::MaterialVertexShader*);

// From src/Core/0x004D74A0_Multithreading_SynchSafePointer_operator__copy.cpp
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

// From src/Core/0x004FD610_Multithreading_SynchSafePointer_SynchSafePointer_constMultithreading_SynchSafePo.cpp
// FUNCTION: 0x004FD610 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::CopyFrom
template void Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::CopyFrom(const Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>&);
