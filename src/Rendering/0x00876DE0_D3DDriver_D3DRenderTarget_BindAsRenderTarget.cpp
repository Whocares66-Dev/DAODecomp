class IDirect3DSurface9;
class IDirect3DDevice9;

class IDirect3DDevice9VTable {
public:
  void *slots[37];
  long(__stdcall *SetRenderTarget)(IDirect3DDevice9 *self, unsigned int index,
                                   IDirect3DSurface9 *surface);
  void *slot98;
  long(__stdcall *SetDepthStencilSurface)(IDirect3DDevice9 *self,
                                          IDirect3DSurface9 *surface);
};

class IDirect3DDevice9 {
public:
  IDirect3DDevice9VTable *lpVtbl;
};

namespace D3DDriver {

class D3DRenderTargetData {
public:
  int pad0[0x100 / 4];
  IDirect3DDevice9 *device; // +0x100
};

class D3DRenderTarget {
public:
  virtual ~D3DRenderTarget();
  virtual void vf04();
  virtual void vf08();
  virtual void BindAsRenderTarget(int index, bool colour, bool depth);
  virtual void MarkUnbound();
  virtual void SaveToFile();
  virtual void vf18();
  virtual IDirect3DSurface9 *vf1C();
  virtual IDirect3DSurface9 *vf20();
  int pad0[4];
  unsigned int flags0 : 1;
  unsigned int depthBit : 1;  // bit 1
  unsigned int colourBit : 1; // bit 2
  unsigned int flagsRest : 29;
  int pad1[3];
  D3DRenderTargetData *data; // +0x24
};

} // namespace D3DDriver

// FUNCTION: 0x00876DE0
void D3DDriver::D3DRenderTarget::BindAsRenderTarget(int index, bool colour,
                                                    bool depth) {
  if (colour && (colourBit ? true : false)) {
    IDirect3DDevice9 *dev = data->device;
    IDirect3DDevice9VTable *vt = dev->lpVtbl;
    long(__stdcall * *slot)(IDirect3DDevice9 *, unsigned int,
                            IDirect3DSurface9 *) = &vt->SetRenderTarget;
    (*slot)(dev, index, vf1C());
  }
  if (depth && (depthBit ? true : false)) {
    IDirect3DDevice9 *dev = data->device;
    IDirect3DDevice9VTable *vt = dev->lpVtbl;
    long(__stdcall * *slot)(IDirect3DDevice9 *, IDirect3DSurface9 *) =
        &vt->SetDepthStencilSurface;
    (*slot)(dev, vf20());
  }
  if (!(depthBit ? true : false) && index == 0) {
    IDirect3DDevice9 *dev = data->device;
    dev->lpVtbl->SetDepthStencilSurface(dev, (IDirect3DSurface9 *)index);
  }
}
