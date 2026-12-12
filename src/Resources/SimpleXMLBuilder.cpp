#include "PCH/ResourcesPCH.h"

#include "XMLParser2/SimpleXMLBuilderHelper.h"
#include "ECFileAccess/FileAccess.h"
#include "XMLParser2/SimpleXMLBuilder.h"
#include <new>
#include <vector>

// Called out of line in the exe (dev/compiler_tips.md, "Template members called out of line").
extern template bool std::vector<ECBase::ECString>::empty() const;
extern template ECBase::ECDynArray<ECBase::ECString>::~ECDynArray();

extern const unsigned int DAT_00AF046C;
extern const unsigned int DAT_00AF0458;
extern const unsigned int DAT_00AF0444;

// FUNCTION: 0x00852030
XMLParser2::SimpleXMLBuilderHelper::~SimpleXMLBuilderHelper()
{
    void *p = xmlFileBuffer;
    if (p)
    {
        ::operator delete(p);
        xmlFileBuffer = 0;
    }
}

// FUNCTION: 0x00852060
bool XMLParser2::SimpleXMLBuilder::Parse()
{
    if (xmlParser != 0)
    {
        if (xmlParser->Parse())
        {
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00852080
XMLParser2::SimpleXMLBuilderHelper::SimpleXMLBuilderHelper(const ECBase::ECString &name, bool fromResources)
    : xmlFileBuffer(0)
{
    xmlParser = 0;
    if (fromResources == true)
    {
        xmlResource = Resources::Find(name, DAT_00AF046C);
        if (xmlResource.resource != 0)
        {
            xmlParser = XMLParser2::CreateXMLParser(xmlResource.Data(), xmlResource.Size());
        }
    }
    else
    {
        ECFileAccess::FileAccess f(name, DAT_00AF0444, DAT_00AF0458, 2);
        if (f.handle != INVALID_HANDLE_VALUE)
        {
            unsigned int sz = f.Size();
            xmlFileBuffer = ::operator new(sz);
            f.Read(xmlFileBuffer, 1, sz);
            if (xmlFileBuffer != 0 && sz > 0)
            {
                xmlParser = XMLParser2::CreateXMLParser(xmlFileBuffer, sz);
            }
        }
    }
}

// FUNCTION: 0x008521B0 XMLParser2::SimpleXMLBuilderHelper::`scalar deleting destructor'

// FUNCTION: 0x008521D0
XMLParser2::SimpleXMLBuilder::~SimpleXMLBuilder()
{
    XMLParser2::DestroyXMLParser(xmlParser);
    void *p = xmlFileBuffer;
    ::operator delete(p);
}

// FUNCTION: 0x00852270 [thunk]:XMLParser2::SimpleXMLBuilder::`vector deleting destructor'

// FUNCTION: 0x00852280
void XMLParser2::SimpleXMLBuilder::EndElement(const wchar_t *name)
{
    XMLBuilderBase::EndElement(name);
    if (!stack.empty())
    {
        if (stack.Back() == name)
        {
            stack.pop_back();
        }
    }
}

// FUNCTION: 0x008522C0 XMLParser2::SimpleXMLBuilder::`scalar deleting destructor'

// FUNCTION: 0x008522E0
XMLParser2::SimpleXMLBuilder::SimpleXMLBuilder(const ECBase::ECString &name, bool fromResources, void *arg3)
    : SimpleXMLBuilderHelper(name, fromResources), XMLBuilderBase(xmlParser), text(name), stack(0)
{
}

// FUNCTION: 0x00852370
void XMLParser2::SimpleXMLBuilder::StartElement(const wchar_t *name, const wchar_t **attributes)
{
    stack.push_back(name);
    XMLBuilderBase::StartElement(name, attributes);
}
