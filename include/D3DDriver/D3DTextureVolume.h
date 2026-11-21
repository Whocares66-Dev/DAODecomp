#pragma once
#include <d3d9.h>
struct D3DGraphicsDriver;
namespace General { class Token { public: virtual ~Token(); }; }
namespace Graphics {
class MemoryFootprintTally { public: void Add(IDirect3DVolumeTexture9*, int); };
class IMemoryFootprint { public: virtual ~IMemoryFootprint(); virtual void GetMemoryFootprint(unsigned int*, int*) = 0; };
class TextureInternal : public General::Token, public IMemoryFootprint {
public:
 virtual ~TextureInternal();
 virtual void Get();
 virtual void BindToStageIfValid(int) = 0;
 virtual void BindToStage(int) = 0;
 virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24();
 virtual void* GetCurrentScene() = 0;
 virtual void vf2C();
 virtual bool WriteLevel(void*, int, int);
 virtual bool ReadRect(int*, void*, int, int);
 virtual bool WriteRect(int*, void*, int, int);
 virtual void CopyRectFrom();
 virtual bool LockTopLevel(int*, int*, int*, void**);
 virtual bool UnlockTopLevel();
 virtual void vf48();
 virtual void CollectResourceFootprint(MemoryFootprintTally*) = 0;
 virtual bool HasDeviceTexture() = 0;
 void RegisterTextureMemory();
 int levels; int pad0[6];
};
class TextureVolume : public TextureInternal {
public:
 TextureVolume(); virtual ~TextureVolume();
 virtual void Lock(int, void*, void*, unsigned) = 0;
 virtual void Unlock(int) = 0;
 virtual void vf10() = 0; virtual void vf14() = 0; virtual void vf18() = 0;
};
}
namespace D3DDriver {
class D3DTextureMixIn {
public:
 D3DTextureMixIn(D3DGraphicsDriver* d) : driver(d), unk2c((int*)((char*)d + 0x1ac)) {}
 virtual void GetTechnique() = 0; virtual void vf04() = 0;
 ~D3DTextureMixIn() {}
 D3DGraphicsDriver* driver; int* unk2c;
};
class D3DResetable {
public:
 D3DResetable(D3DGraphicsDriver*); ~D3DResetable();
 virtual void vf00() = 0; virtual void ReleaseForReset(int) = 0; virtual void OnDeviceReset(int*) = 0; virtual void OnDeviceLost(int) = 0; virtual void IsLost();
 D3DGraphicsDriver* driver; bool lost; bool registered;
};
class ComReleaser {
public:
 IDirect3DVolumeTexture9* p;
 ~ComReleaser() { if (p != 0) p->Release(); }
};
class D3DTextureVolume : public Graphics::TextureVolume, private D3DTextureMixIn, private D3DResetable {
public:
 D3DTextureVolume(IDirect3DVolumeTexture9*, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, D3DGraphicsDriver*);
 virtual ~D3DTextureVolume();
 virtual void BindToStageIfValid(int); virtual void BindToStage(int);
 virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void* GetCurrentScene();
 virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally*); virtual bool HasDeviceTexture();
 virtual void Lock(int, void*, void*, unsigned); virtual void Unlock(int);
 virtual void GetMemoryFootprint(unsigned int*, int*);
 virtual void GetTechnique(); virtual void vf04() {} virtual void vf00() {}
 virtual void ReleaseForReset(int) {} virtual void OnDeviceReset(int*) {} virtual void OnDeviceLost(int);
 int width, height, depth; IDirect3DVolumeTexture9* d3dTexture; int format, bytesPerPixel;
};
}

