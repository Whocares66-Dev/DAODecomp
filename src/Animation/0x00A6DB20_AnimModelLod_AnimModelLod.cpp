// Candidate for 0x00A6DB20 AnimModelLod::AnimModelLod.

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
	T* end;
	struct iterator { vector* owner; T* pos; };
    iterator insert(iterator where, const T& value);
    unsigned size() const { return first == 0 ? 0 : last-first; }
    unsigned capacity() const { return first == 0 ? 0 : end-first; }
    T& operator[](unsigned i);
    void push_back(const T& value);
    __forceinline void Add(T value) { push_back(value); }
};
}

void _invalid_parameter_noinfo();
namespace ECBase {
class ECString : public std::wstring {};
template <class T>
class ECDynArray : public std::vector<T> {
public:
 static T s_default;
 T& At(unsigned i) { if (i < size()) return operator[](i); return s_default; }
};
}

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

template <class T>
class SynchSafePointer {
public:
	void CopyFrom(const SynchSafePointer& other);
	SynchSafePointer(const SynchSafePointer& other) { CopyFrom(other); }
	~SynchSafePointer() { Release(); }
	void Release();
	int pad0[2];
};
}

namespace GraphicsStructures {
class ConstructMergeObjectTask : public Multithreading::Task {
public:
	ConstructMergeObjectTask(void* event, void* partNames, std::wstring* name, int limit, unsigned int pool, int w0, int w1, int w2);
	int pad[(0x54 - 0x1c) / 4];
};

class ConstructMorphMergeObjectTask : public Multithreading::Task {
public:
	ConstructMorphMergeObjectTask(void* event, void* partNames, Multithreading::SynchSafePointer<int> morphHandle, unsigned char flag, void* name, int w58, int pool, int w4c, int w50, int w54);
	int pad[(0x60 - 0x1c) / 4];
};
}

void _invalid_parameter_noinfo();
void* operator_new(unsigned int size);

template<class T> __forceinline T& std::vector<T>::operator[](unsigned i) {
    if(!(i < size())) _invalid_parameter_noinfo();
    return first[i];
}
template<class T> __forceinline void std::vector<T>::push_back(const T& value) {
    if(size() < capacity()) { T* p = last; *p = value; last=p+1; }
    else { iterator it; it.owner=this; it.pos=last; if(first > it.pos) _invalid_parameter_noinfo(); insert(it,value); }
}

class AnimModelLod : public std::vector<void*> {
public:
	class Entry {
	public:
		Entry(const std::wstring& name);
		int pad[0x54 / 4];
	};
	AnimModelLod(ECBase::ECDynArray<ECBase::ECString>* models, Multithreading::SynchSafePointer<int> morph, int p4, int p5, int p6, int p7, int p8);
	Multithreading::Task* unk10;
	Multithreading::Event unk14;
	unsigned int flags;
	bool unk1C;
	bool unk1D;
};

typedef AnimModelLod::Entry Entry;

// FUNCTION: 0x00A6DB20
AnimModelLod::AnimModelLod(ECBase::ECDynArray<ECBase::ECString>* models, Multithreading::SynchSafePointer<int> morph, int p4, int p5, int p6, int p7, int p8)
	: std::vector<void*>(0), unk14(1, 1)
{
	flags = 0;
	unk1C = false;
	unk1D = false;
    unsigned count = models->size();
    for(unsigned i=0;i<count;++i) {
        Add(new Entry(models->At(i)));
    }
	if (morph.pad0[0] == 0) {
		unk10 = new GraphicsStructures::ConstructMergeObjectTask(&unk14, models, (std::wstring*)p8,
			Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), p5, p6, p7);
	} else {
		unk10 = new GraphicsStructures::ConstructMorphMergeObjectTask(&unk14, models, morph, (unsigned char)p4, (void*)p8,
			Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), p5, p6, p7);
	}
}
