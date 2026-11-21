#pragma once
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
struct wstring { int pad[7]; wstring(); wstring(const wchar_t*); ~wstring(); wstring& operator=(const wstring&); };
template<class T> struct vector { int alloc; T* first; T* last; T* end; vector(unsigned); ~vector(); void _Tidy(); __declspec(noalias) void push_back(const T&); void push_back(void*); __forceinline unsigned size() const { if (first == 0) return 0; return (unsigned)(last-first); } __forceinline T& ElementAt(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; } __forceinline T& operator[](unsigned i) { if (first != 0) { if (i < size()) return ElementAt(i); } return s_default; } static T s_default; operator void*() { return this; } };
template<> struct vector<void*> { int pad[4]; vector(unsigned); void _Tidy() throw(); ~vector() throw() { _Tidy(); } };
struct TreeNode { TreeNode* a0; TreeNode* a4; TreeNode* a8; char pad[9]; char isNil; };
struct _Tree { int unk0; TreeNode* head; union { unsigned size; int unk8; }; int unk0C; int unk10; TreeNode* _Buynode(); void* erase(void*,void*,void*,void*,void*); };
}
namespace ECBase { struct ECString { int pad[7]; }; template<class T> struct ECDynArray { int alloc; T* first; T* last; T* end; unsigned size() const { return first == 0 ? 0 : last - first; } __forceinline T& ElementAt(unsigned n) { if (!(n < size())) _invalid_parameter_noinfo(); return *(first + n); } __forceinline T& operator[](unsigned i) { if (first != 0) { if (i < size()) return ElementAt(i); } return s_default; } static T s_default; void RemoveAtSwap(unsigned); }; }
namespace Graphics {
class MaterialBuilderTemp { public: MaterialBuilderTemp(unsigned); virtual ~MaterialBuilderTemp() {} virtual void Build()=0; virtual void ReadAttributes(const wchar_t**)=0; virtual void vf0C(); int unk4; };
class MaterialArtParameter { public: virtual ~MaterialArtParameter() {} bool unk4; unsigned nameId; };
class MaterialParam { public: virtual ~MaterialParam(); unsigned nameId; int pad[6]; int unk20; unsigned GetID() const { return nameId; } };
class MaterialPass { public: MaterialPass(); virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); void* SetVertexShaderName(const std::wstring&); void* SetPixelShaderName(const std::wstring&); void LoadStateBlock(const std::wstring&); void SetRequiredStreams(void*); void AddParameter(MaterialArtParameter*); void AddBinding(MaterialParam*); int pad[(0x114-4)/4]; };
class MaterialEffectPass { public: MaterialEffectPass(); virtual ~MaterialEffectPass(); virtual void vf04(); virtual void Load(); bool AddStage(const ECBase::ECString&); bool AddAllStages(); bool LoadFrameBufferEffect(const ECBase::ECString&); void NoOp_4(const ECBase::ECString&); int pad0[0x124/4]; };
}
typedef Graphics::MaterialParam Param;
struct TreeIter { void* tree; void* node; bool valid; };
struct TreePosition { void* node; void* extra; };
struct FindResult { TreePosition it; bool found; };
struct Ins { unsigned key; Graphics::MaterialArtParameter* value; };
struct ParamPair { unsigned key; Param* value; };
struct InsertResult { TreePosition it; bool inserted; };
template<class K,class V> struct Map : std::_Tree { void TryFind(TreeIter*,unsigned*); FindResult* TryFind(FindResult*,const unsigned&); void* ValueOrDefault(const TreeIter&) const; Param** ValueOrDefault(const FindResult&) const; void Find(TreeIter* i,unsigned k) { TryFind(i,&k); } void insert(TreeIter*,Ins*); InsertResult* insert(InsertResult*,const ParamPair&); void erase(TreeIter*,void*,void*); TreePosition* erase(TreePosition*,TreePosition); };
typedef Map<unsigned,Param*> ParamMap;
namespace Graphics {
class MaterialPassTemp : public MaterialBuilderTemp { public:
virtual ~MaterialPassTemp(); virtual void Build(); virtual void ReadAttributes(const wchar_t**); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void SetName(const std::wstring&); virtual void SetVertexShader(const std::wstring&); virtual void SetPixelShader(const std::wstring&); virtual void SetEffectID(const std::wstring&); virtual void AddParam(MaterialArtParameter*,bool); virtual void AddInternalParam(Param*,bool); virtual void AddRequiredStream(const std::wstring&);
void BuildPass(); void BuildEffectPass(); void AddEffectStage(void*); MaterialPassTemp();
std::wstring unk8, vertexShader, unk40, unk5C, unk78;
std::vector<void*> unk94; std::vector<void*> unkA4; std::vector<std::wstring> unkB4, unkC4; ParamMap unkD4; MaterialPass* pass;
}; }

