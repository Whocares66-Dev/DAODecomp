struct IDirect3DVolumeTexture9;

namespace D3DDriver {
class D3DTextureVolume {
public:
    void Lock(int level, void* box, void* lockedBox, unsigned int flags);
private:
    int pad0[0x12];
public:
    IDirect3DVolumeTexture9* d3dTexture;
};
}

// FUNCTION: 0x00874A90
void D3DDriver::D3DTextureVolume::Lock(int level, void* box, void* lockedBox, unsigned int flags)
{
    typedef long (__stdcall *LockBoxFn)(IDirect3DVolumeTexture9* self, unsigned int level,
                                        void* lockedBox, void* box, unsigned int flags);
    unsigned int esi = (flags & 1) + (flags & 1);
    esi = esi | (flags & 0xc);
    esi = esi * 16;
    IDirect3DVolumeTexture9* tex = this->d3dTexture;
    esi = esi | (flags & 0x10);
    esi = esi * 4;
    esi = esi | (flags & 0x20);
    esi = esi * 8;
    esi = esi | (flags & 2);
    esi = esi * 8;
    void** vtbl = *(void***)tex;
    LockBoxFn fn = (LockBoxFn)vtbl[19];
    fn(tex, level, lockedBox, box, esi);
}
