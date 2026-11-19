namespace Graphics {
class MaterialShader;
}

namespace Multithreading {
class SynchSafePointerListBase {
public:
	unsigned int AcquireStrong();
};

template <class T>
class SynchSafePointer {
public:
	void* target;
	unsigned char weak;
	void MakeStrong();
};
}

// FUNCTION: 0x004FD450
void Multithreading::SynchSafePointer<Graphics::MaterialShader>::MakeStrong() {
	if (weak == 1) {
		void* t = target;
		weak = 0;
		if (t != 0) {
			int* vbt = *(int**)((char*)t + 0x30);
			Multithreading::SynchSafePointerListBase* list =
				(Multithreading::SynchSafePointerListBase*)((char*)t + 0x30 + vbt[1]);
			list->AcquireStrong();
			return;
		}
	}
}
