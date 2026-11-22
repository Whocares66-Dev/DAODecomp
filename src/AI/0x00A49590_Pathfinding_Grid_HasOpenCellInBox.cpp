#include <xmmintrin.h>
namespace Math {
struct __declspec(align(16)) Vector4f {
    union { __m128 v; struct { float x, y, z, w; }; };
};
}

namespace Pathfinding {
class Grid {
public:
    char pad0[0x20];
    int columns;
    int rows;
    unsigned char CellKind(int row, int column);
    float CellHeight(int row, int column);
    int RowOfPoint(float* point);
    int ColumnOfPoint(float* point);
    bool HasOpenCellInBox(Math::Vector4f* boxMin, Math::Vector4f* boxMax, float margin, float heightTolerance);
};
}

// FUNCTION: 0x00A49590
bool Pathfinding::Grid::HasOpenCellInBox(Math::Vector4f* boxMin, Math::Vector4f* boxMax, float margin, float heightTolerance)
{
    Math::Vector4f lo; lo.v = boxMin->v;
    lo.x = lo.x - margin;
    lo.y = lo.y - margin;
    Math::Vector4f hi; hi.v = boxMax->v;
    hi.x = hi.x + margin;
    hi.y = hi.y + margin;

    int row = RowOfPoint(&lo.x);
    int maxRow = rows;
    int row0 = row < (maxRow - 1) ? row : (maxRow - 1);
    row0 = row0 < 0 ? 0 : (row < (maxRow - 1) ? row : (maxRow - 1));
    --maxRow;
    int col = ColumnOfPoint(&lo.x);
    int columnLimit = columns;
    // Preserve the column limit across the two upper-point lookups.
    volatile int maxCol = columnLimit - 1;
    int col0 = col < (columnLimit - 1) ? col : (columnLimit - 1);
    col0 = col0 < 0 ? 0 : (col < (columnLimit - 1) ? col : (columnLimit - 1));
    int rowHi = RowOfPoint(&hi.x);
    int row1 = rowHi < maxRow ? rowHi : maxRow;
    row1 = row1 < 0 ? 0 : (rowHi < maxRow ? rowHi : maxRow);
    int colHi = ColumnOfPoint(&hi.x);
    int columnCap = maxCol;
    int col1 = (colHi < columnCap ? colHi : columnCap) < 0 ? 0 : (colHi < columnCap ? colHi : columnCap);

    if (row0 <= row1 && col0 <= col1) {
        do {
            int c = col0;
            do {
                unsigned char kind = CellKind(row0, c);
                if (kind < 8) {
                    float h = CellHeight(row0, c);
                    if (boxMax->z > h - 1.0 && boxMin->z <= h + heightTolerance) {
                        return true;
                    }
                }
                ++c;
            } while (c <= col1);
            ++row0;
        } while (row0 <= row1);
    }
    return false;
}
