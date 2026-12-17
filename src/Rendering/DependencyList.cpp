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

extern const unsigned int kReadPriorityHigh;

// FUNCTION: 0x005ABAF0 ECBase::ECHashMap<wchar_t const *, DependencyEntry>::FindCursor

// FUNCTION: 0x005ABB60
DependencyEntry GraphicsStructures::DependencyList::FindNoCase(const ECBase::ECString &key)
{
    DependencyMap::Cursor result = dependencies.FindCursor(key.ToLowerAscii().c_str());
    if (result.second)
        return result.first->second;
    return DependencyEntry();
}

// FUNCTION: 0x005AC3D0
bool GraphicsStructures::DependencyList::Load(const ECBase::ECString &name)
{
    Resources resource = Resources::Find(name, kReadPriorityHigh);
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
        const unsigned int count = Gff4::ListCount(list);
        for (unsigned int i = 0; i < count; ++i)
        {
            const wchar_t *defaultKey = 0;
            Gff4::StructReader elem = list.GetStructElement(i);
            Gff4::Field *keyField = elem.GetTemplateView().FindFieldById(Gff4::FieldId::DepResRef);
            const wchar_t *key = elem.ReadStringPtr(keyField, &defaultKey);
            Gff4::Field *dependenciesField = elem.GetTemplateView().FindFieldById(Gff4::FieldId::DepDependencyList);
            Gff4::StructReader::ListPointer pair;
            elem.MakeListReader(&pair, dependenciesField);
            DependencyEntry &entry = dependencies[key];
            entry.data = pair.data;
            entry.offset = pair.offset;
        }
        resources.push_back(resource);
    }
    return false;
}
