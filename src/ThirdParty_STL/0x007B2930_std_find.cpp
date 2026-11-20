// Candidate for 0x007B2930 std::find<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *,SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>.
// Attempt 2: the header's find is a tail jump to _Find (it stays a call under /Ob1); the game's find has
// the _Find loop inline, so write the same loop as find's own body (VC8 xutility/algorithm body shape).

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0x10];
};
typedef Attribute<float, NoMemberLookup, InternalStorage, ObserverNotification> Attr;
// Folded equality: two stack pointer arguments, cdecl.
bool operator==(const Attr& a, const Attr& b);
}

namespace std {
// Same body as VC8 <algorithm> find, with _Find's loop written in place.
template<class _InIt, class _Ty> inline
	_InIt find(_InIt _First, _InIt _Last, const _Ty& _Val)
	{	// find first matching _Val
	for (; _First != _Last; ++_First)
		if (*_First == _Val)
			break;
	return (_First);
	}
}

// FUNCTION: 0x007B2930 std::find<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *,SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>
template SmartData::Attr* std::find(SmartData::Attr*, SmartData::Attr*, const SmartData::Attr&);
