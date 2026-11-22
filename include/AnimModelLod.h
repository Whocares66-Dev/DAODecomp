#pragma once
#include <vector>
#include <string>
namespace std { template<> vector<void*>::vector(unsigned int); }
class AnimModel;
namespace Multithreading {
class Task { public: virtual ~Task(); char pad0[0x14]; union { Task* inner; AnimModel* unk18; }; };
class Event { public: Event(unsigned char, unsigned char); ~Event(); bool Reset(); bool Wait(unsigned int); void* handle; };
class ThreadManager { public: static ThreadManager* Get(); bool QueueTask(Task*, Task*); bool RemoveTask(Task*); };
template<class T> class SynchSafePointer { public: void CopyFrom(const SynchSafePointer&); SynchSafePointer(const SynchSafePointer& other) { CopyFrom(other); } ~SynchSafePointer() { Release(); } void Release(); int pad0[2]; };
}
namespace ECBase {
class ECString : public std::wstring {};
template<class T> class ECDynArray : public std::vector<T> { public: static T s_default; T& At(unsigned i) { if (i < size()) return operator[](i); return s_default; } };
}
namespace GraphicsStructures {
class ConstructTask : public Multithreading::Task {};
class ConstructObjectTask : public ConstructTask { public: ConstructObjectTask(void*, void*, void*, int, int, int, void*, void*, int, int); int pad[(0xb4 - 0x1c)/4]; };
class ConstructMergeObjectTask : public Multithreading::Task { public: ConstructMergeObjectTask(void*, void*, std::wstring*, int, unsigned int, int, int, int); int pad[(0x54 - 0x1c)/4]; };
class ConstructMorphMergeObjectTask : public Multithreading::Task { public: ConstructMorphMergeObjectTask(void*, void*, Multithreading::SynchSafePointer<int>, unsigned char, void*, int, int, int, int, int); int pad[(0x60 - 0x1c)/4]; };
}
class AnimModelLod : public std::vector<void*> {
public:
 class Entry { public: Entry(const std::wstring&); ~Entry(); bool PollResources(); int pad[0x54/4]; };
 __forceinline void** At(unsigned i) { if (_Myfirst && i < size()) return &operator[](i); return &s_defaultEntry; }
 __forceinline void Add(void* value) { push_back(value); }
 __forceinline bool TryPollResult(AnimModel*& result) { if (unk1D == true) { if (!unk10) return false; result = unk10->unk18; delete unk10; unk10 = 0; } else { result = 0; } return true; }
 bool Poll(AnimModel**); void DestroyEntries(bool); ~AnimModelLod();
 AnimModelLod(const std::wstring&, int, int, int, int);
 AnimModelLod(ECBase::ECDynArray<ECBase::ECString>*, Multithreading::SynchSafePointer<int>, int, int, int, int, int);
 static void* s_defaultEntry;
 Multithreading::Task* unk10; Multithreading::Event unk14; unsigned int flags; bool unk1C; bool unk1D;
};


