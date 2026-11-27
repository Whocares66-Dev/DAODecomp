#include "Animation/AnimationManager.h"
#include "Animation/AnimationTree.h"
#include "Animation/ModelAnimation.h"

template<> unsigned int std::list<void*>::size() const;

// FUNCTION: 0x0080E6E0
void Animation::AnimationManager::GetMemoryFootprint(int* a, int* b)
{
    int subA, subB;
    *a = 0;
    *b = 0;
    *a += sizeof(*this);

    {
        WStringMap<Multithreading::SynchSafePointer<AnimationTree> >::Iterator it;
        for (trees.Begin(it); it.valid; trees.Next(it)) {
            const Multithreading::SynchSafePointer<AnimationTree>& h = trees.Value(it);
            if (h.target != 0) {
                const_cast<Multithreading::SynchSafePointer<AnimationTree>&>(h).Get()->GetMemoryFootprint(
                    reinterpret_cast<unsigned int*>(a), reinterpret_cast<unsigned int*>(b));
            }
        }
    }

    {
        WStringMap<Multithreading::SynchSafePointer<ModelAnimation> >::Iterator it;
        for (animations.Begin(it); it.valid; animations.Next(it)) {
            const Multithreading::SynchSafePointer<ModelAnimation>& h = animations.Value(it);
            if (h.target != 0) {
                const_cast<Multithreading::SynchSafePointer<ModelAnimation>&>(h).Get()->GetMemoryFootprint(a, b);
            }
        }
    }

    if (unk90 != 0) {
        reinterpret_cast<Graphics::IMemoryFootprint*>(unk90)->GetMemoryFootprint(&subA, &subB);
        *a += subA;
        *b += subB;
    }

    *a += static_cast<int>(listA0.size()) * 4;
    int prev = *a;
    *a = prev + static_cast<int>(listB0.size()) * 4;
}
