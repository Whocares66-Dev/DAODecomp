#include <wchar.h>
#include <stdlib.h>
#include <ctype.h>
namespace std { class wstring { public: int pad; wchar_t buf[8]; unsigned size, capacity; wstring(const wchar_t*); ~wstring(); unsigned find(wchar_t,unsigned) const; wstring substr(unsigned,unsigned) const; const wchar_t* c_str() const { const wchar_t* p = *(wchar_t* const*)buf; if (capacity < 8) p = buf; return p; } }; }
namespace ECBase { class ECString { public: ECString* Assign(const wchar_t*); }; }
namespace Renderer {
class FrameBufferInstruction { public: virtual ~FrameBufferInstruction(); bool enabled; };
class FrameBufferFilter { public: void AddInstruction(void*); };
class FBFloat32Resource { public: int pad, type; char pad8[0x24]; unsigned width,height; };
class FrameBufferEffect { public: FBFloat32Resource* FindResource(void*); };
class FBIAssignFloat32ToResource : public FrameBufferInstruction { public: FBIAssignFloat32ToResource(FBFloat32Resource*,float) throw(); int a,b,c; };
class FBIAssignFloat32 : public FrameBufferInstruction { public: FBIAssignFloat32(FrameBufferFilter*,const wchar_t*,float); int a,b,c; };
class FBIAssignFloat32FromResource : public FrameBufferInstruction { public: FBIAssignFloat32FromResource(void*,void*,const wchar_t*); int a,b,c; };
class FBIAssignVector4fFromResource : public FrameBufferInstruction { public: FBIAssignVector4fFromResource(void*,void*,const wchar_t*); int a,b,c; };
class EclipseSource;
class FBIAssignEclipseParameter : public FrameBufferInstruction { public: FBIAssignEclipseParameter(EclipseSource*,FrameBufferFilter*,wchar_t*); int a,b,c; };
void* __cdecl GetPreallocatedResource(int);
bool __cdecl BindTargetToFilter(void*,void*,wchar_t*);
// FUNCTION: 0x00460590
bool __cdecl FBParseAssignment(wchar_t* lhs, FrameBufferFilter* filter, FrameBufferEffect* effect) {
    std::wstring name(lhs);
    FBFloat32Resource* resource = effect->FindResource(&name);
    wchar_t* token = wcstok(0,L" \t");
    while (!_wcsicmp(token,L"=")) {
        token = wcstok(0,L" \t");
        if (!token) return false;
    }
    if (resource) {
        if (!isdigit(*token)) return false;
        FrameBufferInstruction* ins = new FBIAssignFloat32ToResource(resource,(float)_wtof(token));
        if (ins->enabled) { filter->AddInstruction(ins); return true; }
        delete ins;
        return false;
    }
    ((ECBase::ECString*)&name)->Assign(token);
    resource = effect->FindResource(&name);
    if (resource) {
        FrameBufferInstruction* ins = 0;
        switch(resource->type) {
        case 3: ins = new FBIAssignFloat32FromResource(resource,filter,lhs); break;
        case 4: ins = new FBIAssignVector4fFromResource(resource,filter,lhs); break;
        case 5: ins = new FBIAssignEclipseParameter((EclipseSource*)resource,filter,lhs); break;
        case 0: return BindTargetToFilter(filter,resource,lhs);
        case 1: { int index = resource->width; return BindTargetToFilter(filter,GetPreallocatedResource(index),lhs); }
        default: return false;
        }
        if (ins) {
            if (ins->enabled) { filter->AddInstruction(ins); return true; }
            delete ins;
        }
        return false;
    }
    if (isdigit(*token)) {
        FrameBufferInstruction* ins = new FBIAssignFloat32(filter,lhs,(float)_wtof(token));
        if (ins->enabled) { filter->AddInstruction(ins); return true; }
        delete ins;
        return false;
    }
    unsigned pos = name.find(L'.',0);
    if (!pos) return false;
    std::wstring base = name.substr(0,pos);
    std::wstring field = name.substr(pos+1,name.size-pos-1);
    resource = effect->FindResource(&base);
    if (!resource || (resource->type != 0 && resource->type != 1)) return false;
    FBFloat32Resource* target = 0;
    switch(resource->type) {
    case 0: target = resource; break;
    case 1: { int index = resource->width; target = (FBFloat32Resource*)GetPreallocatedResource(index); break; }

    }
    FrameBufferInstruction* ins;
    if (!_wcsicmp(field.c_str(),L"width"))
        ins = new FBIAssignFloat32(filter,lhs,(float)target->width);
    else if (!_wcsicmp(field.c_str(),L"height"))
        ins = new FBIAssignFloat32(filter,lhs,(float)target->height);
    else return false;
    if (ins && ins->enabled) { filter->AddInstruction(ins); return true; }
    return false;
}
}
