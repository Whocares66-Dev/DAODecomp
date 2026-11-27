#include "EclipseGFxImageInitializationVisitor.h"
#include "gfx/GFxImageResource.h"
#include "Renderer/ScaleformRenderer.h"
#include "Eclipse/IGraphicsInternal.h"

extern Eclipse::IGraphicsInternal *g_graphics;

// FUNCTION: 0x005110B0
void EclipseGFxImageInitializationVisitor::Visit(GFxMovieDef *,
                                                 GFxResource *resource,
                                                 GFxResourceId, const char *) {
  const unsigned int type = resource->GetResourceTypeCode();
  if ((type & GFxResource::RT_TypeCode_Mask) ==
      GFxResource::MakeTypeCode(GFxResource::RT_Image)) {
    GImageInfoBase *image =
        static_cast<GFxImageResource *>(resource)->GetImageInfo();
    image->GetTexture(g_graphics->GetScaleformRenderer());
  }
}
