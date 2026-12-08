#pragma once
// TintFile: the file-name lookup of the tint loaders (the loaders themselves are CAppearance members).
#include "ECBase/ECString.h"
#include "TintBlock.h"

class TintFile
{
  public:
    static ECBase::ECString __cdecl GetFileNameFromGdaRow(
        int row,
        int table);                                      // 0x00748860: hidden result pointer, cdecl, 2 stack args
};
