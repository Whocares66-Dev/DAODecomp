#pragma once
#include <windows.h>
#include <d3d9.h>
void __cdecl _invalid_parameter_noinfo();
namespace D3DDriver {
struct D3DStateChange { int type; union { int a; int value; }; union { int b; int state; int stage; void* ptr; }; int c; };
struct StreamSlot { union { IDirect3DVertexBuffer9* vb; void* vertexBuffer; int a; }; union { unsigned int offset; int b; }; union { unsigned int stride; int c; }; };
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
    union { T* _Myfirst; T* first; }; union { T* _Mylast; T* last; }; T* _Myend;
    vector(int); vector(unsigned int); ~vector() { _Tidy(); } void _Tidy() throw(); void FUN_0087EA20(unsigned int);
    void resize(unsigned int);
    static T s_default;
    __forceinline T& operator[](unsigned int i) {
        if (!(i < (unsigned int)size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& At(unsigned int i) {
        if (i < (unsigned int)size()) return (*this)[i];
        return s_default;
    }
    __forceinline int size() const {return _Myfirst==0 ? 0 : int(_Mylast-_Myfirst);}
    __forceinline _Vector_iterator<T> begin() {return _Vector_iterator<T>(_Myfirst,this);}
    __forceinline _Vector_iterator<T> end() {return _Vector_iterator<T>(_Mylast,this);}
    __forceinline T& front() {return *begin();}
    T* back();
    __forceinline T& CheckedBack() {return *(end()-1);}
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
class D3DDeviceStateBlock {
public:
 IDirect3DVertexShader9* shader; int pad8[0x1140/4]; IDirect3DPixelShader9* pixel; int pad114c[0xf40/4];
 int rs[210]; IDirect3DBaseTexture9* tex[16]; int tss[528]; int ss[224]; IDirect3DVertexDeclaration9* decl; StreamSlot slots[16]; int freq[16]; IDirect3DIndexBuffer9* indices;
 D3DDeviceStateBlock();
 __forceinline D3DDeviceStateBlock(int) { int* p=&slots[0].a; for(int i=15;i>=0;--i) { p[0]=0;p[1]=0;p[2]=0;p+=3; } this->D3DDeviceStateBlock::D3DDeviceStateBlock(); }
};
class D3DStateStamps { public: int vs, ps, rs[210], tex[16], tss[528], ss[224], decl, stream[32]; unsigned int serial; D3DStateStamps(); };
class D3DStateCache { public:
 IDirect3DDevice9* device; D3DDeviceStateBlock first, second; std::vector<D3DStateChange> stateChanges; D3DStateStamps stamps; int counter719c; char pad_71A0[4]; unsigned int textureStageCount,samplerCount,streamCount;
    ~D3DStateCache();
    void SetDevice(IDirect3DDevice9* dev, const D3DCAPS9* caps);
    void SetVertexShaderConstantB(unsigned int start_register, const void* data, unsigned int count, int unused);
    void SetVertexShaderConstantF(unsigned int start_register, const void* data, unsigned int count, int unused);
    void SetVertexShaderConstantI(unsigned int start_register, const void* data, unsigned int count, int unused);
    void SetPixelShaderConstantF(unsigned int start_register, const void* data, unsigned int count, int unused);
    void SetPixelShaderConstantI(unsigned int start_register, const void* data, unsigned int count, int unused);
    D3DStateCache();
    void SetVertexShader(void* vertex_shader, bool force);
    void SetPixelShader(void* pixel_shader, bool force);
    void SetRenderState(int state, int value, bool force);
    void SetTexture(int stage, void* texture, bool force);
    void SetTextureStageState(int stage, int type, int value, bool force);
    void SetSamplerState(int sampler, int type, int value, bool force);
    void SetVertexDeclaration(void* declaration, bool force);
    void SetStreamSource(unsigned int stream, void* vertex_buffer, int offset, int stride, bool force);
    void SetStreamSourceFreq(int stream, int setting, bool force);
    void SetIndices(void* index_buffer, bool force);
    void Flush(int unused);
    void FUN_0086F420();
    void DrawPrimitive(int primitiveType, unsigned int startVertex, unsigned int primitiveCount);
    void DrawIndexedPrimitive(D3DPRIMITIVETYPE type, INT baseVertexIndex, UINT minVertexIndex, UINT numVertices, UINT startIndex, UINT primCount);
    void Reset(void*);
    __forceinline void ApplyRenderState(IDirect3DDevice9* dev, int state) {dev->SetRenderState((D3DRENDERSTATETYPE)state,second.rs[state]);}
    __forceinline void ApplyTexture(IDirect3DDevice9* dev, int stage) {dev->SetTexture(stage,second.tex[stage]);}
    __forceinline void ApplyTextureStageState(IDirect3DDevice9* dev, int stage, int type) {dev->SetTextureStageState(stage,(D3DTEXTURESTAGESTATETYPE)type,second.tss[stage*33+type]);}
    __forceinline void ApplySamplerState(IDirect3DDevice9* dev, int stage, int type) {dev->SetSamplerState(stage,(D3DSAMPLERSTATETYPE)type,second.ss[stage*14+type]);}
    __forceinline void ApplyStreamSource(IDirect3DDevice9* dev, int stream) {StreamSlot& slot=second.slots[stream]; dev->SetStreamSource(stream,slot.vb,slot.offset,slot.stride);}
    __forceinline void ApplyStreamSourceFreq(IDirect3DDevice9* dev, int stream) {dev->SetStreamSourceFreq(stream,second.freq[stream]);}
    __forceinline int GetTextureStage(int stage,int type) {return second.tss[stage*33+type];}
    __forceinline void SetTextureStageShadow(int stage,int type,int value) {first.tss[stage*33+type]=value;}
    __forceinline const StreamSlot& GetStream(int stream) {return second.slots[stream];}
    __forceinline void SetStreamShadow(int stream,const StreamSlot& slot) {first.slots[stream]=slot;}

};
}
