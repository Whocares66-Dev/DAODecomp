#ifndef WIN32
#define WIN32
#endif
// Individual PhysX headers avoid the repository NxMat34.h shadowing the SDK header.
#include <NxConvexMesh.h>
#include <NxTriangleMesh.h>
#include <cloth/NxClothMesh.h>
#include <NxConvexMeshDesc.h>
#include <NxTriangleMeshDesc.h>
#include <cloth/NxClothMeshDesc.h>
#include <windows.h>
#include <msxml.h>
#include "GraphicsStructures/PHYBuilder.h"
int swprintf(wchar_t*, const wchar_t*, ...);
void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring {
public:
    int proxy;
    union { wchar_t* ptr; wchar_t buf[8]; } storage;
    unsigned length, capacity;
    wstring();
    ~wstring();
    wstring& append(const wstring&);
    void resize(unsigned);
    __forceinline const wchar_t* c_str() const { const wchar_t* p=storage.ptr; if(capacity < 8) p=storage.buf; return p; }
};
template<class T> class vector {
public:
    void* _Myproxy; T* _Myfirst; T* _Mylast;
    struct _Iter {
        vector<T>* _Mycont; T* _Myptr;
        _Iter(vector<T>* c,T* p):_Mycont(c),_Myptr(p) {}
        _Iter& operator-=(int n) {
            if (_Myptr <= _Mycont->_Myfirst) _invalid_parameter_noinfo();
            _Myptr -= n; return *this;
        }
        _Iter operator-(int n) const { _Iter t=*this; t-=n; return t; }
        T& operator*() const {
            if (_Myptr >= _Mycont->_Mylast) _invalid_parameter_noinfo();
            return *_Myptr;
        }
    };
    T& back() {
        T* e=_Mylast;
        if (_Myfirst>e) _invalid_parameter_noinfo();
        return *(_Iter(this,e)-1);
    }
};
}
namespace ECBase { class ECString {
public:
    std::wstring text;
    static void __cdecl Format(void*, const wchar_t*, ...);
}; }
namespace Physics { class PhysicsManager {
public:
    static PhysicsManager* Get();
    NxConvexMesh* CreateConvexMesh(void*);
    NxTriangleMesh* CreateTriangleMesh(void*);
    NxClothMesh* CreateClothMesh(void*);
    void ReleaseConvexMesh(NxConvexMesh*);
    void ReleaseTriangleMesh(NxTriangleMesh*);
    void ReleaseClothMesh(NxClothMesh*);
}; }
class CookedStream { public: virtual ~CookedStream(); };
namespace GraphicsStructures {
class PHYToXMLBuilder:public PHYBuilder {
public:
    IXMLDOMDocument* obj4;
    std::vector<IXMLDOMElement*> nodes8;
    int unk14, unk18, unk1C;
    __declspec(noalias) bool CreateElement(void*,void*,void*,void**);
    bool SetAttribute(void*,void*,void*);
    void SetShapeCookedData(void*);
}; }
// FUNCTION: 0x005AD940
void GraphicsStructures::PHYToXMLBuilder::SetShapeCookedData(void* cookedStream) {
    static void* s_VertexData=(void*)L"VertexData";
    static void* s_length=(void*)L"length";
    static void* s_IndexData=(void*)L"IndexData";
    Physics::PhysicsManager* pm=Physics::PhysicsManager::Get();
    unsigned nverts, ntris, vstride, tstride;
    const char* verts;
    const char* tris;
    unsigned char shortIndices;
    switch(unk18) {
    case 4: {
        NxConvexMeshDesc d;
        NxConvexMesh* m=pm->CreateConvexMesh(cookedStream);
        m->saveToDesc(d); pm->ReleaseConvexMesh(m);
        vstride=d.pointStrideBytes; verts=(const char*)d.points; nverts=d.numVertices; tris=(const char*)d.triangles; tstride=d.triangleStrideBytes; shortIndices=(unsigned char)((d.flags>>1)&1); ntris=d.numTriangles;
        break;
    }
    case 5: {
        NxTriangleMeshDesc d;
        NxTriangleMesh* m=pm->CreateTriangleMesh(cookedStream);
        m->saveToDesc(d); pm->ReleaseTriangleMesh(m);
        vstride=d.pointStrideBytes; verts=(const char*)d.points; nverts=d.numVertices; tris=(const char*)d.triangles; tstride=d.triangleStrideBytes; shortIndices=(unsigned char)((d.flags>>1)&1); ntris=d.numTriangles;
        break;
    }
    case 6: {
        NxClothMeshDesc d;
        NxClothMesh* m=pm->CreateClothMesh(cookedStream);
        m->saveToDesc(d); pm->ReleaseClothMesh(m);
        vstride=d.pointStrideBytes; verts=(const char*)d.points; nverts=d.numVertices; tris=(const char*)d.triangles; tstride=d.triangleStrideBytes; shortIndices=(unsigned char)((d.flags>>1)&1); ntris=d.numTriangles;
        break;
    }
    default:return;
    }
    delete (CookedStream*)cookedStream;
    ECBase::ECString tmp;
    std::wstring text;
    for(unsigned i=0;i<nverts;++i) {
        __declspec(align(64)) NxVec3 v(((const float*)verts)[0],((const float*)verts)[1],((const float*)verts)[2]);
        verts+=vstride;
        ECBase::ECString::Format(&tmp,L"%f %f %f\n",(double)v.x,(double)v.y,(double)v.z);
        text.append(tmp.text);
    }
    IXMLDOMElement* element;
    CreateElement(obj4,nodes8.back(),s_VertexData,(void**)&element);
    wchar_t buf[512];
    swprintf(buf,L"%u",nverts);
    SetAttribute(element,s_length,buf);
    BSTR value=SysAllocString(text.c_str());
    element->put_text(value);
    SysFreeString(value);
    text.resize(0);
    if(shortIndices) {
        for(unsigned i=0;i<ntris;++i) {
            unsigned short a=((const unsigned short*)tris)[0];
            unsigned short b=((const unsigned short*)tris)[1];
            unsigned short c=((const unsigned short*)tris)[2];
            tris+=tstride;
            ECBase::ECString::Format(&tmp,L"%hu %hu %hu\n",a,b,c);
            text.append(tmp.text);
        }
    } else {
        for(unsigned i=0;i<ntris;++i) {
            unsigned a=((const unsigned*)tris)[0];
            unsigned b=((const unsigned*)tris)[1];
            unsigned c=((const unsigned*)tris)[2];
            tris+=tstride;
            ECBase::ECString::Format(&tmp,L"%u %u %u\n",a,b,c);
            text.append(tmp.text);
        }
    }
    CreateElement(obj4,nodes8.back(),s_IndexData,(void**)&element);
    value=SysAllocString(text.c_str());
    element->put_text(value);
    SysFreeString(value);
}




