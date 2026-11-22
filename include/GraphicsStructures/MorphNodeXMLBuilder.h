#pragma once
#include <xmmintrin.h>
#include <string.h>
#include "GraphicsStructures/XMLBuilder.h"
#include "GraphicsStructures/VertexElement.h"
namespace std {
template<class T> struct vector {
 int unk0; T* first; T* last; T* end; vector(unsigned int); void push_back(const T&); void _Tidy() throw(); ~vector(){_Tidy();}
};
struct wstring { int pad[7]; wstring(); ~wstring(); wstring& operator=(const wstring&); };
}
namespace stdext { template<class K,class V> struct hash_map { V& operator[](const K&); }; }
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> struct ECDynArray : std::vector<void*> {
 ECDynArray(unsigned int n):std::vector<void*>(n) {}
 void DeleteAll(bool); T* At(unsigned int); T* Lookup(unsigned int);
 unsigned int size() const { return this->first == 0 ? 0 : (unsigned int)(this->last-this->first); }
 __forceinline T& operator[](unsigned int i) { if (!(i<size())) _invalid_parameter_noinfo(); return ((T*)this->first)[i]; }
};
}
namespace XMLParser3000 { class XMLNodeBuilder { public:
 XMLNodeBuilder(); virtual ~XMLNodeBuilder(); virtual void ReadAttributes(stdext::hash_map<std::wstring,std::wstring>*); virtual void* StartChildElement(const wchar_t*,void*); virtual bool EndChildElement(const wchar_t*,void*,bool*); virtual void AppendText(void*,int); virtual void EndElement(const wchar_t*); char pad0[12];
}; }
namespace Graphics { class IMemoryFootprint { public: virtual ~IMemoryFootprint() {} virtual void GetMemoryFootprint() = 0; }; class GraphicsDriver { public:
 virtual ~GraphicsDriver(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C(); virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C(); virtual void vf50(); virtual void* CreateVertexStream(void*,unsigned int,int,int,int,int);
}; }
namespace GraphicsStructures {
class StreamDataXMLBuilder : public XMLBuilder, public XMLParser3000::XMLNodeBuilder { public:
 StreamDataXMLBuilder(void*); virtual ~StreamDataXMLBuilder(); virtual void ReadAttributes(const wchar_t**); virtual void Finish(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual bool vf18(); virtual void vf1C(); virtual int vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual int vf30(); virtual void vf34(); virtual int vf38(); virtual void vf3C(); virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C(); virtual void vf50(); virtual void* TakeVertexData(); virtual void* vf58(); virtual void vf5C(); virtual void vf60(); virtual int vf64(); char pad[0x41]; bool unk59; char tail[8]; static void ClearFullPrecisionPositions(); static void SetFullPrecisionPositions(bool);
};
class TransformBuilder : public XMLParser3000::XMLNodeBuilder { public: char pad[0x90]; TransformBuilder(bool,bool); void ApplyToMatrix(float*,float*,float*,const float*); };
class MaterialObjectInstancePropertiesBuilder : public XMLParser3000::XMLNodeBuilder { public: char pad[0x100]; MaterialObjectInstancePropertiesBuilder(void*); };
struct Vec4 { float x,y,z,w; };
namespace Morph { class NodeInfo : public Graphics::IMemoryFootprint { public:
 NodeInfo() { unk4=0.0f; unk8=0.0f; unkC=0.0f; unk10=0; elements=0; unk18=0; unk1C=true; unk20=0; }
 virtual ~NodeInfo() {} virtual void GetMemoryFootprint(); volatile float unk4,unk8; float unkC; void* volatile unk10; VertexElement* elements; int unk18; bool unk1C; int unk20; void Release(int);
}; }
class MorphNodeXMLBuilder : public XMLParser3000::XMLNodeBuilder { public:
 Morph::NodeInfo nodeInfo; std::wstring morphName; ECBase::ECDynArray<StreamDataXMLBuilder*> list; Graphics::GraphicsDriver* owner; bool flag64;
 MorphNodeXMLBuilder(void*); virtual void vf18(); virtual ~MorphNodeXMLBuilder(); virtual void ReadAttributes(stdext::hash_map<std::wstring,std::wstring>*); virtual void* StartChildElement(const wchar_t*,void*); virtual bool EndChildElement(const wchar_t*,void*,bool*); virtual void EndElement(const wchar_t*);
}; }
