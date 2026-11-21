
#include <intrin.h>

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

namespace Gff4 {
struct FieldDesc {
    int unk0;
    unsigned short shortVal;
    unsigned short unk6;
    int offset;
};

class TemplateView {
public:
    int unk[4];
    FieldDesc* FindFieldById(unsigned int fieldId);
};

class ListReader;
class StructReader {
public:
    TemplateView GetTemplateView();
    const wchar_t* ReadStringPtr(FieldDesc* field, const wchar_t* const& defaultValue);
    void MakeListReader(DependencyEntry& result, FieldDesc* field);
    __forceinline ListReader ReadList(FieldDesc* field);
    void* image;
    unsigned int imageSize;
    int unk8;
    char* dataPtr;
};

class ListReader {
public:
    StructReader GetStructElement(unsigned int index);
    ListReader() : dataPtr(0), image(0), imageSize(0), elemSize(-1) {}
    ListReader(void* img, unsigned int size, unsigned int elem, char* data) : dataPtr(data), image(img), imageSize(size), elemSize(elem) {}
    char* dataPtr;
    void* image;
    unsigned int imageSize;
    unsigned int elemSize;
};

__forceinline ListReader StructReader::ReadList(FieldDesc* field) {
    if (field) {
        int offset = field->offset;
        char* ptr = dataPtr;
        int off = *(int*)(ptr + offset);
        if (off != -1) {
            unsigned int elem = field->shortVal;
            char* data = (char*)image + *(int*)((char*)image + 0x18) + off;
            return ListReader(image, imageSize, elem, data);
        }
    }
    return ListReader();
}

class ImageView {
public:
    void GetRootStructReader(StructReader& out);
    void* data;
    int size;
};
}

class Resources {
public:
    Resource* resource;
    ~Resources() { Release(); }
    static Resources Find(const void* name, unsigned int type);
    int Size();
    void* Data();
    void Release();
};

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
    Resources resource = Resources::Find(name, DAT_00AF046C);
    unsigned int i = 0;
    if (resource.resource == 0) return false;
    {
        Gff4::ImageView img;
        int size = resource.Size();
        img.data = resource.Data();
        img.size = size;
        Gff4::StructReader root;
        img.GetRootStructReader(root);
        Gff4::FieldDesc* f = root.GetTemplateView().FindFieldById(0x61a8);
        Gff4::ListReader list = root.ReadList(f);
        unsigned int count = list.dataPtr ? *(unsigned int*)list.dataPtr : 0;
        _ReadWriteBarrier();
        if (count > 0) {
            const wchar_t* defaultKey = 0;
            do {
                Gff4::StructReader elem = list.GetStructElement(i);
                Gff4::FieldDesc* f2 = elem.GetTemplateView().FindFieldById(0x61a9);
                const wchar_t* key = elem.ReadStringPtr(f2, defaultKey);
                Gff4::FieldDesc* f3 = elem.GetTemplateView().FindFieldById(0x61aa);
                DependencyEntry pair;
                elem.MakeListReader(pair, f3);
                DependencyEntry* __restrict e = &dependencies[key];
                i = i + 1;
                DependencyEntry::Set(e, pair.data, pair.offset);
            } while (i < count);
        }
        resources.push_back(resource);
    }
    return false;
}

