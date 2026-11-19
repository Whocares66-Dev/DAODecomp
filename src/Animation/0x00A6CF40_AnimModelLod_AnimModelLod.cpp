// Candidate for 0x00A6CF40 AnimModelLod::~AnimModelLod.

namespace std {
template <class T>
class vector {
public:
	void _Tidy() throw();
	~vector() { _Tidy(); }
	int pad[4];
};
}

namespace Multithreading {
class Task {
public:
	virtual ~Task();
	char pad0[0x14];
	Task* inner;
};

class Event {
public:
	bool Wait(unsigned int timeoutMs);
	~Event();
	void* handle;
};

class ThreadManager {
public:
	static ThreadManager* Get();
	bool RemoveTask(Task* task);
};
}

class AnimModelLod : public std::vector<void*> {
public:
	~AnimModelLod();
	void DestroyEntries(bool eraseAll);
	Multithreading::Task* unk10;
	Multithreading::Event unk14;
	unsigned int flags;
	bool unk1C;
	bool unk1D;
};

// FUNCTION: 0x00A6CF40
AnimModelLod::~AnimModelLod()
{
	if (unk1C == 1 && unk1D == 0) {
		if (!Multithreading::ThreadManager::Get()->RemoveTask(unk10)) {
			if (!unk14.Wait(0))
				unk14.Wait(0xffffffff);
			if (unk10->inner != 0)
				delete unk10->inner;
		}
	}
	if (unk10 != 0)
		delete unk10;
	unk10 = 0;
	DestroyEntries(false);
}
