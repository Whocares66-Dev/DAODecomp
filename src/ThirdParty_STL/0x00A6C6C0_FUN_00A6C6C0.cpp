#include <vector>
struct Elem { int value; };
typedef Elem Element;
// Inserts a range into a vector.
// FUNCTION: 0x00A6C6C0 std::vector<Elem>::_Insert
void force(std::vector<Element>& v, std::vector<Element>::iterator pos, Elem* first, Elem* last) { v.insert(pos, first, last); }
