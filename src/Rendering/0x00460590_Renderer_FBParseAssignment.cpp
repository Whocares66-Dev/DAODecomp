#include "Renderer/FrameBufferEffect.h"
#include <wchar.h>
#include <stdlib.h>
#include <ctype.h>
#include "ECBase/ECString.h"
#include "Renderer/FrameBufferInstruction.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FrameBufferFilter.h"
#include "Renderer/FBIAssignEclipseParameter.h"
#include "Renderer/FBIAssignVector4fFromResource.h"
#include "Renderer/FBIAssignFloat32FromResource.h"
#include "Renderer/FBIAssignFloat32.h"
// the exe sets no cleanup state around this new: its constructor (0x0045D3C0)
// cannot throw (open: was its body visible here, in the original unit?)
#define FBIAssignFloat32ToResource(resource, value) FBIAssignFloat32ToResource(resource, value) throw()
#include "Renderer/FBIAssignFloat32ToResource.h"
#undef FBIAssignFloat32ToResource
#undef FindResource

namespace Renderer
{
struct SurfaceResource : FrameBufferResource
{
    unsigned width, height;
};

void *__cdecl GetPreallocatedResource(int);
bool __cdecl BindTargetToFilter(void *, void *, wchar_t *);

#pragma strict_gs_check(on)
// FUNCTION: 0x00460590
bool __cdecl FBParseAssignment(wchar_t *lhs, FrameBufferFilter *filter, FrameBufferEffect *effect)
{
    ECBase::ECString name(lhs);
    FBFloat32Resource *resource = (Renderer::FBFloat32Resource *)(effect->FindResource(&name));
    wchar_t *token = wcstok(0, L" \t");
    while (!_wcsicmp(token, L"="))
    {
        token = wcstok(0, L" \t");
        if (!token)
            return false;
    }
    if (resource)
    {
        if (!isdigit(*token))
            return false;
        FrameBufferInstruction *ins = (FrameBufferInstruction *)new FBIAssignFloat32ToResource(
            (FBFloat32Resource *)resource, (float)_wtof(token));
        if (ins->enabled)
        {
            filter->AddInstruction(ins);
            return true;
        }
        delete ins;
        return false;
    }
    name.Assign(token);
    resource = (Renderer::FBFloat32Resource *)(effect->FindResource(&name));
    if (resource)
    {
        FrameBufferInstruction *ins = 0;
        switch (resource->kind)
        {
        case 3:
            ins = (FrameBufferInstruction *)new FBIAssignFloat32FromResource(resource, filter, lhs);
            break;
        case 4:
            ins = (FrameBufferInstruction *)new FBIAssignVector4fFromResource(resource, filter, lhs);
            break;
        case 5:
            ins = (FrameBufferInstruction *)new FBIAssignEclipseParameter((EclipseSource *)resource, filter, lhs);
            break;
        case 0:
            return BindTargetToFilter(filter, resource, lhs);
        case 1: {
            int index = ((SurfaceResource *)(void *)resource)->width;
            return BindTargetToFilter(filter, GetPreallocatedResource(index), lhs);
        }
        default:
            return false;
        }
        if (ins)
        {
            if (ins->enabled)
            {
                filter->AddInstruction(ins);
                return true;
            }
            delete ins;
        }
        return false;
    }
    if (isdigit(*token))
    {
        FrameBufferInstruction *ins = (FrameBufferInstruction *)new FBIAssignFloat32(filter, lhs, (float)_wtof(token));
        if (ins->enabled)
        {
            filter->AddInstruction(ins);
            return true;
        }
        delete ins;
        return false;
    }
    unsigned pos = name.find(L'.', 0);
    if (!pos)
        return false;
    ECBase::ECString base = name.CheckedSubstring(0u, pos);
    ECBase::ECString field = name.CheckedSubstring(pos + 1, name.size() - pos - 1);
    resource = (Renderer::FBFloat32Resource *)(effect->FindResource(&base));
    if (!resource || (resource->kind != 0 && resource->kind != 1))
        return false;
    FBFloat32Resource *target = 0;
    switch (resource->kind)
    {
    case 0:
        target = resource;
        break;
    case 1: {
        int index = ((SurfaceResource *)(void *)resource)->width;
        target = (FBFloat32Resource *)GetPreallocatedResource(index);
        break;
    }
    }
    FrameBufferInstruction *ins;
    if (!_wcsicmp(field.c_str(), L"width"))
        ins = (FrameBufferInstruction *)new FBIAssignFloat32(filter, lhs,
                                                             (float)((SurfaceResource *)(void *)target)->width);
    else if (!_wcsicmp(field.c_str(), L"height"))
        ins = (FrameBufferInstruction *)new FBIAssignFloat32(filter, lhs,
                                                             (float)((SurfaceResource *)(void *)target)->height);
    else
        return false;
    if (ins && ins->enabled)
    {
        filter->AddInstruction(ins);
        return true;
    }
    return false;
}
} // namespace Renderer
