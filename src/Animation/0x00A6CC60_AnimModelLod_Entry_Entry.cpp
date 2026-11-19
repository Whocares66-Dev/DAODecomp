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
	~vector();
	int pad[4];
};
}

namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
	SynchSafePointer(void* object);
	~SynchSafePointer();
	int pad0[2];
};
}

namespace AnimModelLod {
class Entry {
public:
	Entry(const std::wstring& name);
	~Entry();
	void RequestResources();
	std::wstring name;
	std::vector<int> list;
	std::vector<Multithreading::SynchSafePointer<int> > ptrs;
	Multithreading::SynchSafePointer<int> ptrA;
	Multithreading::SynchSafePointer<int> ptrB;
	int unk4C;
	bool unk50;
};
}

using namespace AnimModelLod;

// FUNCTION: 0x00A6CC60
AnimModelLod::Entry::~Entry()
{
}
