#pragma once
#ifndef WIN32
#define WIN32
#endif
#include <NxArray.h>
#include <NxVec3.h>
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include <NxQuat.h>
#include <NxPlane.h>

namespace NXU
{
struct NXU_FILE;
class SchemaStream;
class SchemaClass;
class NxTri
{
  public:
    unsigned int a, b, c;
};
class SchemaHeader
{
  public:
    unsigned int id, type, size, end;
    bool isValid();
};
class SchemaXML
{
  public:
    char pad_0[8];
    SchemaClass *mSearch; // +0x8: the class being read (load reads it)
    void load(NxQuat &, const char *, bool);
    void load(NxPlane &, const char *, bool);
    void load(int *, const char *, unsigned int);
    void load(unsigned short *, const char *, unsigned int);
    void load(unsigned int *, const char *, unsigned int);
    void load(NxVec3 *, const char *, unsigned int);
    void load(const char **, const char *, unsigned int);
    bool beginHeader(unsigned int, unsigned int);
};
class SchemaBlock
{
  public:
    int pad[10];
    int mDepth;
    bool mFlushed;
    void __cdecl add(bool attribute, const char *format, ...); // 0x008B90A0
    void store(const NxMat33 &, const char *, bool);
    void store(const NxMat34 &, const char *, bool);
    void store(const NxBounds3 &, const char *, bool);
    void store(const NxQuat &, const char *, bool);
    SchemaBlock(const char *, SchemaStream *, int) throw();
    void flush();
    void FUN_008BA160(int, const char *, unsigned int);
    void FUN_008BA1E0(unsigned int, const char *, unsigned int);
    void FUN_008BA770(NxVec3 *, const char *, unsigned int);
    void FUN_008BA350(const char *, const char *, bool); // 0x008BA350
    void FUN_008BA3D0(NxArray<float> *, const char *, unsigned int);
    void FUN_008BA510(NxArray<unsigned int> *, const char *, unsigned int);
    void FUN_008BADE0(NxArray<NxVec3> *, const char *, unsigned int);
    void FUN_008BAF70(NxArray<NxTri> *, const char *, unsigned int);
};
class SchemaStream
{
  public:
    void setCurrentCollection(unsigned int);
    void setCurrentScene(unsigned int);
    void setCurrentShape(unsigned int);
    void setCurrentFluid(unsigned int);
    void setCurrentCloth(unsigned int);
    static void invalidate(SchemaStream *, const char *);
    __declspec(noinline) void writeMem(const void *, unsigned int);
    __declspec(noinline) void readMem(const void *, unsigned int);
    __declspec(noinline) void write(unsigned char);
    void read(char *, unsigned int);
    void write(const char *, unsigned int);
    void write(int);
    void write(unsigned int);
    void write(NxVec3 *);
    __declspec(noinline) void read(unsigned char *);
    void read(int *);
    void read(unsigned short *);
    void read(unsigned int *);
    __declspec(noinline) void read(NxVec3 *);
    void FUN_008B7AB0(unsigned int *);
    int ftell();
    __declspec(noinline) void FUN_008B7060(int);
    void FUN_008B7790(unsigned int);
    bool beginHeader(unsigned int, unsigned int);
    void load(int *, const char *, unsigned int);
    void load(unsigned short *, const char *, unsigned int);
    void load(unsigned int *, const char *, unsigned int);
    void load(NxVec3 *, const char *, unsigned int);
    void load(const char **, const char *, unsigned int);
    void store(int, const char *, unsigned int);
    void store(unsigned int, const char *, unsigned int);
    void store(NxVec3 *, const char *, unsigned int);
    void store(const char *, const char *, bool);
    void store(NxArray<float> *, const char *, unsigned int);
    void write(const float *, unsigned int);
    void store(NxArray<unsigned int> *, const char *, unsigned int);
    void write(const unsigned int *, unsigned int);
    void store(NxArray<NxVec3> *, const char *, unsigned int);
    void write(const NxVec3 *, unsigned int);
    void store(NxArray<NxTri> *, const char *, unsigned int);
    void write(const NxTri *, unsigned int);
    SchemaBlock *schema; // Current output block, +0x0.
    NxArray<SchemaBlock *> blocks;
    NXU_FILE *file;
    int count;
    int offsets[32];
    unsigned char flag9c, flag9d, flag9e, swapBytes;
    SchemaHeader header;
    int depth;
    SchemaHeader headers[32];
    SchemaXML *schema_2B4;
    unsigned int m_currentCollection;
    unsigned int m_currentScene;
    unsigned int unk2C0, unk2C4;
    unsigned int m_currentShape;
    unsigned int m_currentCloth;
    unsigned int m_currentFluid;
};
} // namespace NXU
