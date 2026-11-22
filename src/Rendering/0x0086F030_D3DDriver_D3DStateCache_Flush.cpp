// best attempt, score 4 (0 = match), GPT-6.1 Sol (Codex): Score 4; zero differing bytes across all 1008 compiled bytes including executable body, alignment and jump table. Sole failure is checker size: Ghidra extent 941 excludes 3 alignment bytes and 64-byte jump table. Compiled end 0x0086F420 immediately starts an unregistered function (56 57 8b f9...), so daocheck ends_clean rejects despite all bytes matching. Do not change candidate instructions; fix checker extent handling. Reproduced exact vector back spill via two-layer VC8 iterator stand-ins, BeginPtr helper; inlined apply helpers and nested getters/setters reproduce register allocation and stream copy ordering. Typed all known D3D pointers. Attempts included loop/size shapes, index types, 2D arrays, volatile reloads, stream assignment shapes. Checks 33,35,37-40 all zero byte differences.
#include <windows.h>
#include <d3d9.h>

void __cdecl _invalid_parameter_noinfo();

namespace D3DDriver {
struct D3DStateChange {
    int type;
    int a;
    int b;
    int c;
};
}

namespace std {
template<class T> struct vector;
template<class T> struct _Vector_const_iterator {
    const vector<T>* _Mycont;
    T* _Myptr;
    __forceinline _Vector_const_iterator(T* p, const vector<T>* v) {
        if (!(v != 0 && v->_Myfirst <= p && p <= v->_Mylast)) _invalid_parameter_noinfo();
        _Mycont = v; _Myptr = p;
    }
    __forceinline const T& operator*() const {
        if (!_Mycont) _invalid_parameter_noinfo();
        if (!(_Myptr < _Mycont->_Mylast)) _invalid_parameter_noinfo();
        return *_Myptr;
    }
    __forceinline _Vector_const_iterator& operator+=(int n) {
        if (!_Mycont) _invalid_parameter_noinfo();
        if (!(_Myptr+n <= _Mycont->_Mylast && _Myptr+n >= _Mycont->_Myfirst)) _invalid_parameter_noinfo();
        _Myptr += n; return *this;
    }
};
template<class T> struct _Vector_iterator : _Vector_const_iterator<T> {
    typedef _Vector_const_iterator<T> base;
    __forceinline _Vector_iterator(T* p, const vector<T>* v) : base(p,v) {}
    __forceinline T& operator*() const {return (T&)**(base*)this;}
    __forceinline _Vector_iterator& operator+=(int n) {(*(base*)this)+=n; return *this;}
    __forceinline _Vector_iterator& operator-=(int n) {return *this += -n;}
    __forceinline _Vector_iterator operator-(int n) const {_Vector_iterator tmp=*this; return tmp-=n;}
};
template<class T> struct vector {
    int _Proxy;
    T* _Myfirst; T* _Mylast; T* _Myend;
    void resize(unsigned int);
    __forceinline int size() const {return _Myfirst==0 ? 0 : int(_Mylast-_Myfirst);}
    __forceinline _Vector_iterator<T> begin() {return _Vector_iterator<T>(_Myfirst,this);}
    __forceinline _Vector_iterator<T> end() {return _Vector_iterator<T>(_Mylast,this);}
    __forceinline T& front() {return *begin();}
    __forceinline T& back() {return *(end()-1);}
    __forceinline T* BeginPtr() {
        T* p = _Myfirst;
        if (size()) {
            if (p > _Mylast) _invalid_parameter_noinfo();
            if (p >= _Mylast) _invalid_parameter_noinfo();
        } else {
            p = 0;
        }
        return p;
    }
};
}

namespace D3DDriver {
struct StreamSlot {
    IDirect3DVertexBuffer9* vb;
    unsigned int offset;
    unsigned int stride;
};

class D3DStateCache {
public:
    IDirect3DDevice9* device;                   // +0x0000
    IDirect3DVertexShader9* field4;                               // +0x0004
    int pad_0008[0x1140/4];
    IDirect3DPixelShader9* field1148;                            // +0x1148
    int pad_114C[0xF40/4];
    int shadowRS[210];                          // +0x208C
    IDirect3DBaseTexture9* shadowTex[16];                        // +0x23D4
    int shadowTSS[528];                         // +0x2414
    int shadowSS[224];                          // +0x2C54
    IDirect3DVertexDeclaration9* decl2fd4;                             // +0x2FD4
    StreamSlot prev[16];                        // +0x2FD8
    int freqShadow[16];                         // +0x3098
    IDirect3DIndexBuffer9* lastIndexBuffer;                      // +0x30D8
    IDirect3DVertexShader9* vertexShader30dc;                     // +0x30DC
    int pad_30E0[0x1140/4];
    IDirect3DPixelShader9* pixelShader4220;                      // +0x4220
    int pad_4224[0xF40/4];
    int stateValue[210];                        // +0x5164
    IDirect3DBaseTexture9* texture54ac[16];                      // +0x54AC
    int tss54ec[528];                           // +0x54EC
    int ss5d2c[224];                            // +0x5D2C
    IDirect3DVertexDeclaration9* decl60ac;                             // +0x60AC
    StreamSlot cur[16];                         // +0x60B0
    int freqValue[16];                          // +0x6170
    IDirect3DIndexBuffer9* indexBuffer;                          // +0x61B0
    std::vector<D3DStateChange> stateChanges;   // +0x61B4
    int field61c4;                              // +0x61C4
    int field61c8;                              // +0x61C8
    int stateStamp61cc[210];                    // +0x61CC
    int stamp6514[16];                          // +0x6514
    int stamp6554[528];                         // +0x6554
    int stamp6d94[224];                         // +0x6D94
    int field7114;                              // +0x7114
    int stateStamp[32];                         // +0x7118
    unsigned int stateSerial;                   // +0x7198
    int counter719c;                            // +0x719C

    __forceinline void ApplyRenderState(IDirect3DDevice9* dev, int state) {dev->SetRenderState((D3DRENDERSTATETYPE)state,stateValue[state]);}
    __forceinline void ApplyTexture(IDirect3DDevice9* dev, int stage) {dev->SetTexture(stage,texture54ac[stage]);}
    __forceinline void ApplyTextureStageState(IDirect3DDevice9* dev, int stage, int type) {dev->SetTextureStageState(stage,(D3DTEXTURESTAGESTATETYPE)type,tss54ec[stage*33+type]);}
    __forceinline void ApplySamplerState(IDirect3DDevice9* dev, int stage, int type) {dev->SetSamplerState(stage,(D3DSAMPLERSTATETYPE)type,ss5d2c[stage*14+type]);}
    __forceinline void ApplyStreamSource(IDirect3DDevice9* dev, int stream) {StreamSlot& slot=cur[stream]; dev->SetStreamSource(stream,slot.vb,slot.offset,slot.stride);}
    __forceinline void ApplyStreamSourceFreq(IDirect3DDevice9* dev, int stream) {dev->SetStreamSourceFreq(stream,freqValue[stream]);}
    __forceinline int GetTextureStage(int stage,int type) {return tss54ec[stage*33+type];}
    __forceinline void SetTextureStageShadow(int stage,int type,int value) {shadowTSS[stage*33+type]=value;}
    __forceinline const StreamSlot& GetStream(int stream) {return cur[stream];}
    __forceinline void SetStreamShadow(int stream,const StreamSlot& slot) {prev[stream]=slot;}
    void Flush(int unused);
};
}

// Flush queued changes whose stamps still identify the current cached state.
// FUNCTION: 0x0086F030
void D3DDriver::D3DStateCache::Flush(int unused)
{
    D3DStateChange* p = stateChanges.BeginPtr();
    for (;;) {
        std::vector<D3DStateChange>* vec = &stateChanges;
        D3DStateChange* p2 = vec->size() ? &vec->back()+1 : 0;
        if (p == p2) {
            vec->resize(0);
            counter719c = 0;
            return;
        }
        switch (p->type) {
        case 0:
            if (p->a == field61c4) {
                device->SetVertexShader(vertexShader30dc);
                field4 = vertexShader30dc;
                p = p + 1;
                continue;
            }
            break;
        case 4:
            if (p->a == field61c8) {
                device->SetPixelShader(pixelShader4220);
                field1148 = pixelShader4220;
                p = p + 1;
                continue;
            }
            break;
        case 8: {
            int iVar3 = p->b;
            if (p->a == stateStamp61cc[p->b]) {
                ApplyRenderState(device, p->b);
                shadowRS[p->b] = stateValue[p->b];
                p = p + 1;
                continue;
            }
            break;
        }
        case 9: {
            int iVar3 = p->b;
            if (p->a == stamp6514[p->b]) {
                ApplyTexture(device,p->b);
                shadowTex[p->b] = texture54ac[p->b];
                p = p + 1;
                continue;
            }
            break;
        }
        case 10: {
            if (p->a == stamp6554[p->b * 0x21 + p->c]) {
                int stage = ((volatile D3DStateChange*)p)->b;
                int type = ((volatile D3DStateChange*)p)->c;
                ApplyTextureStageState(device,stage,type);
                SetTextureStageShadow(p->b,p->c,GetTextureStage(p->b,p->c));
                p = p + 1;
                continue;
            }
            break;
        }
        case 0xb: {
            if (p->a == stamp6d94[p->c + p->b * 0xe]) {
                int stage = ((volatile D3DStateChange*)p)->b;
                int type = ((volatile D3DStateChange*)p)->c;
                ApplySamplerState(device,stage,type);
                int iVar3 = p->c + p->b * 0xe;
                shadowSS[iVar3] = ss5d2c[iVar3];
                p = p + 1;
                continue;
            }
            break;
        }
        case 0xc:
            if (p->a == field7114) {
                device->SetVertexDeclaration(decl60ac);
                decl2fd4 = decl60ac;
                p = p + 1;
                continue;
            }
            break;
        case 0xd: {
            int iVar3 = p->b;
            if (p->a == stateStamp[p->b]) {
                ApplyStreamSource(device,p->b);
                SetStreamShadow(p->b,GetStream(p->b));
                p = p + 1;
                continue;
            }
            break;
        }
        case 0xe: {
            int iVar3 = p->b;
            if (p->a != stateStamp[p->b + 0x10]) {
                break;
            }
            ApplyStreamSourceFreq(device,p->b);
            freqShadow[p->b] = freqValue[p->b];
            p = p + 1;
            continue;
        }
        case 0xf:
            if (p->a == stateSerial) {
                device->SetIndices(indexBuffer);
                lastIndexBuffer = indexBuffer;
            }
            break;
        }
        p = p + 1;
    }
}

