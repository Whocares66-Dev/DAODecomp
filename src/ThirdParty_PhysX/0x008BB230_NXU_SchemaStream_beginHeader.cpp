#ifndef WIN32
#define WIN32
#endif
#include <NxArray.h>
#include <stdlib.h>
void* operator new(unsigned int);
namespace NXU {
class SchemaStream;
struct NXU_FILE;
class SchemaBlock {
public:
    int pad[12];
    SchemaBlock(const char*, SchemaStream*, int) throw();
    void flush();
};
class SchemaHeader {
public:
    unsigned int id, type, size, end;
    bool isValid();
};
class SchemaXML {
public:
    bool beginHeader(unsigned int, unsigned int);
};
const char* EnumToString(unsigned int);
int nxu_fseek(NXU_FILE*, int, int);
class SchemaStream {
public:
    SchemaBlock* block;
    NxArray<SchemaBlock*> blocks;
    NXU_FILE* file;
    int count;
    int offsets[32];
    unsigned char flag9c, flag9d, flag9e, flag9f;
    SchemaHeader header;
    int depth;
    SchemaHeader headers[32];
    SchemaXML* schema;
    int ftell();
    __declspec(noinline) void FUN_008B7060(int value);
    void FUN_008B7790(unsigned int);
    void FUN_008B7AB0(unsigned int*);
    static void invalidate(SchemaStream*, const char*);
    bool beginHeader(unsigned int, unsigned int);
};
}
__declspec(noinline) void NXU::SchemaStream::FUN_008B7060(int value) {
    if (count < 32) { offsets[count] = value; ++count; }
}
// FUNCTION: 0x008BB230
bool NXU::SchemaStream::beginHeader(unsigned int type, unsigned int attr)
{
    bool result = true;
    if (flag9e) {
        if (flag9d) {
            if (flag9c) {
                int pos = ftell();
                FUN_008B7AB0(&header.id);
                FUN_008B7AB0(&header.type);
                FUN_008B7AB0(&header.size);
                FUN_008B7AB0(&header.end);
                if (flag9e && header.isValid()) {
                    if (depth < 32) {
                        if (header.type == type) {
                            headers[depth] = header;
                            ++depth;
                        } else {
                            result = false;
                            nxu_fseek(file, pos, 0);
                            if (depth) header = headers[depth];
                        }
                    } else invalidate(this, "Header stack overflow.");
                } else invalidate(this, "Encountered invalid header ID, file is corrupted");
            } else if (schema) {
                result = schema->beginHeader(type, attr);
            }
        } else if (flag9c) {
            FUN_008B7060(ftell());
            FUN_008B7790(0xabcdef);
            FUN_008B7790(type);
            FUN_008B7790(0);
            FUN_008B7790(0x1234567);
        } else {
            if (block) block->flush();
            const char* name = EnumToString(type) + 3;
            block = new SchemaBlock(name, this, blocks.size()+1);
            blocks.pushBack(block);
        }
    }
    if (!flag9e) result = false;
    return result;
}
