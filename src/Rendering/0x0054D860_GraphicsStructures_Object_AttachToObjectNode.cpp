// Candidate for 0x0054D860 GraphicsStructures::Object::AttachToObjectNode.
#include "Math/VectorUA4f.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Dependency.h"

namespace GraphicsStructures {
class ObjectNodeEmitter {
public:
    void UpdateMotionFrames(bool b);
};
}

// FUNCTION: 0x0054D860
bool GraphicsStructures::Object::AttachToObjectNode(Object* targetObject, ObjectNode* targetNode, const ECBase::ECString* nodeName, const Math::VectorUA4f* offsetTranslation, const Math::VectorUA4f* offsetRotation)
{
    if (targetObject == 0) return false;
    if (targetNode == 0) return false;
    if (nodeName->empty()) return false;
    {
        unsigned i = 0;
        bool foundTarget = false;
        ECBase::ECDynArray<Dependency*>* array = &dependencies;
        unsigned int count = array->size();
        Dependency* attach = 0;
        bool reusedAttachment = false;
        do {
            if (i >= count) break;
            Dependency* __restrict d = (*array)[i];
            Dependency* value = d;
            if (d->IsAttachment() && d->target == targetObject) {
                foundTarget = true;
                if (d->targetNode != targetNode) {
                    d->OnDetached();
                    d->Detach();
                    array->RemoveValue(value);
                    delete d;
                } else {
                    attach = d;
                    d->appliedThisFrame = false;
                    reusedAttachment = true;
                }
            }
            ++i;
        } while (!foundTarget);
        if (attach == 0) {
            ObjectAttachDependency* created = new ObjectAttachDependency(this);
            attach = created;
            created->Initialize(targetObject, targetNode, nodeName);
            array->push_back(attach);
            created->OnAttached();
        }
        if (offsetTranslation != 0) {
            if (((ObjectAttachDependency* volatile&)attach)->IsObjectAttachment()) {
                ((ObjectAttachDependency* volatile&)attach)->SetOffsetTranslation(offsetTranslation);
            }
        }
        if (offsetRotation != 0) {
            if (((ObjectAttachDependency* volatile&)attach)->IsObjectAttachment()) {
                ((ObjectAttachDependency* volatile&)attach)->SetOffsetRotation(Math::VectorUA4f(*offsetRotation));
            }
        }
        transformsPending = true;
        EnsureTransformsUpdated();
        if (!reusedAttachment) {
            for (unsigned int k = 0; k < emitters.size(); ++k) {
                emitters[k]->UpdateMotionFrames(true);
            }
        }
        targetObject->BindEmittersToPhysics(this);
        return true;
    }
}
