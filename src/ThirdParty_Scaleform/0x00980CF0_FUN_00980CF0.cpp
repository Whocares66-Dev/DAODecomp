// Stand-in for the unidentified Scaleform object layout: only the compared word is known.
struct CompareThing { int value; bool operator!=(const CompareThing& other) const; };
bool CompareThing::operator!=(const CompareThing& other) const { return value != other.value; }
// FUNCTION: 0x00980CF0 CompareThing::operator!=
