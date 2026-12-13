#include "PCH/ResourcesPCH.h"
#include "XML_Document_Node.h"
#include "ECBase/ECString.h"
#include "Online/NameValueMap.h"

// FUNCTION: 0x005B4DF0 std::vector<std::pair<ECBase::ECString,ECBase::ECString> >::size
// FUNCTION: 0x005B4E20 std::pair<ECBase::ECString,ECBase::ECString>::pair
// FUNCTION: 0x005B4E80 std::_Copy_backward_opt<std::pair<ECBase::ECString,ECBase::ECString> *,std::pair<ECBase::ECString,ECBase::ECString> *,std::forward_iterator_tag>
// FUNCTION: 0x005B4EC0 std::_Fill<std::pair<ECBase::ECString,ECBase::ECString> *,std::pair<ECBase::ECString,ECBase::ECString> >
// FUNCTION: 0x005B4F00 std::_Copy_backward_opt<std::pair<ECBase::ECString,ECBase::ECString> *,std::pair<ECBase::ECString,ECBase::ECString> *>

// From src/Resources/0x005B4F70_XML_Document_Node_AppendText.cpp
// The original appends the separator through an inline helper taking const
// ECString&: the literal becomes an implicit-conversion temporary there (the
// exe re-takes its address) and goes through append(const ECString&).
static inline void AppendSpace(ECBase::ECString &t, const ECBase::ECString &sp)
{
    t.append(sp);
}

// FUNCTION: 0x005B4F70
void XML_Document_Node::AppendText(const wchar_t *src, int len)
{
    ECBase::ECString b = ECBase::ECString(src, static_cast<unsigned int>(len)).Trim(L" \t\n");
    if (b.length() > 0)
    {
        if (text.length() != 0)
            AppendSpace(text, L" ");
        text.append(b);
    }
}

// FUNCTION: 0x005B5060 std::_Uninit_copy<std::pair<ECBase::ECString,ECBase::ECString> *,std::pair<ECBase::ECString,ECBase::ECString> *,std::allocator<std::pair<ECBase::ECString,ECBase::ECString> > >
// FUNCTION: 0x005B5110 stdext::_Unchecked_move_backward<std::pair<ECBase::ECString,ECBase::ECString> *,std::pair<ECBase::ECString,ECBase::ECString> *>
// FUNCTION: 0x005B5140 std::_Uninit_fill_n<std::pair<ECBase::ECString,ECBase::ECString> *,unsigned int,std::pair<ECBase::ECString,ECBase::ECString>,std::allocator<std::pair<ECBase::ECString,ECBase::ECString> > >
// FUNCTION: 0x005B5200 std::_Destroy_range<std::pair<ECBase::ECString,ECBase::ECString>,std::allocator<std::pair<ECBase::ECString,ECBase::ECString> > >

// From src/Resources/0x005B5270_XML_Document_Node_GetAttribute.cpp
template <class String> String &XML_Document_Node::GetAttribute(const ECBase::ECString &name, String &defaultValue)
{
    for (std::vector<std::pair<ECBase::ECString, ECBase::ECString> >::iterator it = attributes.begin();
         it != attributes.end(); ++it)
    {
        if (it->first == name)
            return it->second;
    }
    return defaultValue;
}

// FUNCTION: 0x005B5270 XML_Document_Node::GetAttribute
template ECBase::ECString &XML_Document_Node::GetAttribute(const ECBase::ECString &, ECBase::ECString &);
template const ECBase::ECString &XML_Document_Node::GetAttribute(const ECBase::ECString &, const ECBase::ECString &);

// From src/Resources/0x005B52F0_XML_Document_Node_HasDescendant.cpp
// FUNCTION: 0x005B52F0
bool XML_Document_Node::HasDescendant(const ECBase::ECString *name)
{
    for (std::vector<XML_Document_Node *>::iterator it = children.begin(); it != children.end(); ++it)
    {
        if ((*it)->GetName().EqualsNoCase(*name))
            return true;
        if ((*it)->HasDescendant(name))
            return true;
    }
    return false;
}

// FUNCTION: 0x005B53D0 std::vector<std::pair<ECBase::ECString,ECBase::ECString> >::_Ufill
// FUNCTION: 0x005B5410 std::vector<std::pair<ECBase::ECString,ECBase::ECString> >::_Destroy

// From src/Resources/0x005B5430_XML_Document_Node_XML_Document_Node.cpp
// FUNCTION: 0x005B5430
XML_Document_Node::~XML_Document_Node()
{
    for (std::vector<XML_Document_Node *>::iterator it = children.begin(); it != children.end(); ++it)
        delete *it;
}

// FUNCTION: 0x005B5550 std::vector<std::pair<ECBase::ECString,ECBase::ECString> >::_Buy
// FUNCTION: 0x005B55B0 std::vector<std::pair<ECBase::ECString,ECBase::ECString> >::_Insert_n
// FUNCTION: 0x005B5900 XML_Document_Node::`scalar deleting destructor'
// FUNCTION: 0x005B5920 std::vector<std::pair<ECBase::ECString,ECBase::ECString> >::insert

// From src/Resources/0x005B59E0_XML_Document_Node_XML_Document_Node.cpp
// FUNCTION: 0x005B59E0
XML_Document_Node::XML_Document_Node()
{
}

// FUNCTION: 0x005B5A60 std::vector<std::pair<ECBase::ECString,ECBase::ECString> >::push_back

// From src/Resources/0x005B5B10_XML_Document_Node_AddAttribute.cpp
// FUNCTION: 0x005B5B10
void XML_Document_Node::AddAttribute(const ECBase::ECString *name, const ECBase::ECString *value)
{
    attributes.push_back(std::pair<ECBase::ECString, ECBase::ECString>(*name, *value));
}

// From src/Resources/0x005B5B80_XML_Document_Node_ReadAttributes.cpp
// FUNCTION: 0x005B5B80
void XML_Document_Node::ReadAttributes(Online::NameValueMap *attributeList)
{
    Online::NameValueMap::Cursor cursor = attributeList->First();
    while (cursor.second)
    {
        AddAttribute(&attributeList->GetKey(cursor), &attributeList->GetValue(cursor));
        attributeList->Next(cursor);
    }
}

// From src/Resources/0x005B5BF0_XML_Document_Node_StartChildElement.cpp
// FUNCTION: 0x005B5BF0
XMLParser3000::XMLNodeBuilder *XML_Document_Node::StartChildElement(const wchar_t *name,
                                                                    Online::NameValueMap *attributeList)
{
    XML_Document_Node *child = new XML_Document_Node();
    child->XML_Document_Node_data = name;
    XML_Document_Node *const entry = child;
    if (child)
        children.push_back(entry);
    child->ReadAttributes(attributeList);
    return child;
}

bool XML_Document_Node::EndChildElement(const wchar_t *, XMLParser3000::XMLNodeBuilder *, bool *handled)
{
    *handled = false;
    return true;
}
