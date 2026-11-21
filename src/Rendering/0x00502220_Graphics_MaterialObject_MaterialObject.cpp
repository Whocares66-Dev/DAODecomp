namespace Multithreading {
class SynchSafePointerListBase { public: SynchSafePointerListBase(); virtual ~SynchSafePointerListBase(); virtual bool IsUnreferenced(); int pad[9]; };
template<class T> class SynchSafePointerList : public virtual SynchSafePointerListBase { public: SynchSafePointerList(); virtual ~SynchSafePointerList(); };
template<class T> class SynchSafePointer { public: SynchSafePointer(void*); SynchSafePointer(const SynchSafePointer&); ~SynchSafePointer(); int pad[2]; };
}
namespace General { struct SafePointer { SafePointer& Assign(void*); }; }
namespace Math { struct VectorUA4f { VectorUA4f() {} VectorUA4f(const VectorUA4f&); float v[4]; }; struct Vector4f { float v[4]; }; }
namespace ECBase { template<class T> struct ECDynArray { ECDynArray(unsigned); ~ECDynArray(); int pad[4]; }; }
namespace std {
class wstring { public: wstring(); ~wstring(); int pad[7]; };
template<class T> struct vector { vector(unsigned); vector(const vector&); ~vector(); int pad[4]; };
struct _Node { _Node* left; _Node* parent; _Node* right; char pad[9]; char isnil; };
template<class K, class V> struct _Tree {
 _Tree() { head = _Buynode(); head->isnil = 1; head->parent = head; head->left = head; head->right = head; size = 0; }
 ~_Tree(); _Node* _Buynode(); int unk0; _Node* head; int size;
};
}
template<class K, class V> struct Map;
template<> struct Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> > { Map(std::vector<Math::Vector4f>); ~Map(); int pad[8]; };
template<> struct Map<unsigned int, Math::VectorUA4f> { Map(Math::VectorUA4f); ~Map(); int pad[8]; };
template<class V> struct SimpleMap { std::_Tree<unsigned int,V> tree; int key; V value; SimpleMap() : value() {} };
namespace Graphics {
class IMemoryFootprint { public: virtual ~IMemoryFootprint(); virtual void GetMemoryFootprint(int*,int*) = 0; };
struct TextureParameterMap { TextureParameterMap(Multithreading::SynchSafePointer<int>); ~TextureParameterMap(); int pad[6]; };
struct MaterialTextureRequest { int pad[8]; };
class MaterialObject : public Multithreading::SynchSafePointerList<MaterialObject>, public IMemoryFootprint {
public:
 MaterialObject(void*); virtual ~MaterialObject(); virtual void GetMemoryFootprint(int*,int*); virtual void CollectResourceFootprint(void*);
 static unsigned s_nextId, s_instanceCount;
 Multithreading::SynchSafePointer<int> handle; unsigned char field10; unsigned field14; int field18;
 std::wstring w1C,w38,w54; unsigned materialId, unk74; TextureParameterMap textureDefaults;
 Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> > vector4ArrayDefaults;
 Map<unsigned int, Math::VectorUA4f> vector4Defaults;
 SimpleMap<float> floatDefaults; SimpleMap<unsigned> soundTypeDefaults; SimpleMap<void*> matrixDefaults;
 ECBase::ECDynArray<MaterialTextureRequest> declaredTextures; unsigned field11C;
};
}
// FUNCTION: 0x00502220
Graphics::MaterialObject::MaterialObject(void* resource_context)
 : handle(0), field14(0), field18(-1), textureDefaults(Multithreading::SynchSafePointer<int>(0)),
 vector4ArrayDefaults(std::vector<Math::Vector4f>(0)), vector4Defaults(Math::VectorUA4f()), declaredTextures(0)
{
 materialId = (unsigned)resource_context;
 ((General::SafePointer*)&handle)->Assign(0);
 field10 = 1;
 field11C = s_nextId;
 ++s_nextId;
 ++s_instanceCount;
}


