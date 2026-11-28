#pragma once
#include <stddef.h>

class PlotRef
{
  public:
    unsigned index;     // +0x0
    unsigned plotIndex; // +0x4
    char words[16];     // +0x8
};
typedef char PlotRef_off_index[offsetof(PlotRef, index) == 0x0 ? 1 : -1];
typedef char PlotRef_off_plotIndex[offsetof(PlotRef, plotIndex) == 0x4 ? 1 : -1];
typedef char PlotRef_off_words[offsetof(PlotRef, words) == 0x8 ? 1 : -1];
