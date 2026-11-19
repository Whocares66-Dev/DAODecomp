namespace Gff4 {
struct V4 { float x, y, z, w; };
// FUNCTION: 0x00589CB0
V4 CopyFloatVector4At(void* data, int offset)
{
    V4 v;
    v.x = *(float*)((char*)data + offset);
    v.y = *(float*)((char*)data + offset + 4);
    v.z = *(float*)((char*)data + offset + 8);
    v.w = *(float*)((char*)data + offset + 12);
    return v;
}
}
