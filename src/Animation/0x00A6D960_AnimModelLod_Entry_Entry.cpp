#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();
namespace std {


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

// FUNCTION: 0x00A6D960
AnimModelLod::Entry::Entry(const std::wstring& name)
	: name(name), list(0), ptrs(0), ptrA(0), ptrB(0)
{
	unk4C = 0;
	unk50 = false;
	RequestResources();
}
