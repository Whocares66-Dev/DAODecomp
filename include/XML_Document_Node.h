#pragma once
#define wstring wstring_real
#include <vector>
#include <utility>
#undef wstring
#include <string.h>
#include "XMLParser3000/XMLNodeBuilder.h"
namespace std {
class wstring {
public:
 int raw[5]; unsigned length; int pad;
 wstring(); wstring(const wchar_t*); wstring(const wchar_t*, unsigned); wstring(const wstring&); ~wstring();
 wstring& append(const wstring&); void operator=(const wstring&);
};
}
namespace ECBase {
class ECString : public std::wstring {
 char marker[0];
public:
 ECString Trim(const wchar_t*);
 bool operator==(const ECString&);
 bool EqualsNoCase(ECString*);
};
}
class XML_Document_Node : public XMLParser3000::XMLNodeBuilder {
public:
 XML_Document_Node();
 virtual ~XML_Document_Node();
 virtual void ReadAttributes(void*);
 virtual void* StartChildElement(const wchar_t*, void*);
 virtual bool EndChildElement(const wchar_t*, void*, bool*);
 virtual void AppendText(void*, int);
 void AppendText(const wchar_t*, unsigned int);
 void* StartChildElement(wchar_t*, void*);
 void* GetName(void*);
 ECBase::ECString GetName();
 void* GetText(void*);
 ECBase::ECString& GetAttribute(const ECBase::ECString&, ECBase::ECString&);
 bool HasDescendant(const void*);
 void AddAttribute(const void*, const void*);
 std::wstring XML_Document_Node_data;
 std::vector<std::pair<std::wstring, std::wstring> > attributes;
 std::vector<XML_Document_Node*> children;
 std::wstring text;
};


