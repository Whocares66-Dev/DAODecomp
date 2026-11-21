#include "XMLParser2/IBuilder.h"
#include <wchar.h>
namespace std { template<class T> class list { public: void push_back(const void*); private: char pad[8]; }; }
namespace Graphics { unsigned __int64 ParseMaterialCategory(unsigned short*); }
namespace Renderer {
void* CreateAffinityDirective(int, const void*);
class SQProgramBuilderXML2 : public XMLParser2::IBuilder { public: void* MakeAffinityDirective(int, unsigned short*); int ParseNodeFlagName(unsigned short*); char pad0[0x10]; std::list<int> items; char pad1[0x24-0x14-8]; char name[0x1c]; int unk40; };
}
// FUNCTION: 0x00472E00
void* Renderer::SQProgramBuilderXML2::MakeAffinityDirective(int kind, unsigned short* text)
{
 int type = kind;
 void* result = 0;
 switch (kind) {
 case 1: {
  unsigned __int64 cat = Graphics::ParseMaterialCategory(text);
  if (!cat) { text = (unsigned short*)3; items.push_back(&text); unk40 = 4; return 0; } else { result = CreateAffinityDirective(type, &cat); }
  break;
 }
 case 3: case 4: return CreateAffinityDirective(kind, text);
 case 2: {
  int flag = ParseNodeFlagName(text);
  if (!flag) { text = (unsigned short*)3; items.push_back(&text); unk40 = 4; return 0; } else { result = CreateAffinityDirective(type, &flag); }
  break; }
 case 7:
  text = (unsigned short*)_wtoi((wchar_t*)text);
  return CreateAffinityDirective(type, &text);
 case 8:
  text = (unsigned short*)_wtoi((wchar_t*)text);
  return CreateAffinityDirective(type, &text);
 case 9:
  *(bool*)&text = _wcsicmp((wchar_t*)text, L"true") == 0;
  result = CreateAffinityDirective(type, &text);
 }
 return result;
}



