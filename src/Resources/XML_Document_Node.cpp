#include <new>
#include "XML_Document_Node.h"

extern wchar_t DAT_00AF029C[];

void _invalid_parameter_noinfo();

void __cdecl _invalid_parameter_noinfo();

struct AttrNode
{
    AttrNode *next;
    AttrNode *prev;
    ECBase::ECString name;
    ECBase::ECString value;
};

struct AttrListBase
{
    int unk0;
    AttrNode *head;
};

__forceinline AttrNode *FirstNode(AttrListBase *container)
{
    AttrNode *head;
    memcpy(&head, &container->head, sizeof(AttrNode *));
    return head->next;
}

struct AttrList
{
    int unk0;
    AttrListBase base;
    unsigned size;
};

struct AttrIterator
{
    AttrListBase *container;
    AttrNode *node;

    __forceinline ECBase::ECString &name()
    {
        if (!container)
            _invalid_parameter_noinfo();
        if (node == container->head)
            _invalid_parameter_noinfo();
        return node->name;
    }

    __forceinline ECBase::ECString &value()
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

    __forceinline bool operator!=(const AttrIterator &other)
    {
        if (container != other.container)
            _invalid_parameter_noinfo();
        return node != other.node;
    }
};

#include <stddef.h>
namespace
{
typedef XML_Document_Node StdLayoutClass0;
typedef char StdOffset0_XML_Document_Node_data[offsetof(StdLayoutClass0, XML_Document_Node_data) == 0x10 ? 1 : -1];
typedef char StdOffset0_attributes[offsetof(StdLayoutClass0, attributes) == 0x2C ? 1 : -1];
typedef char StdOffset0_children[offsetof(StdLayoutClass0, children) == 0x3C ? 1 : -1];
typedef char StdOffset0_text[offsetof(StdLayoutClass0, text) == 0x4C ? 1 : -1];
} // namespace

// From src/Resources/0x00596940_XML_Document_Node_GetName.cpp
// FUNCTION: 0x00596940
ECBase::ECString XML_Document_Node::GetName()
{
    return XML_Document_Node_data;
}

// From src/Resources/0x00596960_XML_Document_Node_GetText.cpp
// FUNCTION: 0x00596960
ECBase::ECString XML_Document_Node::GetText()
{
    return text;
}

// The exe has the pool string's (pointer, count) constructor out of line
// (0x004C2540).
template <>
std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::basic_string(
    const wchar_t *text, ECBase::PoolString::size_type count);

// From src/Resources/0x005B4F70_XML_Document_Node_AppendText.cpp
// The original appends the separator through an inline helper taking const
// ECString&: the literal becomes an implicit-conversion temporary there (the
// exe re-takes its address) and goes through append(const ECString&).
static __forceinline void AppendSpace(ECBase::ECString &t, const ECBase::ECString &sp)
{
    t.append(sp);
}

// FUNCTION: 0x005B4F70
void XML_Document_Node::AppendText(const wchar_t *src, unsigned int len)
{
    ECBase::ECString b = ECBase::ECString(src, len).Trim(DAT_00AF029C);
    if (b.length() > 0)
    {
        if (text.length() != 0)
            AppendSpace(text, L" ");
        text.append(b);
    }
}

// From src/Resources/0x005B5270_XML_Document_Node_GetAttribute.cpp
// FUNCTION: 0x005B5270
ECBase::ECString &XML_Document_Node::GetAttribute(const ECBase::ECString &name, ECBase::ECString &defaultValue)
{
    for (std::vector<std::pair<ECBase::ECString, ECBase::ECString> >::iterator it = attributes.begin();
         it != attributes.end(); ++it)
    {
        if ((it->first) == name)
            return it->second;
    }
    return defaultValue;
}

// From src/Resources/0x005B52F0_XML_Document_Node_HasDescendant.cpp
// FUNCTION: 0x005B52F0
bool XML_Document_Node::HasDescendant(const void *name)
{
    for (std::vector<XML_Document_Node *>::iterator it = children.begin(); it != children.end(); ++it)
    {
        bool eq = (*it)->GetName().EqualsNoCase((ECBase::ECString *)name);
        if (eq)
            return true;
        if ((*it)->HasDescendant(name))
            return true;
    }
    return false;
}

// From src/Resources/0x005B5430_XML_Document_Node_XML_Document_Node.cpp
// FUNCTION: 0x005B5430
XML_Document_Node::~XML_Document_Node()
{
    for (std::vector<XML_Document_Node *>::iterator it = children.begin(); it != children.end(); ++it)
        delete *it;
}

// From src/Resources/0x005B59E0_XML_Document_Node_XML_Document_Node.cpp
// FUNCTION: 0x005B59E0
XML_Document_Node::XML_Document_Node()
{
}

// From src/Resources/0x005B5B10_XML_Document_Node_AddAttribute.cpp
// FUNCTION: 0x005B5B10
void XML_Document_Node::AddAttribute(const void *name, const void *value)
{
    ((std::vector<std::pair<ECBase::ECString, ECBase::ECString> > &)attributes)
        .push_back(std::pair<ECBase::ECString, ECBase::ECString>(*(const ECBase::ECString *)name,
                                                                 *(const ECBase::ECString *)value));
}

// From src/Resources/0x005B5B80_XML_Document_Node_ReadAttributes.cpp
// FUNCTION: 0x005B5B80
void XML_Document_Node::ReadAttributes(void *attributeList)
{
    AttrList *list = static_cast<AttrList *>(attributeList);
    if (list->size)
    {
        AttrListBase &container = list->base;
        AttrIterator it = {&list->base, FirstNode(&container)};
        do
        {
            struct Arguments
            {
                ECBase::ECString *value;
                ECBase::ECString *name;
            };
            Arguments args = {&it.value(), &it.name()};
            AddAttribute(args.name, args.value);
            it.advance();
            AttrIterator end = {&container, it.container->head};
            if (!(it != end))
                break;
        } while (true);
    }
}

// From src/Resources/0x005B5BF0_XML_Document_Node_StartChildElement.cpp
// FUNCTION: 0x005B5BF0
void *XML_Document_Node::StartChildElement(wchar_t *name, void *attributeList)
{
    XML_Document_Node *child = new XML_Document_Node();
    {
        child->XML_Document_Node_data = name;
    }
    name = (wchar_t *)child;
    if (child != 0)
    {
        children.push_back((XML_Document_Node *&)name);
    }
    child->ReadAttributes(attributeList);
    return child;
}
