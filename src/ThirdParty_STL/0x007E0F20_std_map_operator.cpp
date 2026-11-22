#include <map>
#include <list>
namespace Core { template<class T> struct ListQueue { std::list<T> list0; int extra; ListQueue(int = 0); ListQueue(const ListQueue&); }; }
class CutscenePlayer { public: typedef Core::ListQueue<int> ActorDependencyList; };
// FUNCTION: 0x007E0F20 std::map<unsigned int,Core::ListQueue<int>>::operator[]
template class std::map<unsigned int,CutscenePlayer::ActorDependencyList>;
