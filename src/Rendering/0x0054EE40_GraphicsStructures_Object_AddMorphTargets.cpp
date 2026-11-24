#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "GraphicsStructures/Morph.h"
#include "Core/ListQueue.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

// Out of line in the exe (std::list<?>::push_back 0x0054B3E0, clear 0x005484B0).
namespace std {
template<> void list<GraphicsStructures::ObjectNode*>::push_back(GraphicsStructures::ObjectNode* const& value);
template<> void list<GraphicsStructures::ObjectNode*>::clear();
}

// No header of its own yet: the manager's driver accessor (slot 7), kept as on master.
namespace D3DDriver { class D3DGraphicsDriverManager { public: virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void* GetDriver(); static D3DGraphicsDriverManager* Get(); }; }

using namespace GraphicsStructures;

// preset: two ECDynArray<ECString> (+0x00, +0x10), then the blueprint weights (+0x20).
// FUNCTION: 0x0054EE40
bool Object::AddMorphTargets(const ECBase::ECString* name, void* preset)
{
    typedef ECBase::ECDynArray<ECBase::ECString> ParameterArray;
    void* driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetDriver();
    int existing = 1;
    if (!morphRef.IsValid()) {
        morphRef = new Morph(driver);
        morphRef.Get()->AddTargets(preset);
        existing = 0;
    }
    Morph* morph = morphRef.Get();
    _ReadWriteBarrier();
    morph->name = *name;
    morph = morphRef.Get();
    _ReadWriteBarrier();
    morph->unk90 = *static_cast<const ParameterArray*>(preset);
    morph = morphRef.Get();
    morph->unkA0 = static_cast<const ParameterArray*>(preset)[1];
    morphRef.Get()->ApplyMaterialParameters(preset);
    transformsPending = true;
    placeChanged = true;
    Core::ListQueue<ObjectNode*> queue(0);
    ObjectNode* node = rootNode;
    ObjectNode* head = 0;
    while (node) {
        node->blueprint->ApplyMorph(&morphRef, (char*)preset + 0x20, false);
        node->ApplyMorph(morphRef.Get(), 0, existing);
        if (*static_cast<ECBase::ECString*>(node->GetName()) == *static_cast<const ECBase::ECString*>(GetHeadBaseNodeName())) {
            head = node;
        } else {
            for (ObjectNode** i = node->children.Begin(); i != node->children.End(); ++i) queue.push_back(*i);
        }
        node = queue.PopFront();
    }
    if (head) {
        queue.clear();
        for (ObjectNode** i = head->children.Begin(); i != head->children.End(); ++i) queue.push_back(*i);
        while ((node = queue.PopFront()) != 0) {
            node->blueprint->ApplyMorph(&morphRef, (char*)preset + 0x20, true);
            node->ApplyMorph(morphRef.Get(), 0, existing);
            for (ObjectNode** i = node->children.Begin(); i != node->children.End(); ++i) queue.push_back(*i);
        }
        rootNode->UpdateBindPose((void*)Math::Matrix4x4f::GetIdentity());
    }
    return true;
}
