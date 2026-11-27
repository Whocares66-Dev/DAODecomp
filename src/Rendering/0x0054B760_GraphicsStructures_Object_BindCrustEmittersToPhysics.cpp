#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/CrustHookMap.h"
#include "GraphicsStructures/ObjectNodeCrust.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/Dependency.h"

template<> inline __declspec(noinline) void std::vector<GraphicsStructures::ObjectNode*>::_Tidy() {
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0;
    _Mylast = 0;
    _Myend = 0;
}

template<> inline __declspec(noinline) void std::vector<GraphicsStructures::ObjectNode*>::resize(size_type _Newsize) {
    resize(_Newsize, 0);
}

// FUNCTION: 0x0054B760
bool GraphicsStructures::Object::BindCrustEmittersToPhysics(Object* effectObject) {
    bool bound = false;
    bool result = false;
    CrustHookMap* map = effectObject->GetCrustMap();
    if (map != 0 && map->followedObject != 0) {
        CrustHookMap::Hooks::Iterator it;
        ECBase::ECDynArray<ObjectNode*> nodes(0);
        map->hooks.Begin(it);
        if (it.valid) {
            do {
                unsigned int key = map->hooks.Key(it);
                CrustHookMap::NodeList*& slot = map->hooks.FindValue(key);
                unsigned int count = slot->size();
                CrustHookMap::NodeList* array = slot;
                for (unsigned int i = 0; i < count; ++i) {
                    nodes.resize(0);
                    nodes.ReserveIfAboveSize(20);
                    ObjectNodeCrust* crust = (*array)[i];
                    void* actor = 0;
                    crust->CollectAttachmentEmitters(&nodes);
                    if (nodes.size() != 0) {
                        Dependency* dep = reinterpret_cast<Dependency*>(crust->GetAttachDependency());
                        if (dep != 0 && dep->IsAttachment() && dep->targetNode != 0) {
                            ObjectNode* parent = dep->targetNode->parent;
                            if (parent != 0) {
                                actor = reinterpret_cast<void*>(static_cast<Physics::ISimulatableNode*>(parent)->GetPhysicsActor());
                            }
                        }
                        unsigned int n = nodes.size();
                        for (unsigned int j = 0; j < n; ++j) {
                            ObjectNodeEmitter* emitter = static_cast<ObjectNodeEmitter*>(nodes[j]);
                            ECBase::ECDynArray<EmitterPhysicsBindRule>& rules = emitter->emitterBlueprint->physicsBindRules;
                            for (EmitterPhysicsBindRule* r = rules.Begin(); r != rules.End(); ++r) {
                                if (r->type == 4) {
                                    result |= emitter->BindToPhysicsShapes(actor, r->spawnOnSurface, r->useNormalForVelocity);
                                }
                            }
                        }
                    } else {
                        i = count;
                    }
                }
                map->hooks.Next(it);
            } while (it.valid);
            bound = result;
        }
    }
    return bound;
}
