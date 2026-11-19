// Candidate for 0x00A6DA00 AnimModelLod::AnimModelLod.

namespace std {
class wstring {
public:
	wstring(const wstring& other);
	~wstring();
	int pad[7];
};

template <class T>
class vector {
public:
	vector(unsigned int count);
	void _Tidy() throw();
	~vector() { _Tidy(); }
	int pad0;
	T* first;
	T* last;
	int pad1;
};
}

extern std::wstring g_emptyString;

namespace ECMemory {
unsigned int GetCurrentPoolId();
}

namespace Stub {
int ReturnMaxInt();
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
	Event(unsigned char manualReset, unsigned char initialState);
	~Event();
	void* handle;
};
}

namespace GraphicsStructures {
class ConstructObjectTask : public Multithreading::Task {
public:
	ConstructObjectTask(void* event, void* name, void* name2, int a, int b, int c, void* name3, void* variant, int word, int pool);
	int pad[(0xb4 - 0x1c) / 4];
};
}

void _invalid_parameter_noinfo();

class AnimModelLod : public std::vector<void*> {
public:
	class Entry {
	public:
		Entry(const std::wstring& name);
		int pad[0x54 / 4];
	};
	AnimModelLod(const std::wstring& name, int a, int b, int c, int d);
	static void* s_defaultEntry;
	Multithreading::Task* unk10;
	Multithreading::Event unk14;
	unsigned int flags;
	bool unk1C;
	bool unk1D;
};

// FUNCTION: 0x00A6DA00
AnimModelLod::AnimModelLod(const std::wstring& name, int a, int b, int c, int d)
	: std::vector<void*>(1), unk14(1, 1)
{
	flags = 0;
	unk1C = false;
	unk1D = false;
	Entry* entry = new Entry(name);
	void** slot;
	if (first == 0 || last - first == 0) {
		slot = (void**)&s_defaultEntry;
	} else {
		unsigned int count = last - first;
		if (!(0u < count))
			_invalid_parameter_noinfo();
		slot = first;
	}
	*slot = entry;
	unk10 = new GraphicsStructures::ConstructObjectTask((void*)&unk14, (void*)&name, (void*)d, (int)Stub::ReturnMaxInt(), (int)ECMemory::GetCurrentPoolId(), a, (void*)b, (void*)c, (int)&g_emptyString, (int)&g_emptyString);
}
