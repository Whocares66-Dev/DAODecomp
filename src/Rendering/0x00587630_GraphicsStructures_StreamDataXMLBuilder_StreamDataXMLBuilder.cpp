#include "XMLParser3000/XMLNodeBuilder.h"
#include "GraphicsStructures/XMLBuilder.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
class String { public: long WideToLongSigned(); };
namespace std {
class wstring {
public:
 int alloc; wchar_t buf[8]; unsigned len,cap;
 wstring(); wstring(const wchar_t*); wstring(const char*); ~wstring();
 wstring& operator=(const wstring&);
 bool FUN_004C0E80(const wchar_t*);
 __forceinline bool has_text() { return FUN_004C0E80(L""); }
 __forceinline const wchar_t* c_str() const { if(cap>=8) return *(wchar_t* const*)buf; return buf; }
 __forceinline bool empty() const { return len==0; }
};
}
namespace ECBase { class ECString : public std::wstring { public:
 ECString() : std::wstring() {} ECString(const wchar_t* s) : std::wstring(s) {} ECString(const char* s) : std::wstring(s) {}
 using std::wstring::operator=;
 bool operator==(const wchar_t*); bool operator!=(ECString*);
}; }
namespace std {
__forceinline bool operator==(wstring& a,const wchar_t* b) { return ((ECBase::ECString*)&a)->operator==(b); }
__forceinline bool operator!=(wstring& a,const ECBase::ECString& b) { return ((ECBase::ECString*)&a)->operator!=((ECBase::ECString*)&b); }
}
namespace std {
struct _Iterator_base { const void* owner; _Iterator_base() : owner(0) {} };
template<class T> class list {
public:
 template<bool Checked> class _Const_iterator : public _Iterator_base {
 public:
  void* node;
  _Const_iterator() : node(0) {}
  _Const_iterator(void* p, const void* c) : node(p) { if(!c) _invalid_parameter_noinfo(); owner=c; }
  __forceinline bool operator==(const _Const_iterator& b) const { if(owner==0 || owner!=b.owner) _invalid_parameter_noinfo(); return node==b.node; }
  __forceinline bool operator!=(const _Const_iterator& b) const { return !(*this==b); }
 };
 template<bool Checked> class _Iterator : public _Const_iterator<Checked> {
 public:
  _Iterator() {}
  _Iterator(void* p, const void* c) : _Const_iterator<Checked>(p,c) {}
 };
 typedef _Iterator<true> iterator;
 int allocator; void* head; unsigned count;
 __forceinline iterator end() { return iterator(head,this); }
};
}
namespace stdext {
template<class K,class V> class hash_map {
public:
 int unk0; std::list<V> _List;
 typedef typename std::list<V>::iterator iterator;
 V& operator[](const K&);
 iterator lower_bound(const K&);
 __forceinline iterator end() { return _List.end(); }
 __forceinline bool Found(const K& k) {
  iterator e=end(); iterator i=lower_bound(k);
  return i!=e;
 }
 __forceinline bool contains(const K& k) {
  return _List.count!=0 && Found(k);
 }
};
}
namespace GraphicsStructures {
__forceinline const XMLBuilder& InitializeXMLBuilder(XMLBuilder* builder) { builder->unk4=4; return *builder; }
class StreamDataXMLBuilder : public XMLBuilder, public XMLParser3000::XMLNodeBuilder {
public:
 StreamDataXMLBuilder(stdext::hash_map<std::wstring,std::wstring>&);
 virtual ~StreamDataXMLBuilder(); virtual void ReadAttributes(const wchar_t**); virtual void Finish(); virtual void EndElement(const wchar_t*);
 int ParseUsage(const wchar_t*); int ParseDataType(const wchar_t*); int ParsePrimitiveType(const wchar_t*); int ParseIndexFormat(const wchar_t*);
 bool unk18,unk19; char unk1A,unk1B; int unk1C,unk20,unk24,unk28; void* unk2C; int unk30,unk34,unk38,unk3C; void* unk40; int unk44,unk48,unk4C; bool unk50; char unk51,unk52,unk53; int unk54; bool unk58,unk59; char unk5A,unk5B; int unk5C; char unk60;
}; }
// FUNCTION: 0x00587630
GraphicsStructures::StreamDataXMLBuilder::StreamDataXMLBuilder(stdext::hash_map<std::wstring,std::wstring>& attrs)
 : XMLBuilder(InitializeXMLBuilder(this))
{
 unk18=0; unk19=0; unk1C=-1; unk24=0; unk2C=0; unk30=0; unk34=-1; unk38=0; unk3C=0; unk40=0; unk44=0; unk48=0; unk50=0; unk54=1; unk58=0; unk59=0; unk5C=0; unk60=0;
 ECBase::ECString frequency;
 if (attrs[ECBase::ECString(L"Semantic")] == L"Indices") unk18=1;
 else if (attrs[ECBase::ECString(L"Semantic")].has_text()) { unk19=1; int usage=ParseUsage(attrs[ECBase::ECString(L"Semantic")].c_str()); unk1C=usage; }
 if (attrs[ECBase::ECString(L"Type")] != ECBase::ECString("")) unk20=ParseDataType(attrs[ECBase::ECString(L"Type")].c_str());
 if (attrs[ECBase::ECString(L"Looping")] != ECBase::ECString("")) unk50=1;
 if (attrs[ECBase::ECString(L"Instance")] != ECBase::ECString("")) unk58=1;
 unk24=((String*)&attrs[ECBase::ECString(L"ElementCount")])->WideToLongSigned();
 unk38=ParsePrimitiveType(attrs[ECBase::ECString(L"PrimitiveType")].c_str());
 unk30=((String*)&attrs[ECBase::ECString(L"IndexCount")])->WideToLongSigned();
 unk34=ParseIndexFormat(attrs[ECBase::ECString(L"IndexType")].c_str());
 if(attrs.contains(ECBase::ECString(L"Frequency")) && !(frequency=attrs[ECBase::ECString(L"Frequency")]).empty()) unk54=((String*)&frequency)->WideToLongSigned();
}
