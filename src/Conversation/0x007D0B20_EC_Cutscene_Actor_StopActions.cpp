// The shared Actor declaration omits StopActions; add its declaration only.
#define SnapToWalkmesh(position) SnapToWalkmesh(position); void StopActions()
#define player player; int pad154[(0x518 - 0x154) / 4]; ECBase::ECDynArray<Action*> actions
#include "EC/Cutscene/Actor/Action.h"
#undef player
#undef SnapToWalkmesh

// This instantiation uses the original checked vector access.
namespace std {
template<> __forceinline unsigned int vector<EC::Cutscene::Actor::Action*>::size() const
{
    if (!_Myfirst) return 0;
    return (unsigned int)(_Mylast - _Myfirst);
}
template<> __forceinline EC::Cutscene::Actor::Action*& vector<EC::Cutscene::Actor::Action*>::operator[](unsigned int i)
{
    if (!(i < size())) _invalid_parameter_noinfo();
    return _Myfirst[i];
}
}

// FUNCTION: 0x007D0B20
void EC::Cutscene::Actor::StopActions()
{
    unsigned int i = 0; while (i < actions.size()) { actions[i]->Stop(); ++i; }
}

