// std::_Tree<std::wstring,RefHandle>::_Tree: head node, empty key string, handle at +0x28.
namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
	SynchSafePointer(void* object);
	SynchSafePointer(const SynchSafePointer& o) : target(o.target), weak(o.weak) {}
	void Release();
	~SynchSafePointer() { Release(); }
	void* target;
	unsigned char weak;
};
}

struct ResourceHandle {
	void* target;
	bool weak;
	ResourceHandle& operator=(const ResourceHandle& other);
};

namespace std {
struct wstring {
	wstring();
	~wstring();
	int pad[7];
};
template <class K, class V>
struct map {
	static void* _Buynode();
};

template <class K, class V>
struct TreeHead {
	TreeHead() {
		head = std::map<K, V>::_Buynode();
		((unsigned char*)head)[0x31] = 1;
		*(void**)((char*)head + 4) = head;
		*(void**)head = head;
		*(void**)((char*)head + 8) = head;
		size = 0;
	}
	~TreeHead();
	void* head;
	unsigned int size;
};

template <class K, class V>
class _Tree {
public:
	_Tree(Multithreading::SynchSafePointer<int> a);
	int unk0;
	TreeHead<K, V> th;
	std::wstring key;
	Multithreading::SynchSafePointer<int> handle;
};
}

struct RefHandle;

// FUNCTION: 0x008100C0
template <class K, class V>
std::_Tree<K, V>::_Tree(Multithreading::SynchSafePointer<int> a)
	: handle(0)
{
	(ResourceHandle&)handle = (ResourceHandle&)a;
}

template class std::_Tree<std::wstring, RefHandle>;
