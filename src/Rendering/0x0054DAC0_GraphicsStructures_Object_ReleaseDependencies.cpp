// Isolate the incidental Object declaration while adopting Dependency.
#define Object DependencyObjectHeaderView
#include "GraphicsStructures/Dependency.h"
#undef Object

// The dependency header supplies its own wide-string layout.
#define wstring StandardWideString
#include <vector>
#undef wstring
#include "Graphics/IAnimatable.h"
#include "Graphics/IRenderable.h"

#include "Graphics/IBaseObject.h"
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/Object.h"






// FUNCTION: 0x0054DAC0
void GraphicsStructures::Object::ReleaseDependencies()
{
    ECBase::ECDynArray<Dependency*>& deps = dependencies;
    unsigned count = deps.size();
    unsigned i = 0;
    if (count > 0) {
        do {
            Dependency* d = deps[i];
            // This caller uses the no-argument form of the OnDetached slot.
            typedef void (__thiscall *OnDetachedMethod)(Dependency*);
            (*reinterpret_cast<OnDetachedMethod**>(d))[8](d);
            Graphics::IBaseObject* self = this;
            reinterpret_cast<Object*>(d->target)->UnbindEmittersFromPhysics(self);
            d->Detach();
            ++i;
        } while (i < (unsigned)count);
    }
    dependencies.DeleteAll(false);
}
