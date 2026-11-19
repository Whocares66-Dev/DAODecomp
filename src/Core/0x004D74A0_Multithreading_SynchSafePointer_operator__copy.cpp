namespace Multithreading {
class SynchSafePointerListBase {
public:
	void RemoveHolder(void* holder, unsigned char weak);
	void AddHolder(void* holder, unsigned char weak);
};

template <class T>
class SynchSafePointer {
public:
	void* target;
	unsigned char weak;
	SynchSafePointer& operator=(const SynchSafePointer& other);
};
}

// FUNCTION: 0x004D74A0
Multithreading::SynchSafePointer<int>& Multithreading::SynchSafePointer<int>::operator=(const SynchSafePointer& other) {
	if (target != other.target) {
		if (target != 0) {
			int* vbt = *(int**)((char*)target + 0x30);
			Multithreading::SynchSafePointerListBase* list =
				(Multithreading::SynchSafePointerListBase*)((char*)target + 0x30 + vbt[1]);
			list->RemoveHolder(this, weak);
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
