namespace std { class wstring { public: int pad[7]; wstring(); wstring(const wchar_t*); wstring(const wstring&); ~wstring(); }; template<class T> class _Tree { public: int unk0; void* head; int size, unkC, unk10; void* _Buynode(); _Tree() { head=_Buynode(); ((char*)head)[0x15]=1; ((void**)head)[1]=head; ((void**)head)[0]=head; ((void**)head)[2]=head; size=0; unk10=0; } ~_Tree(); }; }
namespace Math { class Vector4f { public: float x,y,z,w; Vector4f():x(0),y(0),z(0),w(1){} ~Vector4f() {} static Vector4f& GetOrigin() { static Vector4f s_vector; return s_vector; } }; }
#include "AtmosphereConstants.h"
class Stub { public: void ClearDword_0x0(); }; class Resources { public: int x; Resources() { ((Stub*)this)->ClearDword_0x0(); } ~Resources(); };
template<class T> class FixedArray { public: int x,y; FixedArray(unsigned); ~FixedArray(); };
namespace EC { struct RoomBounds { float a,b,c,d,e,f; std::wstring s; RoomBounds():a(0),b(0),c(0),d(0),e(0),f(0),s(L""){} }; class RoomBoundsMap { public: char data[0x44]; RoomBoundsMap(RoomBounds); ~RoomBoundsMap(); }; }
#pragma pack(push,4)
class IAreaLayout { public:
 IAreaLayout(); virtual ~IAreaLayout(); virtual unsigned GetRoomCount(); virtual void RoomAt(); virtual void* GetRoomAtIndex(int); virtual void* GetRoomById(int); virtual void* GetLayoutChunk(); virtual bool Load(void*,int); virtual void Clear();
 std::wstring s10,s2c; char pad48[8]; float f50,f54,f58,f5c,f60,f64,f68; char pad6c[8]; volatile unsigned char b74; char pad75[3]; volatile int i78,i7c,i80,i84; char pad88[8]; volatile float f90,f94,f98,f9c; volatile int ia0,ia4; float fa8; volatile float fac,fb0; Math::Vector4f sunlightColor,sunlightCharacterColor; char padd4[12]; volatile float fe0; float fe4; float fe8; float fec; unsigned char bf0; char padf1[15]; float f100,f104,f108,f10c,f110,f114,f118; char pad11c[4]; AtmosphereConstants liveAtm,areaAtm; Resources res420; FixedArray<unsigned> rooms; std::wstring s42c; std::_Tree<int> map448; EC::RoomBoundsMap rbm45c; int i4a0,i4a4;
};
#pragma pack(pop)
// FUNCTION: 0x005C9C10
IAreaLayout::IAreaLayout() : f50(0),f54(0),f58(0),f60(0),f64(0),f68(0),b74(1),i78(0),i7c(0),i80(0),i84(0),f90(0),f94(0),f98(0),f9c(1),ia0(0),fa8(0),fac((ia4=0,0)),fb0(0),sunlightColor(Math::Vector4f::GetOrigin()),sunlightCharacterColor(Math::Vector4f::GetOrigin()),fe0(0),fe4(0),fe8(1),bf0(0),f100(1),f104(1),f108(1),f110(500),f114(0.1f),f118(0),liveAtm(0),areaAtm(0),rooms(0),rbm45c(EC::RoomBounds()),i4a0(0),i4a4(0) {}







