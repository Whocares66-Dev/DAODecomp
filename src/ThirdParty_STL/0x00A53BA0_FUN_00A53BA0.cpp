#include <vector>
#include <algorithm>
// Swaps vector contents between two ranges backward and returns the destination start.
// FUNCTION: 0x00A53BA0
std::vector<int>* FUN_00A53BA0(std::vector<int>* first, std::vector<int>* last, std::vector<int>* dest) {
    while (first != last) std::swap(*--dest, *--last);
    return dest;
}

