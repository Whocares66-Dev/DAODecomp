namespace Graphics {
class IMemoryFootprint {
public:
	virtual ~IMemoryFootprint() {}
};
}

namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
	~SynchSafePointer();
	void Release();
	int pad0[2];
};
}

namespace std {
template <class T>
struct vector {
	void _Tidy();
	~vector() { _Tidy(); }
	int pad[4];
};

template <>
struct vector<void*> {
	void _Tidy() throw();
	~vector() throw() { _Tidy(); }
	int pad[4];
};
}

namespace Animation {
class ModelAnimationTree : public Graphics::IMemoryFootprint {
public:
	class Entry {
	public:
		int pad[4];
	};
	virtual ~ModelAnimationTree();
	int pad0[1];
	Multithreading::SynchSafePointer<int> unk8;
	std::vector<Entry> entries;
	int pad1[12];
	std::vector<void*> unk50;
};
}

using namespace Animation;

// FUNCTION: 0x00814530
ModelAnimationTree::~ModelAnimationTree()
{
}
