#include <intrin.h>
// Candidate for 0x00813140 Animation::AnimationTree::Load.

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace stdext {
template<class K, class V>
struct hash_map {
    V& operator[](const K& key);
};
}

namespace Gff4 {
class TemplateView {
public:
    unsigned a,b,c,d;
    void* FindFieldById(unsigned int fieldId);
};
struct ListReader { unsigned* data; unsigned image, imageSize, type; };
class StructReader {
public:
    unsigned int unk0, unk4, unk8; void* dataPtr;
    void* GetTemplateView(void* out);
    void* ReadStringPtr(void* field, void* defaultValue);
    void* ReadList(void* out, void* field);
};
}

struct Qword { unsigned int a,b; };
class Stub {
public:
    Qword GetQword_0x0();
};

namespace Multithreading { template<class T> class SynchSafePointer { public: int p[2]; ~SynchSafePointer(); }; }
class ResourceHandle;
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
class ResourceHandle {
public:
    ResourceHandle();
    ~ResourceHandle();
    ResourceHandle& operator=(const ResourceHandle& h);
private:
    int pad[2];
};

__forceinline void AssignAnimation(ResourceHandle* handle, const ResourceHandle& animation) {
    *handle = animation;
}
namespace Animation {
class AnimationTree {
public:
    void* GetNodeName(unsigned int index);
    void* GetNodeClipName(unsigned int index);
    void Load(void* gff);
private:
    char pad0[0x10];
    int unk10;
    int unk14;
    int* unk18;
    unsigned int unk1C;
    ResourceHandle* unk20;
    stdext::hash_map<const wchar_t*, unsigned int> unk24;
};
}

__declspec(noinline) Qword Stub::GetQword_0x0() {
    Qword out;
    out.a = ((unsigned*)this)[0];
    out.b = ((unsigned*)this)[1];
    return out;
}
namespace Gff4 { void* ReadStringPtrAt(void* base, int offset); }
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
            unsigned int* img = (unsigned int*)unk0;
            unsigned int size = unk4;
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
    unk18 = (int*)((char*)list.data + 4);
    unsigned int count = list.data != 0 ? *(unsigned int*)list.data : 0;
    unk1C = count;
    }

    unk20 = new ResourceHandle[unk1C];

    AnimationManager* mgr = AnimationManager::Get();
    unsigned int i = 0;
    if (i < unk1C) {
        do {
            unk24[(const wchar_t*)GetNodeName(i)] = i;
            const wchar_t* clip = (const wchar_t*)GetNodeClipName(i);
            if (clip != 0) {
                std::wstring w(clip);
                AssignAnimation(unk20 + i, mgr->GetAnimation(w));
            }
            i = i + 1;
        } while (i < unk1C);
    }
}
