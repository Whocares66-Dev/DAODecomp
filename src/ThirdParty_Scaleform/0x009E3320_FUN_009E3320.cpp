struct VertexXY16iC32 { short x, y; unsigned color; };
class GFxVertexInterface_XY16iC32 {
public:
    void FUN_009E3320(VertexXY16iC32* vertex, float x, float y, unsigned color);
};
// Converts coordinates and writes a colored vertex.
// FUNCTION: 0x009E3320
void GFxVertexInterface_XY16iC32::FUN_009E3320(VertexXY16iC32* vertex, float x, float y, unsigned color)
{
    vertex->x = (short)x;
    vertex->y = (short)y;
    vertex->color = color;
}
