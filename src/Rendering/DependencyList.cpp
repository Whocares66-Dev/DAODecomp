#include "GraphicsStructures/DependencyList.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

inline Resources::~Resources()
{
    Release();
}

extern const unsigned int DAT_00AF046C;

template <>
DependencyEntry &stdext::hash_map<const wchar_t *, DependencyEntry, ECBase::ECHashParams<const wchar_t *> >::operator[](
    const wchar_t *const &key);

template <> void std::vector<Resources>::push_back(const Resources &value);

typedef GraphicsStructures::DependencyList::DependencyMap DependencyMap;
template __declspec(noinline) DependencyMap::Iterator DependencyMap::Base::_Mybase::lower_bound(const wchar_t *const &key);

static __forceinline Gff4::ListReader ReadList(Gff4::StructReader &reader, Gff4::Field *field)
{
    if (field)
    {
        int offset = field->unk08;
        char *ptr = reader.dataPtr;
        int off = *(int *)(ptr + offset);
        if (off != -1)
        {
            unsigned int elem = static_cast<unsigned short>(field->typeWord);
            char *data = reinterpret_cast<char *>(reader.image) + reader.image->dataBase + off;
            return Gff4::ListReader(reinterpret_cast<unsigned int>(data), reinterpret_cast<unsigned int>(reader.image),
                                    reader.imageSize, elem);
        }
    }
    return Gff4::ListReader(0, 0, 0, -1);
}

static __forceinline void SetDependencyEntry(DependencyEntry *__restrict dst, const char *data, unsigned int offset)
{
    dst->data = data;
    dst->offset = offset;
}

// FUNCTION: 0x005796A0
GraphicsStructures::DependencyList::DependencyList()
{
}

// 0x005ABAF0 returns a cursor containing both the checked STL iterator and a
// found flag. The address library labels it as the STL's iterator-only find.
// FUNCTION: 0x005ABAF0
DependencyMap::Cursor GraphicsStructures::DependencyList::FindDependency(const wchar_t *const &key)
{
    DependencyMap::Cursor result;
    DependencyMap::Iterator entry = dependencies.lower_bound(key);
    if (entry != dependencies.end())
    {
        result.second = true;
        result.first = entry;
    }
    return result;
}

// FUNCTION: 0x005ABB60
DependencyEntry GraphicsStructures::DependencyList::FindNoCase(const ECBase::ECString &key)
{
    const wchar_t *lower;
    DependencyMap::Cursor result = FindDependency((lower = key.ToLowerAscii().c_str(), lower));
    if (result.second)
        return result.first->second;
    return DependencyEntry();
}

// FUNCTION: 0x005AC3D0
bool GraphicsStructures::DependencyList::Load(const void *name)
{
    Resources resource = Resources::Find(const_cast<void *>(name), DAT_00AF046C);
    unsigned int i = 0;
    if (resource.resource == 0)
        return false;
    {
        Gff4::ImageView img;
        int size = resource.Size();
        img.unk0 = (unsigned int)resource.Data();
        img.unk4 = size;
        Gff4::StructReader root;
        img.GetRootStructReader(&root);
        Gff4::Field *f = (Gff4::Field *)root.GetTemplateView().FindFieldById(0x61a8);
        Gff4::ListReader list = ReadList(root, f);
        unsigned int count = list.first ? *(unsigned int *)list.first : 0;
        _ReadWriteBarrier();
        if (count > 0)
        {
            const wchar_t *defaultKey = 0;
            do
            {
                Gff4::StructReader elemStorage = list.GetStructElement(i);
                Gff4::StructReader &elem = (Gff4::StructReader &)elemStorage;
                Gff4::Field *f2 = (Gff4::Field *)elem.GetTemplateView().FindFieldById(0x61a9);
                const wchar_t *key = (const wchar_t *)elem.ReadStringPtr(f2, &defaultKey);
                Gff4::Field *f3 = (Gff4::Field *)elem.GetTemplateView().FindFieldById(0x61aa);
                Gff4::StructReader::ListPointer pair;
                elem.MakeListReader(&pair, f3);
                DependencyEntry *__restrict e = &dependencies[key];
                i = i + 1;
                SetDependencyEntry(e, pair.data, pair.offset);
            } while (i < count);
        }
        resources.push_back(resource);
    }
    return false;
}
