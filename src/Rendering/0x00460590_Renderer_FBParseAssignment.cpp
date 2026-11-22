#include <wchar.h>
#include <stdlib.h>
#include <ctype.h>

// Keep the library specialization available for layout access. The filter
// header declares the out-of-line std::wstring lifetime functions used here.
#define wstring NativeWideString
#include "ECBase/ECString.h"
#undef wstring
#undef FindResource
#include "Renderer/FrameBufferInstruction.h"
#include "Renderer/FBFloat32Resource.h"

#define vector FilterVector
#define _Vector_iterator FilterIterator
#define ECString FilterString
#define FrameBufferInstruction FilterInstruction
#pragma push_macro("wstring")
#define wstring() unsigned find(wchar_t, unsigned) const; wstring substr(unsigned, unsigned) const; wstring() __pragma(pop_macro("wstring"))
#include "Renderer/FrameBufferFilter.h"
#undef FrameBufferInstruction
#undef ECString
#undef _Vector_iterator
#undef vector
#define std EclipseStrings
#define FrameBufferFilter EclipseFilter
#define FrameBufferInstruction EclipseInstruction
#include "Renderer/FBIAssignEclipseParameter.h"
#undef FrameBufferInstruction
#undef FrameBufferFilter
#undef std

#define FrameBufferInstruction VectorInstruction
#include "Renderer/FBIAssignVector4fFromResource.h"
#undef FrameBufferInstruction

#define FrameBufferInstruction FloatReadInstruction
#define FBFloat32Resource FloatReadResource
#include "Renderer/FBIAssignFloat32FromResource.h"
#undef FBFloat32Resource
#undef FrameBufferInstruction

#define FrameBufferInstruction FloatInstruction
#define FrameBufferFilter FloatFilter
#include "Renderer/FBIAssignFloat32.h"
#undef FrameBufferFilter
#undef FrameBufferInstruction

#define FrameBufferInstruction FloatWriteInstruction
#define FBFloat32Resource FloatWriteResource
#define FBIAssignFloat32ToResource(resource, value) FBIAssignFloat32ToResource(resource, value) throw()
#include "Renderer/FBIAssignFloat32ToResource.h"
#undef FBIAssignFloat32ToResource
#undef FBFloat32Resource
#undef FrameBufferInstruction

namespace Renderer {
struct SurfaceResource : FrameBufferResource { unsigned width, height; };
class FrameBufferEffect { public: FBFloat32Resource* FindResource(void*); };

void* __cdecl GetPreallocatedResource(int);
bool __cdecl BindTargetToFilter(void*,void*,wchar_t*);


static __forceinline const wchar_t* StringData(const std::wstring& text) {
    const std::NativeWideString& layout = reinterpret_cast<const std::NativeWideString&>(text);
    const wchar_t* chars = layout.heap;
    if (layout._Myres < 8) chars = layout.buffer;
    return chars;
}
#pragma strict_gs_check(on)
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
        FrameBufferInstruction* ins = (FrameBufferInstruction*)new FBIAssignFloat32ToResource((FloatWriteResource*)resource,(float)_wtof(token));
        if (ins->enabled) { filter->AddInstruction(ins); return true; }
        delete ins;
        return false;
    }
    ((ECBase::ECString*)&name)->Assign(token);
    resource = effect->FindResource(&name);
    if (resource) {
        FrameBufferInstruction* ins = 0;
        switch(resource->kind) {
        case 3: ins = (FrameBufferInstruction*)new FBIAssignFloat32FromResource(resource,filter,lhs); break;
        case 4: ins = (FrameBufferInstruction*)new FBIAssignVector4fFromResource(resource,filter,lhs); break;
        case 5: ins = (FrameBufferInstruction*)new FBIAssignEclipseParameter((EclipseSource*)resource,(EclipseFilter*)filter,lhs); break;
        case 0: return BindTargetToFilter(filter,resource,lhs);
        case 1: { int index = ((SurfaceResource*)(void*)resource)->width; return BindTargetToFilter(filter,GetPreallocatedResource(index),lhs); }
        default: return false;
        }
        if (ins) {
            if (ins->enabled) { filter->AddInstruction(ins); return true; }
            delete ins;
        }
        return false;
    }
    if (isdigit(*token)) {
        FrameBufferInstruction* ins = (FrameBufferInstruction*)new FBIAssignFloat32((FloatFilter*)filter,lhs,(float)_wtof(token));
        if (ins->enabled) { filter->AddInstruction(ins); return true; }
        delete ins;
        return false;
    }
    unsigned pos = static_cast<const std::wstring&>(name).find(L'.',0);
    if (!pos) return false;
    std::wstring base = static_cast<const std::wstring&>(name).substr(0u,pos);
    std::wstring field = static_cast<const std::wstring&>(name).substr(pos+1,reinterpret_cast<const std::NativeWideString&>(name)._Mysize-pos-1);
    resource = effect->FindResource(&base);
    if (!resource || (resource->kind != 0 && resource->kind != 1)) return false;
    FBFloat32Resource* target = 0;
    switch(resource->kind) {
    case 0: target = resource; break;
    case 1: { int index = ((SurfaceResource*)(void*)resource)->width; target = (FBFloat32Resource*)GetPreallocatedResource(index); break; }

    }
    FrameBufferInstruction* ins;
    if (!_wcsicmp(StringData(field),L"width"))
        ins = (FrameBufferInstruction*)new FBIAssignFloat32((FloatFilter*)filter,lhs,(float)((SurfaceResource*)(void*)target)->width);
    else if (!_wcsicmp(StringData(field),L"height"))
        ins = (FrameBufferInstruction*)new FBIAssignFloat32((FloatFilter*)filter,lhs,(float)((SurfaceResource*)(void*)target)->height);
    else return false;
    if (ins && ins->enabled) { filter->AddInstruction(ins); return true; }
    return false;
}
}

