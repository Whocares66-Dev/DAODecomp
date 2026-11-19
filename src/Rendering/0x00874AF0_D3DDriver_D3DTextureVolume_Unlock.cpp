// Candidate for 0x00874AF0 D3DDriver::D3DTextureVolume::Unlock. Check: python tools/daocheck.py <this file>

struct IDirect3DVolumeTexture9;

namespace D3DDriver {
class D3DTextureVolume {
public:
    void Unlock(int level);
private:
    int pad0[0x12];
public:
    IDirect3DVolumeTexture9* d3dTexture;
};
}

// FUNCTION: 0x00874AF0
void D3DDriver::D3DTextureVolume::Unlock(int level)
{
    typedef long (__stdcall *UnlockBoxFn)(IDirect3DVolumeTexture9* self, unsigned int level);
    IDirect3DVolumeTexture9* tex = this->d3dTexture;
    UnlockBoxFn fn = (UnlockBoxFn)(*(void***)tex)[20];
    fn(tex, level);
}
