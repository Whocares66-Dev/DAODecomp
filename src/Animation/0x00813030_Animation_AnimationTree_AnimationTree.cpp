// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x008134e0 Animation::AnimationTree::ScalarDeletingDestructor cannot be right because the secondary vtable slot is the compiler-generated scalar deleting destructor of a virtual destructor; all 221 function bytes match, checker reports only this generated-symbol name mismatch (score 4).
class Resources { public: void* resource; void Release(); ~Resources() { Release(); } };
namespace std {
template<class T> class list { public: int data[4]; void _Tidy() throw(); ~list() throw() { _Tidy(); } };
template<class T> class vector { public: T* first; T* last; T* end; ~vector() throw() { if (first) operator delete(first); first = 0; last = 0; end = 0; } };
}
namespace Multithreading {
class SynchSafePointerListBase { public: virtual ~SynchSafePointerListBase(); virtual bool IsUnreferenced(); int pad[10]; };
template<class T> class SynchSafePointerList : public virtual SynchSafePointerListBase { public: virtual ~SynchSafePointerList(); };
template<class T> class SynchSafePointer { public: int data[2]; void Release(); ~SynchSafePointer() { Release(); } };
}
namespace Animation {
class AnimationTree : public Multithreading::SynchSafePointerList<AnimationTree> {
public:
 virtual void CreateInstance(); virtual void GetMemoryFootprint(unsigned int*, unsigned int*); virtual ~AnimationTree();
 Resources resource;
 void* unkC;
 int unk10, unk14, unk18, unk1C;
 Multithreading::SynchSafePointer<AnimationTree>* unk20;
 int unk24;
 std::list<int> unk28;
 int* unk38; int* unk3C; int* unk40;
 int unk44[4];
};
}
// FUNCTION: 0x00813030
Animation::AnimationTree::~AnimationTree() {
 if (unkC) operator delete(unkC);
 delete[] unk20;
 if (unk38) operator delete(unk38);
 unk38 = 0; unk3C = 0; unk40 = 0;
}



