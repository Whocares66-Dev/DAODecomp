#pragma once
#include "Math/Matrix4x4f.h"
#include <d3d9.h>
#include <string.h>

namespace Umbra
{
// 0x00452F90 passes all sixteen floats to Camera::setCameraToCellMatrix.
class Matrix4x4
{
  public:
    // SetCamera (0x008775A0) submits the projection directly to D3D without transposition.
    union {
        struct
        {
            Math::Matrix4x4f::Row row0, row1, row2, row3;
        };
        D3DMATRIX d3d;
    };
};
} // namespace Umbra

namespace Renderer
{
// The caller supplies the transform in Umbra's row order.
inline Umbra::Matrix4x4 ToUmbraMatrix(const Math::Matrix4x4f &source)
{
    Umbra::Matrix4x4 result;
    memcpy(&result, &source, sizeof(result));
    return result;
}
} // namespace Renderer
