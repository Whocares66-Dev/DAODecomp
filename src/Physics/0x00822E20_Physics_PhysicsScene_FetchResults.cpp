#include "Physics/PhysicsCloth.h"  // verified class header (tools/adopt.py)
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <NxController.h>
#include <NxControllerManager.h>
void __cdecl _invalid_parameter_noinfo();

#include <Multithreading/ScopedLock.h>
#include <Physics/IPhysicsScene.h>
#include <Physics/ISimulatableNode.h>

namespace Physics {
class PhysicsManager {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Lock(bool wait);
    virtual void Unlock();
    static PhysicsManager* Get();
};
}

template<class T> class DefaultSet;

namespace std {
template<class T> struct _Tree_iterator {
    DefaultSet<T>* volatile owner;
    struct Node {
        Node* unk0;
        Node* head;
        Node* unk8;
        T value;
    };
    Node* volatile node;
};

template<class A, class B> struct pair {
    pair();
    A first;
    B second;
};
}

template<class T> class DefaultSet {
public:
    typedef std::pair<std::_Tree_iterator<T>, bool> Iterator;
    T& Begin(Iterator* out);
    T& Next(Iterator* it);
    int unk0;
    typename std::_Tree_iterator<T>::Node* head;
    int size;
    T* defaultValue;

    __forceinline T& Current(Iterator& it) const {
        if (it.second) {
            DefaultSet<T>* owner = it.first.owner;
            if (!owner) {
                _invalid_parameter_noinfo();
            }
            typename std::_Tree_iterator<T>::Node* node = it.first.node;
            if (node == owner->head) {
                _invalid_parameter_noinfo();
            }
            return node->value;
        }
        return *defaultValue;
    }
};

namespace Physics {
class PhysicsActor {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5();
    virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19(); virtual ISimulatableNode* GetOwnerSimulatable();
};

}


namespace Physics {
class PhysicsSceneSimulation : public PhysicsScene {
public:
    Multithreading::Mutex& GetMutex() { return *reinterpret_cast<Multithreading::Mutex*>(pad0 + sizeof(IPhysicsScene)); }

    NxControllerManager* controllerManager;
    char pad1[0x80];
    bool unkAC;
    char pad2[0x23];
    bool unkD0;
    char pad3[3];
    DefaultSet<PhysicsActor*> dynamicActors;
    void FetchResults();
};

// FUNCTION: 0x00822E20
void PhysicsSceneSimulation::FetchResults()
{
    if (nxScene != 0 && unkAC && unkD0) {
        nxScene->fetchResults(NX_RIGID_BODY_FINISHED, true, 0);
        NxReal maxTimestep;
        NxU32 maxIterations;
        NxTimeStepMethod method;
        NxU32 substeps;
        nxScene->getTiming(maxTimestep, maxIterations, method, &substeps);
        if (substeps != 0) {
            controllerManager->updateControllers();
            std::pair<std::_Tree_iterator<PhysicsActor*>, bool> it;
            DefaultSet<PhysicsActor*>* set = &dynamicActors;
            set->Begin(&it);
            while (it.second != false) {
                PhysicsActor* item = dynamicActors.Current(it);
                ISimulatableNode* p = item->GetOwnerSimulatable();
                if (p != 0) {
                    p->MarkPhysicsMoved();
                }
                set->Next(&it);
            }
            for (unsigned int i = 0; i < nxScene->getNbCloths(); ++i) {
                NxCloth* e = nxScene->getCloths()[i];
                if (e) {
                    PhysicsCloth* x = static_cast<PhysicsCloth*>(e->userData);
                    if (x) {
                        ISimulatableNode* owner = reinterpret_cast<ISimulatableNode*>(x->simulatableNode);
                        if (owner) owner->Update();
                    }
                }
            }
        }
        PhysicsManager::Get()->Unlock();
        GetMutex().Unlock();
    }
    Multithreading::ScopedLock lock(&GetMutex(), false);
    lock.Lock(-1);
    unkD0 = false;
}
}
