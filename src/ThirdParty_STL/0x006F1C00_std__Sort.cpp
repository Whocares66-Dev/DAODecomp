#include <algorithm>
struct CodexEntry;
struct CodexEntryNameLess { int value; bool operator()(CodexEntry*, CodexEntry*) const; };
// FUNCTION: 0x006F1C00 std::_Sort
template void std::_Sort(CodexEntry**, CodexEntry**, int, CodexEntryNameLess);
