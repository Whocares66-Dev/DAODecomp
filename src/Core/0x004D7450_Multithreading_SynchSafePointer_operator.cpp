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
	SynchSafePointer& operator=(void* object);
};
}

// FUNCTION: 0x004D7450
Multithreading::SynchSafePointer<int>& Multithreading::SynchSafePointer<int>::operator=(void* object) {
	if (target != object) {
		if (target != 0) {
			int* vbt = *(int**)((char*)target + 0x30);
			Multithreading::SynchSafePointerListBase* list =
				(Multithreading::SynchSafePointerListBase*)((char*)target + 0x30 + vbt[1]);
			list->RemoveHolder(this, weak);
		}
		target = object;
		weak = 0;
		if (object != 0) {
			int* vbt = *(int**)((char*)object + 0x30);
			Multithreading::SynchSafePointerListBase* list =
				(Multithreading::SynchSafePointerListBase*)((char*)object + 0x30 + vbt[1]);
			list->AddHolder(this, 0);
		}
	}
	return *this;
}
