#pragma once

namespace Graphics
{
// GraphicsDriver surface formats: the index into D3DGraphicsDriver::s_formatToD3D (0x00B2DD70), which every texture,
// volume, cube map and depth surface creation translates to the D3DFORMAT named here. Entries 38 and 39 hold
// D3DFMT_FORCE_DWORD (no format).
enum Format
{
    FormatIndex16 = 0,
    FormatIndex32 = 1,
    FormatR8G8B8 = 2,
    FormatA8R8G8B8 = 3,
    FormatX8R8G8B8 = 4,
    FormatA8 = 5,
    FormatA2B10G10R10 = 6,
    FormatA8B8G8R8 = 7,
    FormatX8B8G8R8 = 8,
    FormatG16R16 = 9,
    FormatA2R10G10B10 = 10,
    FormatA16B16G16R16 = 11,
    FormatL8 = 12,
    FormatL16 = 13,
    FormatA8L8 = 14,
    FormatV8U8 = 15,
    FormatQ8W8V8U8 = 16,
    FormatV16U16 = 17,
    FormatQ16W16V16U16 = 18,
    FormatCxV8U8 = 19,
    FormatX8L8V8U8 = 20,
    FormatA2W10V10U10 = 21,
    FormatDXT1 = 22,
    FormatDXT2 = 23,
    FormatDXT3 = 24,
    FormatDXT4 = 25,
    FormatDXT5 = 26,
    FormatD32 = 27,
    FormatD24S8 = 28,
    FormatD24X8 = 29,
    FormatVertexData = 30,
    FormatR16F = 31,
    FormatG16R16F = 32,
    FormatA16B16G16R16F = 33,
    FormatR32F = 34,
    FormatG32R32F = 35,
    FormatA32B32G32R32F = 36,
    FormatA4R4G4B4 = 37,
    FormatATI2 = 40,
    FormatUnknown = 41
};

// GraphicsDriver index buffer formats: the index into s_indexFormatToD3D (0x00B2DC18), D3DFMT_INDEX16 and
// D3DFMT_INDEX32, as CreateIndexStream translates them.
enum IndexFormat
{
    IndexFormat16 = 0,
    IndexFormat32 = 1
};
} // namespace Graphics
