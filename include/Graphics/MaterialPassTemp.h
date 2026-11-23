#pragma once
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {

#if !defined(DAO_DECL_WSTRING) || defined(wstring) || defined(std) || defined(ECBase)
#if !defined(wstring) && !defined(std) && !defined(ECBase)
#define DAO_DECL_WSTRING
#endif
struct wstring { int pad[7]; wstring(); wstring(const wchar_t*); ~wstring(); wstring& operator=(const wstring&); };
#endif


#if !defined(DAO_DECL_VECTOR) || defined(vector) || defined(std) || defined(ECBase)
#if !defined(vector) && !defined(std) && !defined(ECBase)
#define DAO_DECL_VECTOR
#endif
template<class T> struct vector { int alloc; T* first; T* last; T* end; vector(unsigned); ~vector(); void _Tidy(); __declspec(noalias) void push_back(const T&); void push_back(void*); __forceinline unsigned size() const { if (first == 0) return 0; return (unsigned)(last-first); } __forceinline T& ElementAt(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; } __forceinline T& operator[](unsigned i) { if (first != 0) { if (i < size()) return ElementAt(i); } return s_default; } static T s_default; operator void*() { return this; } };

template<> struct vector<void*> { int pad[4]; vector(unsigned); void _Tidy() throw(); ~vector() throw() { _Tidy(); } };
#endif

#if !defined(DAO_DECL_TREENODE) || defined(TreeNode) || defined(std) || defined(ECBase)
#if !defined(TreeNode) && !defined(std) && !defined(ECBase)
#define DAO_DECL_TREENODE
#endif
struct TreeNode { TreeNode* a0; TreeNode* a4; TreeNode* a8; char pad[9]; char isNil; };
#endif


#if !defined(DAO_DECL__TREE) || defined(_Tree) || defined(std) || defined(ECBase)
#if !defined(_Tree) && !defined(std) && !defined(ECBase)
#define DAO_DECL__TREE
#endif
struct _Tree { int unk0; TreeNode* head; union { unsigned size; int unk8; }; int unk0C; int unk10; TreeNode* _Buynode(); void* erase(void*,void*,void*,void*,void*); };
#endif

}
namespace ECBase { 
#if !defined(DAO_DECL_ECSTRING) || defined(ECString) || defined(std) || defined(ECBase)
#if !defined(ECString) && !defined(std) && !defined(ECBase)
#define DAO_DECL_ECSTRING
#endif
struct ECString { int pad[7]; };
#endif
 
#if !defined(DAO_DECL_ECDYNARRAY) || defined(ECDynArray) || defined(std) || defined(ECBase)
#if !defined(ECDynArray) && !defined(std) && !defined(ECBase)
#define DAO_DECL_ECDYNARRAY
#endif
template<class T> struct ECDynArray { int alloc; T* first; T* last; T* end; unsigned size() const { return first == 0 ? 0 : last - first; } __forceinline T& ElementAt(unsigned n) { if (!(n < size())) _invalid_parameter_noinfo(); return *(first + n); } __forceinline T& operator[](unsigned i) { if (first != 0) { if (i < size()) return ElementAt(i); } return s_default; } static T s_default; void RemoveAtSwap(unsigned); };
#endif
 }
namespace Graphics {

#if !defined(DAO_DECL_MATERIALBUILDERTEMP) || defined(MaterialBuilderTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialBuilderTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALBUILDERTEMP
#endif
class MaterialBuilderTemp { public: MaterialBuilderTemp(unsigned); virtual ~MaterialBuilderTemp() {} virtual void Build()=0; virtual void ReadAttributes(const wchar_t**)=0; virtual unsigned GetKind(); int unk4; };
#endif


#if !defined(DAO_DECL_MATERIALARTPARAMETER) || defined(MaterialArtParameter) || defined(std) || defined(ECBase)
#if !defined(MaterialArtParameter) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALARTPARAMETER
#endif
class MaterialArtParameter { public: virtual ~MaterialArtParameter() {} bool unk4; unsigned nameId; };
#endif


#if !defined(DAO_DECL_MATERIALPARAM) || defined(MaterialParam) || defined(std) || defined(ECBase)
#if !defined(MaterialParam) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALPARAM
#endif
class MaterialParam { public: virtual ~MaterialParam(); unsigned nameId; int pad[6]; int unk20; unsigned GetID() const { return nameId; } };
#endif


#if !defined(DAO_DECL_MATERIALPASS) || defined(MaterialPass) || defined(std) || defined(ECBase)
#if !defined(MaterialPass) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALPASS
#endif
class MaterialPass { public: MaterialPass(); virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual unsigned GetKind(); virtual void vf10(); void* SetVertexShaderName(const std::wstring&); void* SetPixelShaderName(const std::wstring&); void LoadStateBlock(const std::wstring&); void SetRequiredStreams(void*); void AddParameter(MaterialArtParameter*); void AddBinding(MaterialParam*); int pad[(0x114-4)/4]; };
#endif


#if !defined(DAO_DECL_MATERIALEFFECTPASS) || defined(MaterialEffectPass) || defined(std) || defined(ECBase)
#if !defined(MaterialEffectPass) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALEFFECTPASS
#endif
class MaterialEffectPass { public: MaterialEffectPass(); virtual ~MaterialEffectPass(); virtual void vf04(); virtual void Load(); bool AddStage(const ECBase::ECString&); bool AddAllStages(); bool LoadFrameBufferEffect(const ECBase::ECString&); void NoOp_4(const ECBase::ECString&); int pad0[0x124/4]; };
#endif

}
typedef Graphics::MaterialParam Param;

#if !defined(DAO_DECL_TREEITER) || defined(TreeIter) || defined(std) || defined(ECBase)
#if !defined(TreeIter) && !defined(std) && !defined(ECBase)
#define DAO_DECL_TREEITER
#endif
struct TreeIter { void* tree; void* node; bool valid; };
#endif


#if !defined(DAO_DECL_TREEPOSITION) || defined(TreePosition) || defined(std) || defined(ECBase)
#if !defined(TreePosition) && !defined(std) && !defined(ECBase)
#define DAO_DECL_TREEPOSITION
#endif
struct TreePosition { void* node; void* extra; };
#endif


#if !defined(DAO_DECL_FINDRESULT) || defined(FindResult) || defined(std) || defined(ECBase)
#if !defined(FindResult) && !defined(std) && !defined(ECBase)
#define DAO_DECL_FINDRESULT
#endif
struct FindResult { TreePosition it; bool found; };
#endif


#if !defined(DAO_DECL_INS) || defined(Ins) || defined(std) || defined(ECBase)
#if !defined(Ins) && !defined(std) && !defined(ECBase)
#define DAO_DECL_INS
#endif
struct Ins { unsigned key; Graphics::MaterialArtParameter* value; };
#endif


#if !defined(DAO_DECL_PARAMPAIR) || defined(ParamPair) || defined(std) || defined(ECBase)
#if !defined(ParamPair) && !defined(std) && !defined(ECBase)
#define DAO_DECL_PARAMPAIR
#endif
struct ParamPair { unsigned key; Param* value; };
#endif


#if !defined(DAO_DECL_INSERTRESULT) || defined(InsertResult) || defined(std) || defined(ECBase)
#if !defined(InsertResult) && !defined(std) && !defined(ECBase)
#define DAO_DECL_INSERTRESULT
#endif
struct InsertResult { TreePosition it; bool inserted; };
#endif


#if !defined(DAO_DECL_MAP) || defined(Map) || defined(std) || defined(ECBase)
#if !defined(Map) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MAP
#endif
template<class K,class V> struct Map : std::_Tree { void TryFind(TreeIter*,unsigned*); FindResult* TryFind(FindResult*,const unsigned&); void* ValueOrDefault(const TreeIter&) const; Param** ValueOrDefault(const FindResult&) const; void Find(TreeIter* i,unsigned k) { TryFind(i,&k); } void insert(TreeIter*,Ins*); InsertResult* insert(InsertResult*,const ParamPair&); void erase(TreeIter*,void*,void*); TreePosition* erase(TreePosition*,TreePosition); };
#endif

typedef Map<unsigned,Param*> ParamMap;
namespace Graphics {

#if !defined(DAO_DECL_MATERIALPASSTEMP) || defined(MaterialPassTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialPassTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALPASSTEMP
#endif
class MaterialPassTemp : public MaterialBuilderTemp { public:
virtual ~MaterialPassTemp(); virtual void Build(); virtual void ReadAttributes(const wchar_t**); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void SetName(const std::wstring&); virtual void SetVertexShader(const std::wstring&); virtual void SetPixelShader(const std::wstring&); virtual void SetEffectID(const std::wstring&); virtual void AddParam(MaterialArtParameter*,bool); virtual void AddInternalParam(Param*,bool); virtual void AddRequiredStream(const std::wstring&);
void BuildPass(); void BuildEffectPass(); void AddEffectStage(void*); MaterialPassTemp();
std::wstring unk8, vertexShader, unk40, unk5C, unk78;
std::vector<void*> unk94; std::vector<void*> unkA4; std::vector<std::wstring> unkB4, unkC4; ParamMap unkD4; MaterialPass* pass;
};
#endif
 }

