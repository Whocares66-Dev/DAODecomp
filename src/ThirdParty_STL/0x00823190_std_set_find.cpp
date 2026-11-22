#include <set>
#include <utility>

namespace Physics { class PhysicsActor; }

namespace Core {
template<class T>
class DefaultSet {
public:
    typedef std::pair<typename std::set<T>::iterator, bool> Result;
    Result find(const T& key);

private:
    std::set<T> set;
    T* defaultValue;
};

template<class T>
typename DefaultSet<T>::Result DefaultSet<T>::find(const T& key)
{
    Result result;
    result.first = set.find(key);
    if (result.first != set.end())
        result.second = true;
    return result;
}
}

typedef Physics::PhysicsActor* Actor;
typedef std::set<Actor>::_Mybase ActorTree;
typedef Core::DefaultSet<Actor>::Result ActorResult;

// The pair constructor and the inner tree lookup are out of line.
template __declspec(noinline) ActorResult::pair();
template __declspec(noinline) ActorTree::iterator ActorTree::find(Actor const&);

// FUNCTION: 0x00823190 Core::DefaultSet<Physics::PhysicsActor*>::find
template ActorResult Core::DefaultSet<Actor>::find(Actor const&);
