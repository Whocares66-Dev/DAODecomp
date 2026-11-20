// Candidate for 0x00563FD0 std::_Med3<std::pair<unsigned int,unsigned int>*>. Check: python tools/daocheck.py <this file>
// Same algorithm as VC8 <algorithm>'s _Med3 (sort first, mid, last by pred), with each iter_swap
// written out as a pair temporary: the header's swap compiles to a different schedule.
#include <utility>
#include <iterator>

namespace std {
template<class _RanIt, class _Pr> inline
	void _Med3(_RanIt _First, _RanIt _Mid, _RanIt _Last, _Pr _Pred)
	{	// sort median of three elements to middle
	if (_Pred(*_Mid, *_First))
		{
		typename iterator_traits<_RanIt>::value_type _Tmp = *_Mid;
		*_Mid = *_First;
		*_First = _Tmp;
		}
	if (_Pred(*_Last, *_Mid))
		{
		typename iterator_traits<_RanIt>::value_type _Tmp = *_Last;
		*_Last = *_Mid;
		*_Mid = _Tmp;
		}
	if (_Pred(*_Mid, *_First))
		{
		typename iterator_traits<_RanIt>::value_type _Tmp = *_Mid;
		*_Mid = *_First;
		*_First = _Tmp;
		}
	}
}

// Predicate: only the first field is compared (the bytes compare one dword per element).
struct PairFirstLess {
    bool operator()(const std::pair<unsigned int, unsigned int>& a,
                    const std::pair<unsigned int, unsigned int>& b) const {
        return a.first < b.first;
    }
};

// FUNCTION: 0x00563FD0 std::_Med3<std::pair<unsigned int,unsigned int>*>
template void std::_Med3<std::pair<unsigned int, unsigned int>*, PairFirstLess>(
    std::pair<unsigned int, unsigned int>*, std::pair<unsigned int, unsigned int>*,
    std::pair<unsigned int, unsigned int>*, PairFirstLess);
