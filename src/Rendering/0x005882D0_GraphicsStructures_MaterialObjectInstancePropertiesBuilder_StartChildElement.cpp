#include "XMLParser3000/XMLNodeBuilder.h"
#include <hash_map>

namespace Graphics {
class MaterialObject;

class MaterialObjectBuilderXML2 {
public:
    virtual ~MaterialObjectBuilderXML2();
    virtual void StartElement(const wchar_t* name, const wchar_t** list);
    int pad[7];
};
}

namespace GraphicsStructures {

struct AttrMap {
    typedef stdext::hash_map<std::wstring, std::wstring> Entries;
    Entries entries;
    std::wstring unk28;
    std::wstring unk44;
};

// Flattened inherited layout: the verified base header currently declares a void
// StartChildElement return, but this function returns its builder pointer.
class MaterialObjectInstancePropertiesBuilder {
public:
    virtual ~MaterialObjectInstancePropertiesBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual MaterialObjectInstancePropertiesBuilder* StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(const wchar_t* name, void* child, bool* done);
    virtual void AppendText(void* text, int count);
    virtual void EndElement(const wchar_t* name);
    int pad04[3];
    Graphics::MaterialObject* materialObject;
    int pad14[3];
    Graphics::MaterialObjectBuilderXML2 builder;
};

}

using GraphicsStructures::AttrMap;

struct AttrIterator {
    AttrMap::Entries::const_iterator it;
    bool more;
};

typedef std::list<AttrMap::Entries::value_type> AttrList;
// The hash table keeps its VC8 list at +4. Its sentinel links to the first node.
template<class Node> static __forceinline AttrList::const_iterator First(Node* head, const AttrList* list) {
    // This is the embedded list of the attribute map already read by the caller.
    __assume(list != 0);
    Node* first = *(Node**)head;
    return AttrList::const_iterator(first, list);
}

// FUNCTION: 0x005882D0
GraphicsStructures::MaterialObjectInstancePropertiesBuilder* GraphicsStructures::MaterialObjectInstancePropertiesBuilder::StartChildElement(const wchar_t* name, void* attributeMap)
{
    if (materialObject != 0) {
        AttrMap* map = (AttrMap*)attributeMap;
        const wchar_t** list = new const wchar_t*[map->entries.size() * 2 + 1];
        list[map->entries.size() * 2] = 0;
        AttrIterator state;
        if (!map->entries.empty()) {
            state.it = First(map->entries.end()._Mynode(), (const AttrList*)((const char*)map + 4));
            state.more = true;
            const wchar_t** output = list;
            do {
                output[0] = (state.more ? state.it->first : map->unk28).c_str();
                output[1] = (state.more ? state.it->second : map->unk44).c_str();
                if (state.more) {
                    ++state.it;
                    if (state.it == map->entries.end()) state.more = false;
                }
                output += 2;
            } while (state.more);
        }
        builder.StartElement(name, list);
        delete[] list;
    }
    return this;
}
