#pragma once
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring { int pad[7]; public: wstring(); wstring(const wchar_t*); ~wstring(); wstring& operator=(const wstring&); };
template<class T> struct vector;
template<class T> struct _Vector_iterator {
 const vector<T>* _Mycont; T* _Myptr;
 _Vector_iterator(T* p,const vector<T>* v) { if (!(v != 0 && v->_Myfirst <= p && p <= v->_Mylast)) _invalid_parameter_noinfo(); _Mycont=v; _Myptr=p; }
 T& operator*() const { if (!_Mycont) _invalid_parameter_noinfo(); if (!(_Myptr < _Mycont->_Mylast)) _invalid_parameter_noinfo(); return *_Myptr; }
};
template<class T> struct vector {
 int unk0; T* _Myfirst; T* _Mylast; T* _Myend; static T s_default;
 vector(unsigned); void _Tidy() throw(); ~vector() { _Tidy(); }
 unsigned size() const { return _Myfirst == 0 ? 0 : _Mylast - _Myfirst; }
 bool empty() const { return size() == 0; }
 __forceinline T* data() { if (!empty()) return &*begin(); return 0; }
 _Vector_iterator<T> begin() { return _Vector_iterator<T>(_Myfirst,this); }
 __forceinline T& checked(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return _Myfirst[i]; }
 __forceinline T& operator[](unsigned i) { if (i < size()) return checked(i); return s_default; }
 void push_back(const T&);
};
}
namespace ECBase { class ECString { int pad[1]; public: bool operator!=(const ECString&); }; }
namespace Graphics { class MaterialObjectInstance { public:
 virtual ~MaterialObjectInstance();
 float* GetFloatParameter(void*); float* GetVector4Parameter(void*); void* GetTextureParameter(void*);
 void SetFloatParameter(void*,float*,bool); void SetParameter(void*,float*,int); void SetTextureParameterFromHandle(void*,void*);
}; }
namespace Renderer {
class FrameBufferInstruction { public: virtual ~FrameBufferInstruction(); virtual void Execute(); virtual void Refresh(); bool unk4; };
class FrameBufferFilter { public:
 virtual ~FrameBufferFilter();
 float* GetFloatParameter(void*); float* GetVector4Parameter(void*); void* GetTextureParameter(void*);
 float* SetFloatParameter(void*,float); float* SetVector4Parameter(void*,float*); void* SetTextureParameter(void*,void*);
 void* FindSemantic(wchar_t*); void Refresh(); void Execute(); FrameBufferFilter(std::wstring*,ECBase::ECString*); void AddInstruction(void*);
 union { bool enabled4; bool enabled; }; bool enabled5; char pad6[2]; std::wstring name8;
 std::vector<FrameBufferInstruction*> instructions;
 union { Graphics::MaterialObjectInstance* material34; Graphics::MaterialObjectInstance* material; };
}; }
