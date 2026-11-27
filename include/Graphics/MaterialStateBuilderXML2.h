#pragma once
#include <stddef.h>
#include <stdlib.h>
#include <wchar.h>
#include <vector>
#include "ECBase/ECString.h"
#include "Graphics/MaterialBuilderTemp.h"
#include "Multithreading/SynchSafePointer.h"
#include "XMLParser2/ExpatApi.h"
#include "XMLParser2/IBuilder.h"
#include "XMLParser2/IXMLParser.h"
#include "XMLParser2/XMLBuilderBase.h"

// Out-of-line PoolString / vector<PoolString> COMDATs called by
// MaterialStateBuilderXML2.
template <>
std::basic_string<wchar_t, std::char_traits<wchar_t>,
                  ECMemory::StringAllocator<wchar_t> > &
std::basic_string<
    wchar_t, std::char_traits<wchar_t>,
    ECMemory::StringAllocator<wchar_t> >::assign(const wchar_t *,
                                                 ECBase::PoolString::size_type);
template <> ECBase::PoolString &std::vector<ECBase::PoolString>::back();
template <> void std::vector<ECBase::PoolString>::_Tidy() throw();
template <> void std::vector<ECBase::PoolString>::pop_back();
template <>
void std::vector<ECBase::PoolString>::push_back(const ECBase::PoolString &);
template <> bool std::vector<ECBase::PoolString>::empty() const;

namespace String {
int __cdecl EqualsNoCase(const ECBase::PoolString *,
                         const ECBase::PoolString &); // 0x00851E00
int __cdecl EqualsNoCase(const ECBase::PoolString *,
                         const ECBase::PoolString *); // 0x00851E00
} // namespace String

namespace Graphics {
class MaterialState;

class MaterialStateBuilderXML2 : public XMLParser2::IBuilder {
public:
  virtual ~MaterialStateBuilderXML2(); // 0x0050E440
  virtual void StartElement(unsigned short *name,
                            unsigned short **attrs); // 0x0050EE50
  virtual void EndElement(unsigned short *name);     // 0x0050E4F0
  virtual void CharacterData(const wchar_t *text, int count) {}
  virtual void ReadAttributes(unsigned short **attrs); // 0x0050DDE0
  virtual Multithreading::SynchSafePointer<MaterialBuilderTemp>
  TakeResult();                                         // 0x0050EFB0
  MaterialStateBuilderXML2(void *parser, void *device); // 0x0050ED30

  Multithreading::SynchSafePointer<MaterialBuilderTemp> synch; // +0x04
  std::vector<ECBase::PoolString> lists;                       // +0x0C
  unsigned char flag1C;                                        // +0x1C
  void *deviceHandle;                                          // +0x20
  ECBase::ECString s24;                                        // +0x24
  ECBase::ECString s40;                                        // +0x40
  ECBase::ECString s5c;                                        // +0x5C
  ECBase::ECString s78;                                        // +0x78
  ECBase::ECString s94;                                        // +0x94
  int unkB0;                                                   // +0xB0
  void *xmlParser;                                             // +0xB4
  unsigned char unkB8;                                         // +0xB8
};
} // namespace Graphics

typedef char MaterialStateBuilderXML2_off_synch
    [offsetof(Graphics::MaterialStateBuilderXML2, synch) == 0x04 ? 1 : -1];
typedef char MaterialStateBuilderXML2_off_lists
    [offsetof(Graphics::MaterialStateBuilderXML2, lists) == 0x0C ? 1 : -1];
typedef char MaterialStateBuilderXML2_off_flag1C
    [offsetof(Graphics::MaterialStateBuilderXML2, flag1C) == 0x1C ? 1 : -1];
typedef char MaterialStateBuilderXML2_off_device
    [offsetof(Graphics::MaterialStateBuilderXML2, deviceHandle) == 0x20 ? 1
                                                                        : -1];
typedef char MaterialStateBuilderXML2_off_s24
    [offsetof(Graphics::MaterialStateBuilderXML2, s24) == 0x24 ? 1 : -1];
typedef char MaterialStateBuilderXML2_off_s94
    [offsetof(Graphics::MaterialStateBuilderXML2, s94) == 0x94 ? 1 : -1];
typedef char MaterialStateBuilderXML2_off_unkB0
    [offsetof(Graphics::MaterialStateBuilderXML2, unkB0) == 0xB0 ? 1 : -1];
typedef char MaterialStateBuilderXML2_off_xmlParser
    [offsetof(Graphics::MaterialStateBuilderXML2, xmlParser) == 0xB4 ? 1 : -1];
typedef char MaterialStateBuilderXML2_off_unkB8
    [offsetof(Graphics::MaterialStateBuilderXML2, unkB8) == 0xB8 ? 1 : -1];
typedef char MaterialStateBuilderXML2_size
    [sizeof(Graphics::MaterialStateBuilderXML2) == 0xBC ? 1 : -1];
