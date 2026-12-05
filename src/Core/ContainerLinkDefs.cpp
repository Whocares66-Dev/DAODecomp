#include "PCH/CorePCH.h"
#include "Console/ConsoleFunc.h"
#include "Core/ListQueue.h"
#include "Gff4/FlatRef.h"
#include "GraphicsStructures/VertexElemEntry.h"
#include "TwoDimArrayCache.h"
#include "WStringMap.h"
#include "GFxMovieView.h"
#include "GFxResource.h"
#include <vector>

class Command;
class RIMTree;
namespace ECResMan
{
class ResourceSource;
}

template Core::ListQueue<Command *>::~ListQueue();
template Core::ListQueue<ECResMan::ResourceSource *>::~ListQueue();
template Core::ListQueue<TwoDimArrayCache::Entry *>::~ListQueue();
template Core::ListQueue<unsigned int>::~ListQueue();
template Core::ListQueue<void *>::~ListQueue();

template WStringMap<Console::ConsoleFunc *>::~WStringMap();
template WStringMap<GPtr<GFxMovieView> >::~WStringMap();
template WStringMap<GPtr<GFxResource> >::~WStringMap();
template WStringMap<Gff4::FlatRef>::~WStringMap();
template WStringMap<RIMTree *>::~WStringMap();
template WStringMap<int>::~WStringMap();
template WStringMap<void *>::~WStringMap();

// 0x0087EBD0 is folded with std::vector<ECInput::Event>::push_back (annotated in RawInputWin32.cpp).
template <>
void std::vector<GraphicsStructures::VertexElemEntry>::push_back(const GraphicsStructures::VertexElemEntry &_Val)
{
    if (size() < capacity())
    {
        _Mylast = _Ufill(_Mylast, 1, _Val);
    }
    else
    {
        insert(end(), _Val);
    }
}
