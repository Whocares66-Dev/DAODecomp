#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"

struct MapObject;
struct unk_ptr;

// These destructor specializations are supplied out of line by the game.
namespace std {
template<> basic_string<wchar_t>::~basic_string();
template<> void vector<void*>::_Tidy() throw();
struct WorldMapVectorCleanup : vector<void*> {
    using vector<void*>::_Tidy;
};
template<> __forceinline vector<MapObject*>::~vector() {
    ((WorldMapVectorCleanup*)this)->_Tidy();
}
}



#include "WorldMap.h"


// FUNCTION: 0x00701690
WorldMap::~WorldMap()
{
    ((ECBase::ECDynArray<unk_ptr>*)&maps)->DeleteAllVirtual(0);
}
