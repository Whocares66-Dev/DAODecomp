#pragma once
#include "Math/Matrix4x4f.h"
namespace Umbra
{
// 0x00452F90 passes all sixteen floats to Camera::setCameraToCellMatrix.
class Matrix4x4
{
  public:
    Math::Matrix4x4f::Row row0, row1, row2, row3;
};
} // namespace Umbra
