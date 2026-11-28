#pragma once
#include <stddef.h>

class Rect
{
  public:
    int x; // +0x0
    int y; // +0x4
    int w; // +0x8
    int h; // +0xC
    bool ContainsPointWithMargin(int *point, int marginX,
                                 int marginY); // 0x0070A9B0
};
typedef char Rect_size_0x10[sizeof(Rect) == 0x10 ? 1 : -1];
