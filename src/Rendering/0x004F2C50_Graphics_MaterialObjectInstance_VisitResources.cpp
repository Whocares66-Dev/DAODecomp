#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/Texture.h"

// FUNCTION: 0x004F2C50
void Graphics::MaterialObjectInstance::VisitResources(void* sink)
{
    if (materialObject.target)
        materialObject.Get()->CollectResourceFootprint(sink);
    if (semantic)
        semantic->NotifyPasses(sink);
    if (semanticOverride.first)
        semanticOverride.first->NotifyPasses(sink);
    MaterialObjectInstance* instance = inst44;
    if (instance)
        instance->VisitResources(sink);
    // the texture map walked as Map<unsigned int,RefHandle>'s Begin/Value/Next do it, inline, with an iterator whose
    // valid byte is left unset until the walk starts
    typedef std::map<unsigned int, Multithreading::SynchSafePointer<int> > Tree;
    struct { Tree::const_iterator it; bool valid; } i;
    const Tree* map = &textureParameters;
    if (map->size()) {
        i.it = map->begin();
        i.valid = true;
        do {
            if ((i.valid ? const_cast<Multithreading::SynchSafePointer<int>&>(i.it->second) : textureParameters.defaultValue.ptr).target) {
                Texture* texture = (Texture*)(i.valid ? const_cast<Multithreading::SynchSafePointer<int>&>(i.it->second) : textureParameters.defaultValue.ptr).Get();
                texture->CollectResourceFootprint((int)sink);
            }
            if (!i.valid)
                break;
            ++i.it;
        } while (i.it != static_cast<const Tree&>(textureParameters).end() && i.valid);
    }
}
