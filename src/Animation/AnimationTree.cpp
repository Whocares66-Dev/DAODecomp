#include "../../include/Animation/AnimationTree.h"
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#define StructReader ListStructReader
#define ImageView ListImageView
#include "Gff4/ListReader.h"  // verified class header (tools/adopt.py)
#undef StructReader
#undef ImageView
#define TemplateView StructTemplateView
#define ImageView StructImageView
#define ListReader StructListReader
#define std StructReaderStd
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef std
#undef TemplateView
#undef ImageView
#undef ListReader
#include "Animation/WeightTween.h"  // verified class header (tools/adopt.py)

extern "C" void __cdecl _invalid_parameter_noinfo();

extern int DAT_00c313c4;


namespace Multithreading {
template<class T> class SynchSafePointer { public: int data[2]; void Release(); ~SynchSafePointer() { Release(); } };
}

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Gff4 {

}


struct Qword { unsigned int a,b; };

class Stub { public: int unk0; Stub(); ~Stub(); void* ClearDword_0x0(); Qword GetQword_0x0(); };



namespace Animation {
class AnimationManager {
public:
    static AnimationManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual ResourceHandle GetAnimation(const std::wstring& name);
};
}

__forceinline void AssignAnimation(ResourceHandle* handle, const ResourceHandle& animation) {
    *handle = animation;
}

__declspec(noinline) Qword Stub::GetQword_0x0() {
    Qword out;
    out.a = ((unsigned*)this)[0];
    out.b = ((unsigned*)this)[1];
    return out;
}

namespace Gff4 {
void* ReadStringPtrAt(void* base, int offset);
}

__declspec(noinline) void* Gff4::StructReader::ReadStringPtr(void* field, void* defaultValue)
{
    if (field != 0) {
        int* p = (int*)((Stub*)this)->GetQword_0x0().a;
        int* base = (int*)(p[6] + (int)p);
        int offset = (int)dataPtr + ((int*)field)[2] - (int)base;
        return Gff4::ReadStringPtrAt(base, offset);
    }
    return *(void**)defaultValue;
}

__declspec(noinline) void* Gff4::StructReader::ReadList(void* field, void* valueRef)
{
    if (valueRef != 0) {
        int idx = *(int*)((char*)dataPtr + *(int*)((char*)valueRef + 8));
        if (idx != -1) {
            unsigned int count = *(unsigned short*)((char*)valueRef + 4);
            unsigned int* img = (unsigned int*)image;
            unsigned int size = imageSize;
            *(int*)field = (int)img + idx + *(int*)((char*)img + 0x18);
            *(unsigned int*)((char*)field + 0xc) = count;
            *(unsigned int**)((char*)field + 4) = img;
            *(unsigned int*)((char*)field + 8) = size;
            return field;
        }
    }
    *(int*)field = 0;
    *(int*)((char*)field + 4) = 0;
    *(int*)((char*)field + 8) = 0;
    *(int*)((char*)field + 0xc) = -1;
    return field;
}

namespace Animation {
#pragma vtordisp(off)
}

namespace General {
class SafePointer {
public:
    void* Assign(void* target);
    int pad0[2];
};
}


namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : last - first; }
    T& vec_at(unsigned int index) {
        if (!(index < size())) {
            _invalid_parameter_noinfo();
        }
        return first[index];
    }
    T& operator[](unsigned int index) {
        if (index < size()) {
            return vec_at(index);
        }
        return s_default;
    }
    int alval;
    T* first;
    T* last;
    T* end;
};
}

namespace Animation {
class ModelAnimationTree {
public:
    ModelAnimationTree();
    void ResizeEntries(unsigned int count);

    struct Entry {
        ResourceHandle handle;
        WeightTween tween;
        char tweenPadding[16];
        short pad30;
        bool active;
        char pad33;
    };
    int vptr;
    int unk4;
    General::SafePointer unk8;
    ECBase::ECDynArray<Entry> entries;
    int pad20[16];
};
}

// From src/Animation/0x00811F70_Animation_AnimationTree_GetNodeName.cpp
// FUNCTION: 0x00811F70
void* Animation::AnimationTree::GetNodeName(unsigned int index)
{
    int value = ((int*)unk18)[index * 7];
    if (value == -1) {
        return 0;
    }
    return (char*)unk10 + 4 + value;
}

// From src/Animation/0x00811FA0_Animation_AnimationTree_GetNodeClipName.cpp
// FUNCTION: 0x00811FA0
void* Animation::AnimationTree::GetNodeClipName(unsigned int index)
{
    int value = ((int*)unk18)[index * 7 + 1];
    if (value == -1) {
        return 0;
    }
    return (char*)unk10 + 4 + value;
}

// From src/Animation/0x00812030_Animation_AnimationTree_GetMemoryFootprint.cpp
// FUNCTION: 0x00812030
void Animation::AnimationTree::GetMemoryFootprint(unsigned int* bytes, unsigned int* other)
{
    *bytes = 0;
    *other = 0;
    *bytes = *bytes + 0x8c;
    *bytes = *bytes + unk1C * 8;
    if (unk8.unk0 != 0) {
        Resources* r = reinterpret_cast<Resources*>(&unk8);
        *bytes = *bytes + r->Size();
    }
}

// From src/Animation/0x00812830_Animation_AnimationTree_GetClipNames.cpp
// FUNCTION: 0x00812830
bool Animation::AnimationTree::GetClipNames(std::vector<unsigned int>* outVector)
{
    outVector->VectorReserveIfLarger(unk1C);
    unsigned int index = 0;
    if (unk1C > index) {
        do {
            void* name = GetNodeClipName(index);
            if (name != 0) {
                outVector->push_back(*(unsigned int*)&name);
            }
            index = index + 1;
        } while (index < unk1C);
    }
    return true;
}

// From src/Animation/0x00812880_Animation_AnimationTree_GetNodesWithClips.cpp
// FUNCTION: 0x00812880
unsigned char Animation::AnimationTree::GetNodesWithClips(std::vector<unsigned int>& outVector)
{
    unsigned int i;
    unsigned int n = unk1C;
    if (n > 0) {
        outVector.VectorReserveIfLarger(n);
    }
    i = 0;
    if (unk1C > 0) {
        do {
            void* clip = GetNodeClipName(i);
            if (clip != 0) {
                unsigned int name = (unsigned int)GetNodeName(i);
                outVector.push_back(name);
            }
            i = i + 1;
        } while (i < unk1C);
    }
    return 1;
}

// From src/Animation/0x008128E0_Animation_AnimationTree_GetNodeNames.cpp
// FUNCTION: 0x008128E0
bool Animation::AnimationTree::GetNodeNames(std::vector<void*>* outVector)
{
    outVector->resize(unk1C);
    for (unsigned int index = 0; index < unk1C; ++index) {
        void** dst = &(*outVector)[index];
        void* n = GetNodeName(index);
        *dst = n;
    }
    return true;
}

// From src/Animation/0x00813030_Animation_AnimationTree_AnimationTree.cpp
// FUNCTION: 0x00813030
Animation::AnimationTree::~AnimationTree() {
 if (unkC) operator delete(unkC);
 delete[] unk20;

}

// From src/Animation/0x00813140_Animation_AnimationTree_Load.cpp
// FUNCTION: 0x00813140
void Animation::AnimationTree::Load(void* gff)
{
    {
    const wchar_t* scratch;
    Gff4::ListReader list;
    Gff4::TemplateView tv;
    Gff4::StructReader* reader = (Gff4::StructReader*)gff;

    int blk = ((Stub*)gff)->GetQword_0x0().a;
    int offset = *(int*)(blk + 0x18);
    _ReadWriteBarrier();
    blk += offset;
    unk10 = blk;

    scratch = 0;
    void* f = ((Gff4::TemplateView*)reader->GetTemplateView(&tv))->FindFieldById(0xfb6);
    unk14 = (int)reader->ReadStringPtr(f, &scratch);
    _ReadWriteBarrier();

    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(&tv))->FindFieldById(0xfb5);
    reader->ReadList(&list, field);
    unk18 = (Node*)((char*)list.first + 4);
    unsigned int count = list.first != 0 ? *(unsigned int*)list.first : 0;
    unk1C = count;
    }

    unk20 = new ResourceHandle[unk1C];

    AnimationManager* mgr = AnimationManager::Get();
    unsigned int i = 0;
    if (i < unk1C) {
        do {
            ((stdext::hash_map<const wchar_t*, unsigned int>*)&map24)->operator[]((const wchar_t*)GetNodeName(i)) = i;
            const wchar_t* clip = (const wchar_t*)GetNodeClipName(i);
            if (clip != 0) {
                std::wstring w(clip);
                AssignAnimation(unk20 + i, mgr->GetAnimation(w));
            }
            i = i + 1;
        } while (i < unk1C);
    }
}

// From src/Animation/0x00813300_Animation_AnimationTree_AnimationTree.cpp
// FUNCTION: 0x00813300
Animation::AnimationTree::AnimationTree(void* gff, const Resources& resources)
{
    unk8 = resources;
    Load(gff);
    unkC = 0;
}

// From src/Animation/0x008133E0_Animation_AnimationTree_AnimationTree.cpp
// FUNCTION: 0x008133E0
Animation::AnimationTree::AnimationTree(void* gff, void* buffer)
{
    unkC = buffer;
    Load(gff);
}

// From src/Animation/0x00813510_Animation_AnimationTree_CreateInstance.cpp
// FUNCTION: 0x00813510
void* Animation::AnimationTree::CreateInstance()
{
    Animation::ModelAnimationTree* tree = new Animation::ModelAnimationTree();
    ECBase::ECDynArray<Animation::ModelAnimationTree::Entry>* entries = &tree->entries;
    ((Animation::ModelAnimationTree*)entries)->ResizeEntries(unk1C);
    for (unsigned int i = 0; i < unk1C; i++) {
        Animation::ModelAnimationTree::Entry& e = tree->entries[i];
        e.handle = (int*)&unk20[i];
        bool active = unk18[i].count > 0;
        e.active = active;
        if (active) {
            e.tween.SetImmediate(1.0f);
        }
    }
    tree->unk8.Assign(this);
    return tree;
}
