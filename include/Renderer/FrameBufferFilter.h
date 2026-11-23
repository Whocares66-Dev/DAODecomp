#pragma once
#pragma push_macro("FrameBufferInstruction")
// Consume the legacy constructor hook before MSVC buffers an __if_not_exists block.
#if defined(wstring) && defined(vector)
#undef wstring
#pragma pop_macro("wstring")
#define DAO_FILTER_STRING_PARSE_OPERATIONS
#endif
#if !defined(std) && !defined(vector)
#define DAO_FILTER_VECTOR_COMPAT
#endif
#ifdef int
#define DAO_FILTER_WIDE_STORAGE
#endif
#pragma push_macro("int")
#undef int
#pragma push_macro("ECBase")
#pragma push_macro("Graphics")
#undef ECBase
#undef Graphics
#pragma push_macro("ECString")
#undef ECString
#include "dao_vc8_intrin.h"
#define DAO_EXTERNAL_WSTRING_OPERATIONS
#ifndef DAO_FILTER_WIDE_STORAGE
#define DAO_CONSOLE_WSTRING_OPERATIONS
#else
#define DAO_WSTRING_CONCAT_OPERATIONS
#endif
#if defined(_VECTOR_) && defined(std)
#define DAO_FILTER_STANDARD_NAMESPACE
#pragma push_macro("std")
#undef std
#include <string>
#include <sstream>
#include <memory>
namespace std {
class locale;
template<class E, class T, class A> class FrameBufferFilterBasicString;
template<class F> const F& FrameBufferFilterUseFacet(const locale&);
}
#define basic_string FrameBufferFilterBasicString
#define use_facet FrameBufferFilterUseFacet
#endif
#include "ECBase/ECString.h"
#ifdef DAO_FILTER_STANDARD_NAMESPACE
#undef use_facet
#undef basic_string
#pragma pop_macro("std")
#undef DAO_FILTER_STANDARD_NAMESPACE
#endif
#undef DAO_WSTRING_CONCAT_OPERATIONS
#undef DAO_CONSOLE_WSTRING_OPERATIONS
#undef DAO_EXTERNAL_WSTRING_OPERATIONS
#include "Renderer/FrameBufferInstruction.h"
namespace ECBase {
typedef ECString FrameBufferFilterMaterialName;
__forceinline bool operator!=(ECString& left, const ECString& right) {
    return left.operator!=(&const_cast<ECString&>(right));
}
}
namespace std {
__if_not_exists(wstring) {
class wstring {
    int pad[7];
public:
#ifdef DAO_FILTER_STRING_PARSE_OPERATIONS
    unsigned find(wchar_t, unsigned) const;
    wstring substr(unsigned, unsigned) const;
#endif
    wstring();
    wstring(const wchar_t*);
    ~wstring();
    wstring& operator=(const wstring&);
};
}
}
namespace FrameBufferFilterCanonicalStd = std;
namespace FrameBufferFilterCanonicalECBase = ECBase;
#pragma pop_macro("Graphics")
#pragma pop_macro("ECBase")
#pragma pop_macro("ECString")
#pragma pop_macro("int")
namespace ECBase {
__if_not_exists(ECString) {
    typedef FrameBufferFilterCanonicalECBase::FrameBufferFilterMaterialName ECString;
}
}
namespace std {
using FrameBufferFilterCanonicalStd::wstring;
template<class T> struct FrameBufferFilterVector;
template<class T> struct FrameBufferFilterIterator {
 const FrameBufferFilterVector<T>* _Mycont; T* _Myptr;
 FrameBufferFilterIterator(T* p,const FrameBufferFilterVector<T>* v) { if (!(v != 0 && v->_Myfirst <= p && p <= v->_Mylast)) _invalid_parameter_noinfo(); _Mycont=v; _Myptr=p; }
 T& operator*() const { if (!_Mycont) _invalid_parameter_noinfo(); if (!(_Myptr < _Mycont->_Mylast)) _invalid_parameter_noinfo(); return *_Myptr; }
};
template<class T> struct FrameBufferFilterVector {
 int unk0; T* _Myfirst; T* _Mylast; T* _Myend; static T s_default;
 FrameBufferFilterVector(unsigned); void _Tidy() throw(); ~FrameBufferFilterVector() { _Tidy(); }
 unsigned size() const { return _Myfirst == 0 ? 0 : _Mylast - _Myfirst; }
 bool empty() const { return size() == 0; }
 __forceinline T* data() { if (!empty()) return &*begin(); return 0; }
 FrameBufferFilterIterator<T> begin() { return FrameBufferFilterIterator<T>(_Myfirst,this); }
 __forceinline T& checked(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return _Myfirst[i]; }
 __forceinline T& operator[](unsigned i) { if (i < size()) return checked(i); return s_default; }
 void push_back(const T&);
};
}
namespace Graphics { class MaterialObjectInstance { public:
 virtual ~MaterialObjectInstance();
 float* GetFloatParameter(void*); float* GetVector4Parameter(void*); void* GetTextureParameter(void*);
 void SetFloatParameter(void*,float*,bool); void SetParameter(void*,float*,int); void SetTextureParameterFromHandle(void*,void*);
}; }
namespace Renderer {
// Some includers rename the instruction type to isolate an older base.
__if_exists(FrameBufferInstruction) {
    typedef FrameBufferInstruction FrameBufferFilterInstructionBase;
}
#undef FrameBufferInstruction
#ifdef DAO_FILTER_WIDE_STORAGE
__if_not_exists(FrameBufferInstruction) {
    typedef FrameBufferFilterInstructionBase FrameBufferInstruction;
}
#endif
__if_not_exists(FrameBufferFilterInstructionBase) {
    typedef FrameBufferInstruction FrameBufferFilterInstructionBase;
}
class FrameBufferFilterInstructionAccess : public FrameBufferFilterInstructionBase {
public:
    __forceinline void Execute() { _purecall(); }
};
#undef FrameBufferInstruction
#define FrameBufferInstruction FrameBufferFilterInstructionAccess
#define unk4 enabled


class FrameBufferFilter { public:
 virtual ~FrameBufferFilter();
 float* GetFloatParameter(void*); float* GetVector4Parameter(void*); void* GetTextureParameter(void*);
 float* SetFloatParameter(void*,float); float* SetVector4Parameter(void*,float*); void* SetTextureParameter(void*,void*);
 void* FindSemantic(wchar_t*); void Refresh(); void Execute(); FrameBufferFilter(FrameBufferFilterCanonicalStd::wstring*,FrameBufferFilterCanonicalECBase::FrameBufferFilterMaterialName*); void AddInstruction(void*);
 union { bool enabled4; bool enabled; }; bool enabled5; char pad6[2]; FrameBufferFilterCanonicalStd::wstring name8;
 FrameBufferFilterCanonicalStd::FrameBufferFilterVector<FrameBufferInstruction*> instructions;
 union { Graphics::MaterialObjectInstance* material34; Graphics::MaterialObjectInstance* material; };
}; }

// Keep callers using the reconstructed checked vector operations.
#ifdef DAO_FILTER_VECTOR_COMPAT
#define vector FrameBufferFilterVector
#undef DAO_FILTER_VECTOR_COMPAT
#endif

#undef DAO_FILTER_STRING_PARSE_OPERATIONS

#undef DAO_FILTER_WIDE_STORAGE

#pragma pop_macro("FrameBufferInstruction")
