// The original translation unit of the object 0x005AB8F0..0x005AC5A0 (DependencyList).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/DependencyList.h"
#include "Gff4/Field.h"
#include "Gff4/FieldIds.h"
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"
#include "Gff4/ListReader.h"
#include "Gff4/ReadList.h"
#include "Gff4/StructReader.h"

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

extern const unsigned int DAT_00AF046C;

typedef GraphicsStructures::DependencyList::DependencyMap DependencyMap;

template DependencyMap::Iterator DependencyMap::Base::_Mybase::lower_bound(
    const wchar_t *const &key);

// FUNCTION: 0x005ABAF0
template <> DependencyMap::Cursor DependencyMap::FindCursor(const wchar_t *const &key)
{
    Cursor result;
    Iterator entry = lower_bound(key);
    if (entry != end())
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
    DependencyMap::Cursor result = dependencies.FindCursor((lower = key.ToLowerAscii().c_str(), lower));
    if (result.second)
        return result.first->second;
    return DependencyEntry();
}

// FUNCTION: 0x005AC3D0
bool GraphicsStructures::DependencyList::Load(const ECBase::ECString &name)
{
    Resources resource = Resources::Find(name, DAT_00AF046C);
    unsigned int i = 0;
    if (resource.resource == 0)
        return false;
    {
        Gff4::ImageView img;
        int size = resource.Size();
        img = Gff4::ImageView(resource.Data(), size);
        Gff4::StructReader root;
        img.GetRootStructReader(&root);
        Gff4::Field *listField = root.GetTemplateView().FindFieldById(Gff4::FieldId::DepFileList);
        Gff4::ListReader list = Gff4::ReadListField(root, listField);
        unsigned int count = Gff4::ListCount(list);
        _ReadWriteBarrier();
        if (count > 0)
        {
            const wchar_t *defaultKey = 0;
            do
            {
                Gff4::StructReader elem = list.GetStructElement(i);
                Gff4::Field *keyField = elem.GetTemplateView().FindFieldById(Gff4::FieldId::DepResRef);
                const wchar_t *key = elem.ReadStringPtr(keyField, &defaultKey);
                Gff4::Field *dependenciesField = elem.GetTemplateView().FindFieldById(Gff4::FieldId::DepDependencyList);
                Gff4::StructReader::ListPointer pair;
                elem.MakeListReader(&pair, dependenciesField);
                DependencyEntry &entry = dependencies[key];
                ++i;
                entry.data = pair.data;
                entry.offset = pair.offset;
            } while (i < count);
        }
        resources.push_back(resource);
    }
    return false;
}
