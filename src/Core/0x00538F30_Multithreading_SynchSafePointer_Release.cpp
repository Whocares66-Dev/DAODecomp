namespace Multithreading {
class SynchSafePointerListBase {
public:
	void Remove(void* holder, unsigned char weak);
};

template <class T>
class SynchSafePointer {
public:
	void* target;
	unsigned char weak;
	void Release();
};
}

// FUNCTION: 0x00538F30
void Multithreading::SynchSafePointer<int>::Release() {
	void* t = target;
	if (t != 0) {
		int* vbt = *(int**)((char*)t + 0x4);
		Multithreading::SynchSafePointerListBase* list =
			(Multithreading::SynchSafePointerListBase*)((char*)t + 0x4 + vbt[1]);
		list->Remove(this, weak);
	}
	target = 0;
}
