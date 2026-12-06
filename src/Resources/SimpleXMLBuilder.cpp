#include "PCH/ResourcesPCH.h"

#include "XMLParser2/SimpleXMLBuilderHelper.h"
#include "ECFileAccess/FileAccess.h"
#include "XMLParser2/SimpleXMLBuilder.h"

// Called out of line in the exe (dev/compiler_tips.md, "Template members called out of line").
template __declspec(noinline) bool std::vector<ECBase::ECString>::empty() const;

extern const unsigned int DAT_00AF046C;
extern const unsigned int DAT_00AF0458;
extern const unsigned int DAT_00AF0444;

namespace XMLParser2
{
IXMLParser *__cdecl CreateXMLParser(void *buffer, unsigned int length);
void __cdecl DestroyXMLParser(IXMLParser *parser); // 0x00851640
} // namespace XMLParser2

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
XMLParser2::SimpleXMLBuilderHelper::SimpleXMLBuilderHelper(void *name, bool fromResources) : xmlFileBuffer(0)
{
    xmlParser = 0;
    if (fromResources == true)
    {
        xmlResource = Resources::Find(*(ECBase::ECString *)name, DAT_00AF046C);
        if (xmlResource.ptr != 0)
        {
            xmlParser = XMLParser2::CreateXMLParser(xmlResource.Data(), xmlResource.Size());
        }
    }
    else
    {
        ECFileAccess::FileAccess f(*reinterpret_cast<ECBase::ECString *>(name), DAT_00AF0444, DAT_00AF0458, 2);
        if (f.handle != (void *)-1)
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

// Defined in other translation units (e.g., src/Resources/DirectorySource.cpp).
template <> ECBase::ECDynArray<ECBase::ECString>::~ECDynArray();

// FUNCTION: 0x008521D0
XMLParser2::SimpleXMLBuilder::~SimpleXMLBuilder()
{
    XMLParser2::DestroyXMLParser(xmlParser);
    void *p = xmlFileBuffer;
    ::operator delete(p);
}

// FUNCTION: 0x00852280
void XMLParser2::SimpleXMLBuilder::EndElement(unsigned short *name)
{
    XMLBuilderBase::EndElement(name);
    if (!stack.empty())
    {
        if (stack.Back() == reinterpret_cast<const wchar_t *>(name))
        {
            stack.pop_back();
        }
    }
}

// FUNCTION: 0x008522E0
XMLParser2::SimpleXMLBuilder::SimpleXMLBuilder(void *arg1, bool arg2, void *arg3)
    : SimpleXMLBuilderHelper(arg1, arg2), XMLBuilderBase(xmlParser), text(*static_cast<ECBase::ECString *>(arg1)),
      stack(0)
{
}

// FUNCTION: 0x00852370
void XMLParser2::SimpleXMLBuilder::StartElement(unsigned short *name, unsigned short **attributes)
{
    stack.push_back(reinterpret_cast<const wchar_t *>(name));
    XMLBuilderBase::StartElement(name, attributes);
}
