#include <algorithm>
#include "Graphics/IRenderable.h"
#include "Renderer/TransformDistanceLess.h"

// The median helper receives a sixteen-byte stack value and copies only xyz.
struct MedianDistancePredicate : Renderer::TransformDistanceLess {
    int unused;
    MedianDistancePredicate(const MedianDistancePredicate& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

namespace std {
template<> void _Median(Graphics::IRenderable**, Graphics::IRenderable**, Graphics::IRenderable**, MedianDistancePredicate);

// FUNCTION: 0x0045BF00 std::_Unguarded_partition<Graphics::IRenderable**,Renderer::TransformDistanceLess>
template<>
	pair<Graphics::IRenderable**, Graphics::IRenderable**> _Unguarded_partition(Graphics::IRenderable** _First, Graphics::IRenderable** _Last,
		Renderer::TransformDistanceLess _Pred)
	{	// partition [_First, _Last), using _Pred
	Graphics::IRenderable** _Mid = _First + (_Last - _First) / 2;
	_Median(_First, _Mid, _Last - 1, reinterpret_cast<const MedianDistancePredicate&>(_Pred));
	Graphics::IRenderable** _Pfirst = _Mid;
	Graphics::IRenderable** _Plast = _Pfirst + 1;

	while (_First < _Pfirst
		&& !_Pred(reinterpret_cast<Transformable*>(*(_Pfirst - 1)), reinterpret_cast<Transformable*>(*_Pfirst))
		&& !_Pred(reinterpret_cast<Transformable*>(*_Pfirst), reinterpret_cast<Transformable*>(*(_Pfirst - 1))))
		--_Pfirst;
	while (_Plast < _Last
		&& !_Pred(reinterpret_cast<Transformable*>(*_Plast), reinterpret_cast<Transformable*>(*_Pfirst))
		&& !_Pred(reinterpret_cast<Transformable*>(*_Pfirst), reinterpret_cast<Transformable*>(*_Plast)))
		++_Plast;

	Graphics::IRenderable** _Gfirst = _Plast;
	Graphics::IRenderable** _Glast = _Pfirst;

	for (; ; )
		{	// partition
		for (; _Gfirst < _Last; ++_Gfirst)
			if (_Pred(reinterpret_cast<Transformable*>(*_Pfirst), reinterpret_cast<Transformable*>(*_Gfirst)))
				;
			else if (_Pred(reinterpret_cast<Transformable*>(*_Gfirst), reinterpret_cast<Transformable*>(*_Pfirst)))
				break;
			else
				std::iter_swap(_Plast++, _Gfirst);
		for (; _First < _Glast; --_Glast)
			if (_Pred(reinterpret_cast<Transformable*>(*(_Glast - 1)), reinterpret_cast<Transformable*>(*_Pfirst)))
				;
			else if (_Pred(reinterpret_cast<Transformable*>(*_Pfirst), reinterpret_cast<Transformable*>(*(_Glast - 1))))
				break;
			else
				std::iter_swap(--_Pfirst, _Glast - 1);
		if (_Glast == _First && _Gfirst == _Last)
			return (pair<Graphics::IRenderable**, Graphics::IRenderable**>(_Pfirst, _Plast));

		if (_Glast == _First)
			{	// no room at bottom, rotate pivot upward
			if (_Plast != _Gfirst)
				std::iter_swap(_Pfirst, _Plast);
			++_Plast;
			std::iter_swap(_Pfirst++, _Gfirst++);
			}
		else if (_Gfirst == _Last)
			{	// no room at top, rotate pivot downward
			if (--_Glast != --_Pfirst)
				std::iter_swap(_Glast, _Pfirst);
			std::iter_swap(_Pfirst, --_Plast);
			}
		else
			std::iter_swap(_Gfirst++, --_Glast);
		}
	}

}
