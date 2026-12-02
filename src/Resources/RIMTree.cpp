#include "RIMTreeManager.h"
#include "ECFileAccess/Aliases.h"
#include "ECResMan/ResMan.h"

template <> ECBase::ECDynArray<ECBase::ECString>::ECDynArray(unsigned int);
template <> ECBase::ECDynArray<ECBase::ECString>::~ECDynArray();
template <> void *ECBase::ECDynArray<ECBase::ECString>::At(unsigned int);

static __forceinline const ECBase::ECString &FindAlias(const ECBase::ECString &name)
{
    return ECFileAccess::Aliases::Get()->Find(name);
}

// From src/Resources/0x00A58510_RIMTree_MakeRimFileName.cpp
// FUNCTION: 0x00A58510
ECBase::ECString RIMTree::MakeRimFileName(const ECBase::ECString &name)
{
    ECBase::ECString result(name);
    if (!result.empty())
    {
        result.append(L".rim");
    }
    return result;
}

// FUNCTION: 0x00A58590
ECBase::ECString RIMTree::GetRimPath(const ECBase::ECString &name)
{
    ECBase::ECString result;
    if (addinFolder.size() == 0)
    {
        ECBase::ECString path = name + L".arl";
        if (ECResMan::Manager()->ResolveFilePath(&path))
        {
            unsigned pos = path.rfind(L".arl");
            if (pos != -1)
            {
                result = path.Left(pos) + L"\\";
                goto found;
            }
        }
        result = (L"ENV:" + name) + L"\\";
    found:;
    }
    else
    {
        result = addinFolder + FindAlias(L"ADDINS_ENV") + name + L"\\";
    }

    return result;
}

// From src/Resources/0x00A587E0_RIMTree_AreAllRimsLoaded.cpp
// FUNCTION: 0x00A587E0
bool RIMTree::AreAllRimsLoaded()
{
    bool result = true;
    ECBase::ECDynArray<ECBase::ECString> *names = &rimNames;
    unsigned count = names->size();
    for (unsigned i = 0; i < count; ++i)
    {
        ECBase::ECString out = MakeRimFileName((*static_cast<const ECBase::ECDynArray<ECBase::ECString> *>(names))[i]);
        if (ECResMan::Manager()->GetRimLoadState(&out) != 2)
        {
            result = false;
            break;
        }
    }
    return result;
}

// From src/Resources/0x00A588F0_RIMTree_Load.cpp
// FUNCTION: 0x00A588F0
bool RIMTree::Load()
{
    ECBase::ECDynArray<ECBase::ECString> *names = &rimNames;
    bool result = true;
    unsigned count = names->size();
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            ECBase::ECString name =
                MakeRimFileName((*static_cast<const ECBase::ECDynArray<ECBase::ECString> *>(names))[i]);
            int st = ECResMan::Manager()->GetRimLoadState(&name);
            if (st != 2 && st != 1)
            {
                ECBase::ECString path =
                    GetRimPath((*static_cast<const ECBase::ECDynArray<ECBase::ECString> *>(names))[i]);
                ECResMan::Manager()->AddSource(&path, true, 0x186a7, 0, 0, 0, 0);
                result = ECResMan::Manager()->LoadRim(&name, false, 0, 0, -1, -1, -1);
                if (!result)
                    break;
                manager->SendRimLoaded(const_cast<ECBase::ECString *>(
                    &(*static_cast<const ECBase::ECDynArray<ECBase::ECString> *>(names))[i]));
            }
        } while (++i < count);
    }
    return result;
}

// From src/Resources/0x00A58B00_RIMTree_UpdateUnload.cpp
// FUNCTION: 0x00A58B00
bool RIMTree::UpdateUnload()
{
    bool result = true;
    ECBase::ECDynArray<ECBase::ECString> *names = &rimNames;
    unsigned count = names->size();
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            ECBase::ECString name =
                MakeRimFileName((*static_cast<const ECBase::ECDynArray<ECBase::ECString> *>(names))[i]);
            if (ECResMan::Manager()->IsRimRegistered(&name) == true)
            {
                int state = ECResMan::Manager()->GetRimLoadState(&name);
                if (state == 2 || state == 1)
                {
                    manager->SendRimUnloaded((*static_cast<const ECBase::ECDynArray<ECBase::ECString> *>(names))[i]);
                    ECResMan::Manager()->ReleaseRim(&name);
                    result = false;
                }
                else if (state == 3)
                    result = false;
                else if (state == 0)
                {
                    ECBase::ECString path = GetRimPath(*static_cast<ECBase::ECString *>(names->At(i)));
                    ECResMan::Manager()->ReleaseSource(&path);
                }
            }
            else
            {
                ECBase::ECString path =
                    GetRimPath((*static_cast<const ECBase::ECDynArray<ECBase::ECString> *>(names))[i]);
                ECResMan::Manager()->ReleaseSource(&path);
            }
        } while (++i < count);
    }
    return result;
}

// FUNCTION: 0x00A58D40
bool RIMTree::HasNoChildren() const
{
    unsigned n = children.map.size();
    _ReadWriteBarrier();
    return n == 0;
}

// From src/Resources/0x00A58E30_RIMTree_FindNode.cpp
// FUNCTION: 0x00A58D90
template <> void WStringMap<RIMTree *>::ClearAndDeleteValues()
{
    for (Map::iterator it = map.begin(); it != map.end(); ++it)
    {
        delete it->second;
    }
    map.clear();
}

// FUNCTION: 0x00A58E30
RIMTree *RIMTree::FindNode(void *key)
{
    RIMTree *self = this;
    if (name.EqualsNoCase(static_cast<ECBase::ECString *>(key)) == true && HasNoChildren() == true)
        return this;
    WStringMap<RIMTree *> &childMap = children;
    RIMTree *c = childMap.GetOrDefault(*static_cast<const ECBase::ECString *>(key));
    if (c != 0 && c->HasNoChildren() == true)
        return c;
    WStringMap<RIMTree *>::Iterator scan;
    if (childMap.map.size() != 0)
    {
        scan.it = childMap.map.begin();
        scan.valid = true;
        while (scan.valid)
        {
            RIMTree **value = scan.valid ? const_cast<RIMTree **>(&scan.it->second) : &self->children.defaultValue;
            RIMTree *child = *value;
            void *k = key;
            RIMTree *r = child->FindNode(k);
            if (r)
                return r;
            if (!scan.valid)
                return 0;
            ++scan.it;
            if (scan.it == childMap.map.end())
                break;
        }
    }
    return 0;
}

// FUNCTION: 0x00A58FC0
void RIMTree::AppendChildren(ECBase::ECDynArray<RIMTree *> *outVector)
{
    WStringMap<RIMTree *>::Iterator scan;
    WStringMap<RIMTree *> &childMap = children;
    if (childMap.map.size() != 0)
    {
        scan.it = childMap.map.begin();
        scan.valid = true;
        while (scan.valid)
        {
            unsigned char valid = scan.valid;
            RIMTree **value = valid ? const_cast<RIMTree **>(&scan.it->second) : &children.defaultValue;
            outVector->push_back(*value);
            if (!valid)
                break;
            ++scan.it;
            if (scan.it == children.map.end())
                break;
        }
    }
}

// FUNCTION: 0x00A59490
RIMTree::RIMTree(RIMTreeManager *treeManager) : name(L""), children(0), rimNames(0), parent(0), manager(treeManager)
{
}

// This method calls vector::size out of line, while AppendChildren inlines it.
#pragma inline_depth(0)

// From src/Resources/0x00A595B0_RIMTree_CollectDescendants.cpp
// FUNCTION: 0x00A595B0
void RIMTree::CollectDescendants(ECBase::ECDynArray<RIMTree *> *outVector)
{
    RIMTree *local = this;
    outVector->push_back(local);
    AppendChildren(outVector);
    unsigned int i = 0;
    if (outVector->size() > 0)
    {
        do
        {
            RIMTree **first = outVector->RawFirst();
            unsigned int n = first ? (unsigned int)(outVector->RawLast() - first) : 0;
            RIMTree **p;
            if (i < n)
            {
                _ReadWriteBarrier();
                p = first + i;
            }
            else
            {
                p = &ECBase::ECDynArray<RIMTree *>::s_default;
            }
            (*p)->AppendChildren(outVector);
            i = i + 1;
        } while (i < outVector->size());
    }
}

#pragma inline_depth(255)

// From src/Resources/0x00A59520_RIMTree_RIMTree.cpp
// FUNCTION: 0x00A59520
RIMTree::~RIMTree()
{
    UpdateUnload();
    children.ClearAndDeleteValues();
}

#include "Gff4/StructReader.h"
#include "Gff4/Field.h"
#include "Gff4/ListReader.h"
#include "Gff4/ImageView.h"

inline __declspec(noinline) void *Gff4::StructReader::MakeListReader(void *out, void *valueRef)
{
    unsigned int local[2];
    Field *field = static_cast<Field *>(valueRef);
    ListPointer *list = static_cast<ListPointer *>(out);
    if (field != 0)
    {
        unsigned int offset = *reinterpret_cast<unsigned int *>(dataPtr + field->unk08);
        if (offset != ~0u)
        {
            ImageHeader *header = reinterpret_cast<ImageHeader *>(Gff4::ReadStringPtrAt(local, 0));
            char *data = reinterpret_cast<char *>(header) + header->dataBase;
            list->offset = offset;
            list->data = data;
            return out;
        }
    }
    list->data = 0;
    list->offset = ~0u;
    return out;
}

// The executable calls the out-of-line resize at 0x00616F20.
template <> void std::vector<ECBase::ECString>::resize(unsigned int);

static __forceinline Gff4::ListReader ReadChildList(const Gff4::StructReader &reader, const Gff4::Field *field)
{
    if (field)
    {
        const int index = *reinterpret_cast<const int *>(reader.dataPtr + field->unk08);
        if (index != -1)
        {
            Gff4::ListReader result;
            Gff4::ImageHeader *header = reader.image;
            unsigned int imageAddress = reinterpret_cast<unsigned int>(header);
            unsigned int size = reader.imageSize;
            result.elementType = static_cast<unsigned short>(field->typeWord);
            result.listAddress = imageAddress + header->dataBase + index;
            result.imageAddress = imageAddress;
            result.imageSize = size;
            return result;
        }
    }
    return Gff4::ListReader(0, 0, 0, 0xffffffffu);
}

static __forceinline void ReadRimChild(WStringMap<RIMTree *> &map, RIMTree *child, RIMTree *parent,
                                       Gff4::StructReader &element)
{
    RIMTree *value = child;
    child->ReadFromStruct(&element, parent, 0);
    if (!map.Insert(child->name, value))
        delete child;
}

// FUNCTION: 0x00A59980
void RIMTree::ReadFromStruct(Gff4::StructReader *reader, RIMTree *parentTree, const ECBase::ECString *folder)
{
    name = reader->ReadWStringById(0xcdd, ECBase::ECString());
    parent = parentTree;
    if (folder)
        addinFolder = *folder;

    Gff4::StructReader::ListPointer names;
    reader->MakeListReader(&names, reader->GetTemplateView().FindFieldById(0xcdb));
    if (names.data && names.offset != 0xffffffffu)
    {
        const unsigned int count = *reinterpret_cast<const unsigned int *>(names.data + names.offset);
        rimNames.resize(count);
        const int offset = names.offset;
        for (unsigned int i = 0; i < count; ++i)
            rimNames[i] =
                ECBase::ECString(static_cast<const wchar_t *>(Gff4::ReadStringPtrAt(names.data, offset + (i + 1) * 4)));
    }

    Gff4::ListReader list = ReadChildList(*reader, reader->GetTemplateView().FindFieldById(0xcdc));
    if (list.first)
    {
        unsigned int count = *list.first;
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::StructReader element = list.GetStructElement(i);
            if (element.dataPtr)
            {
                ReadRimChild(children, new RIMTree(manager), this, element);
            }
        }
    }
}
