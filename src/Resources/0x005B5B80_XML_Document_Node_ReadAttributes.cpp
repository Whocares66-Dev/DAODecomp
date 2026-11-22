#include <string.h>
#include "XMLParser3000/XMLNodeBuilder.h"

namespace std {
struct wstring {
    int pad[7];
};
}

void __cdecl _invalid_parameter_noinfo();

struct AttrNode {
    AttrNode* next;
    AttrNode* prev;
    std::wstring name;
    std::wstring value;
};

struct AttrListBase {
    int unk0;
    AttrNode* head;
};

__forceinline AttrNode* FirstNode(AttrListBase* container)
{
    AttrNode* head;
    memcpy(&head, &container->head, sizeof(head));
    return head->next;
}

struct AttrList {
    int unk0;
    AttrListBase base;
    unsigned size;
};

struct AttrIterator {
    AttrListBase* container;
    AttrNode* node;

    __forceinline std::wstring& name()
    {
        if (!container)
            _invalid_parameter_noinfo();
        if (node == container->head)
            _invalid_parameter_noinfo();
        return node->name;
    }

    __forceinline std::wstring& value()
    {
        if (!container)
            _invalid_parameter_noinfo();
        if (node == container->head)
            _invalid_parameter_noinfo();
        return node->value;
    }

    __forceinline void advance()
    {
        if (node == container->head)
            _invalid_parameter_noinfo();
        node = node->next;
    }

    __forceinline bool operator!=(const AttrIterator& other)
    {
        if (container != other.container)
            _invalid_parameter_noinfo();
        return node != other.node;
    }
};

class XML_Document_Node : public XMLParser3000::XMLNodeBuilder {
public:
    void AddAttribute(const void* name, const void* value);
    virtual void ReadAttributes(void* attributeList);
};

// FUNCTION: 0x005B5B80
void XML_Document_Node::ReadAttributes(void* attributeList)
{
    AttrList* list = static_cast<AttrList*>(attributeList);
    if (list->size) {
        AttrListBase& container = list->base;
        AttrIterator it = { &list->base, FirstNode(&container) };
        do {
            struct Arguments {
                std::wstring* value;
                std::wstring* name;
            };
            Arguments args = { &it.value(), &it.name() };
            AddAttribute(args.name, args.value);
            it.advance();
            AttrIterator end = { &container, it.container->head };
            if (!(it != end))
                break;
        } while (true);
    }
}
