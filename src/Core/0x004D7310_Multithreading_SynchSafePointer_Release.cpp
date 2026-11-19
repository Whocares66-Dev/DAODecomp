namespace Multithreading {
class SynchSafePointerListBase {
public:
	void RemoveHolder(void* holder, unsigned char weak);
};

template <class T>
class SynchSafePointer {
public:
	void* target;
	unsigned char weak;
	void Release();
};
}

// FUNCTION: 0x004D7310
void Multithreading::SynchSafePointer<int>::Release() {
	void* t = target;
	if (t != 0) {
		int* vbt = *(int**)((char*)t + 0x30);
		Multithreading::SynchSafePointerListBase* list =
			(Multithreading::SynchSafePointerListBase*)((char*)t + 0x30 + vbt[1]);
		list->RemoveHolder(this, weak);
	}
	target = 0;
}
