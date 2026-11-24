#include "Multithreading/SynchSafePointer.h"
namespace Multithreading {
}

// FUNCTION: 0x00569130
bool Multithreading::SynchSafePointer<int>::operator==(const SynchSafePointer& other) const {
	return target == other.target;
}
