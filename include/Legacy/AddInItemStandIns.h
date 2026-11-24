// Transitional (cluster AD, 2026-11-24): master's old AddInItem.h with its private std::wstring/vector/ECString views,
// kept only for the units that cannot move to the real include/AddInItem.h yet. Their blocker is ECString.h's constructor
// shape (dev/2026-11-24-cluster-AD.md). Delete this file when its last includer moves.
#pragma once
#include <string.h>
#include <stdlib.h>
#include "NXU/TiXmlAttributeSet.h"
namespace std {
struct wstring { int pad; wchar_t buf[8]; unsigned size, cap; wstring(); wstring(const char*); wstring(const wchar_t*); wstring(const wstring&); ~wstring(); wstring& operator=(const wstring&); int find(wchar_t, unsigned); wstring* Assign(const wchar_t*); };
template<class A, class B> struct pair { A first; B second; };
template<class T> struct vector { int pad[3]; vector(unsigned); vector(const vector&); void _Tidy(); ~vector() { _Tidy(); } void push_back(const T&); };
}
namespace ECBase { struct ECString : std::wstring { ECString() {} ECString(const char* s):std::wstring(s) {} ECString(const wchar_t* s):std::wstring(s) {} std::wstring Left(unsigned); std::wstring Trim(const wchar_t*); ECString* Assign(const wchar_t*); static void __cdecl Format(void*, unsigned short*, ...); }; }
namespace Online { class EntitlementInfo { public: std::wstring w00; int unk1c,unk20; std::wstring w24; EntitlementInfo(); ~EntitlementInfo(); }; }
struct PrereqItem : Online::EntitlementInfo {};
struct PRCItem { std::wstring name; int id; };
class TiXmlElement;
class TiXmlNode { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual TiXmlElement* ToElement(); TiXmlNode* FirstChild(const char*); TiXmlElement* FirstChildElement(const char*); void* NextSiblingElement(const char*); };
class TiXmlElement : public TiXmlNode { public: int pad[10]; NXU::TiXmlAttributeSet attributeSet; const char* GetText(); const char* Attribute(const char*); __forceinline NXU::TiXmlAttribute* FirstAttribute() { return attributeSet.First(); } };
class AddInItem { public:
 std::wstring w00,w1c,w38,w54,w70,w8c,wa8,wc4,we0,wfc; std::wstring w118;
 int unk134,unk138,unk13C; unsigned char unk140,unk141; int unk144,unk148;
 std::wstring w14c,w168,w184; int unk1a0; unsigned char unk1a4,unk1a5,unk1a6,unk1a7; bool unk1a8; int unk1ac;
 std::vector<PrereqItem> v1b0; int pad1bc; std::vector<std::pair<std::wstring,int> > v1c0; int pad1cc;
 ~AddInItem(); AddInItem(); AddInItem(const AddInItem&); bool HasFlag(unsigned) const; bool CheckGameVersion(); bool IsComplete(); void* operator=(void*); void ParsePRCItem(NXU::TiXmlAttribute*); void ParsePrereqItem(NXU::TiXmlAttribute*,TiXmlElement*); static wchar_t* s_trimChars; bool ParseOfferFields(void*); void ParseXml(TiXmlElement*);
};
