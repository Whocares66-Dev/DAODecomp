#pragma once
#include <windows.h>
#include <xmmintrin.h>
#include "Math/VectorUA4f.h"
#include "Gff4/TemplateView.h"
namespace std {
class wstring { public: wstring(); wstring(const wchar_t*); wstring(const wstring&); ~wstring(); wstring& operator=(const wstring&); private: wchar_t buf[8]; int pad[3]; };
template<class T> class vector { public: void push_back(const T&); private: int pad[4]; };
}
namespace stdext { template<class K,class V> class hash_map { public: void* _Copy(void*); }; }
namespace Gff4 {
class StructReader { public: TemplateView* GetTemplateView(void*); unsigned int ReadDword(void*,unsigned int*); const wchar_t* ReadStringPtr(void*,unsigned int*); void* ReadList(void*,void*); void* ReadFloatVector4(void*,void*,void*); private: int pad[4]; };
class ListReader { public: StructReader GetStructElement(unsigned int); unsigned int* dataPtr; int pad[3]; };
}
namespace ECBase { class ECString { public: void Assign(const wchar_t*); private: wchar_t buf[8]; int pad[3]; }; }
namespace EC {
struct Block24 {
 float unk0,unk4,unk8,unkC,unk10,unk14,unk18,unk1C,unk20;
 Block24() { unk0=0.0f; unk4=0.0f; unk8=0.0f; unk10=0.0f; unk14=0.0f; unk18=0.0f; unk1C=1.0f; unk20=1.0f; }
 Block24(const Block24& o) { unk0=o.unk0; unk4=o.unk4; unk8=o.unk8; unk10=o.unk10; unk14=o.unk14; unk18=o.unk18; unk1C=o.unk1C; unk20=o.unk20; }
};
struct Vec4Arg { float x,y,z,w; Vec4Arg() {} Vec4Arg(const Vec4Arg&) {} };
class ModelPlacementOverrides { public: ModelPlacementOverrides(Vec4Arg); ModelPlacementOverrides(const ModelPlacementOverrides&); ~ModelPlacementOverrides(); private: int pad[0x15]; };

}
namespace GraphicsStructures {
class ObjectParams { public: ObjectParams(); ObjectParams(const ObjectParams&); ~ObjectParams(); void* operator=(void*); int pad[0x23]; };
class GraphicsStructuresManager { public: virtual void* slot0(); virtual void* slot1(); virtual void* slot2(); virtual void* slot3(void*); static GraphicsStructuresManager* Get(); };
}
namespace EC {
class ModelPlacement { public:
 static void* CreateObject(void*); ~ModelPlacement(); ModelPlacement(); void* operator=(void*); ModelPlacement(const ModelPlacement&); void ReadLightmapAtlases(Gff4::StructReader*);
 struct LightmapAtlas { LightmapAtlas(const std::wstring& n,const void* v,const std::wstring& p):name(n),vec(v),path(p) {} std::wstring name; Math::VectorUA4f vec; std::wstring path; };
 Block24 unk0; std::wstring unk24; std::wstring unk40; ModelPlacementOverrides overrides; GraphicsStructures::ObjectParams unkB0; unsigned char unk13c,unk13d;
};
}

