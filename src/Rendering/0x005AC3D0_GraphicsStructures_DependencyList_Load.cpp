#include <intrin.h>
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "Resources.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"

// These headers also publish older, incompatible views of neighboring types.
#define StructReader ListStructReader
#define ImageView ListImageView
#include "Gff4/ListReader.h"
#undef ImageView
#undef StructReader
#define wstring ReaderWString
#define TemplateView ReaderTemplateView
#define ImageView ReaderImageView
#define ListReader ReaderListReader
#include "Gff4/StructReader.h"
#undef ListReader
#undef ImageView
#undef TemplateView
#undef wstring

inline Resources::~Resources() { Release(); }

extern const unsigned int DAT_00AF046C;
class Resource;
struct DependencyEntry;

namespace stdext {
template<class K, class V> class hash_map {
public:
    V& operator[](const K& key);
private:
    int pad0[0x34 / 4];
};
}

struct ListScratch : Gff4::ListReader {
    ListScratch() { unk0 = 0; unk4 = 0; unk8 = 0; unkC = -1; }
    ListScratch(void* img, unsigned int size, unsigned int elem, char* data) {
        unk0 = (unsigned int)data; unk4 = (unsigned int)img; unk8 = size; unkC = elem;
    }
};

static __forceinline ListScratch ReadList(Gff4::StructReader& reader, Gff4::Field* field) {
    if (field) {
        int offset = field->offset;
        char* ptr = reader.dataPtr;
        int off = *(int*)(ptr + offset);
        if (off != -1) {
            unsigned int elem = field->type;
            char* data = (char*)reader.image + *(int*)((char*)reader.image + 0x18) + off;
            return ListScratch(reader.image, reader.imageSize, elem, data);
        }
    }
    return ListScratch();
}

// MSVC's aggregate return passes the same output pointer as the header interface.
typedef Gff4::TemplateView (Gff4::StructReader::*TemplateViewByValue)();

namespace std { template<class T> class vector { public: void push_back(const T& value); }; }

struct DependencyEntry {
    const char* data;
    unsigned int offset;
    static __forceinline void Set(DependencyEntry* __restrict dst, const char* data, unsigned int offset) {
        dst->data = data;
        dst->offset = offset;
    }
};

namespace GraphicsStructures {
class DependencyList {
public:
    bool Load(const void* name);
    stdext::hash_map<const wchar_t*, DependencyEntry> dependencies;
    std::vector<Resources> resources;
};
}

// FUNCTION: 0x005AC3D0
bool GraphicsStructures::DependencyList::Load(const void* name)
{
    Resources resource = Resources::Find(const_cast<void*>(name), DAT_00AF046C);
    unsigned int i = 0;
    if (resource.resource == 0) return false;
    {
        unsigned __int64 imageStorage;
        Gff4::ImageView& img = (Gff4::ImageView&)imageStorage;
        int size = resource.Size();
        img.unk0 = (unsigned int)resource.Data();
        img.unk4 = size;
        Gff4::StructReader root;
        img.GetRootStructReader(&root);
        Gff4::Field* f = (Gff4::Field*)(root.*reinterpret_cast<TemplateViewByValue>(&Gff4::StructReader::GetTemplateView))().FindFieldById(0x61a8);
        ListScratch list = ReadList(root, f);
        unsigned int count = list.first ? *(unsigned int*)list.first : 0;
        _ReadWriteBarrier();
        if (count > 0) {
            const wchar_t* defaultKey = 0;
            do {
                Gff4::ListStructReader elemStorage = list.GetStructElement(i);
                Gff4::StructReader& elem = (Gff4::StructReader&)elemStorage;
                Gff4::Field* f2 = (Gff4::Field*)(elem.*reinterpret_cast<TemplateViewByValue>(&Gff4::StructReader::GetTemplateView))().FindFieldById(0x61a9);
                const wchar_t* key = (const wchar_t*)elem.ReadStringPtr(f2, &defaultKey);
                Gff4::Field* f3 = (Gff4::Field*)(elem.*reinterpret_cast<TemplateViewByValue>(&Gff4::StructReader::GetTemplateView))().FindFieldById(0x61aa);
                DependencyEntry pair;
                elem.MakeListReader(&pair, f3);
                DependencyEntry* __restrict e = &dependencies[key];
                i = i + 1;
                DependencyEntry::Set(e, pair.data, pair.offset);
            } while (i < count);
        }
        resources.push_back(resource);
    }
    return false;
}

