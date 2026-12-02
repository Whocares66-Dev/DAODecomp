#include "NXU/SchemaStream.h"
#include <string.h>
#include <stdlib.h>

void *operator new(unsigned int);

namespace NXU
{
unsigned int nxu_fwrite(void *, unsigned int, unsigned int, NXU_FILE *);
}

namespace NXU
{
unsigned int nxu_fread(void *, unsigned int, unsigned int, NXU_FILE *);
}

namespace NXU
{
const char *getElement(const char *);
}

namespace NXU
{
const char *getGlobalString(const char *);
}

namespace NXU
{
const char *EnumToString(unsigned int);
}

namespace NXU
{
int nxu_fseek(NXU_FILE *, int, int);
}

// From src/ThirdParty_PhysX/0x008B7060_FUN_008B7060.cpp
// FUNCTION: 0x008B7060
__declspec(noinline) void NXU::SchemaStream::FUN_008B7060(int value)
{
    if (count < 32)
    {
        offsets[count] = value;
        ++count;
    }
}

// From src/ThirdParty_PhysX/SchemaStream.cpp
// FUNCTION: 0x008B7150
void NXU::SchemaStream::setCurrentCollection(unsigned int collection)
{
    m_currentCollection = collection;
}

// From src/ThirdParty_PhysX/0x008B7160_NXU_SchemaStream_setCurrentScene.cpp
// FUNCTION: 0x008B7160
void NXU::SchemaStream::setCurrentScene(unsigned int scene)
{
    m_currentScene = scene;
}

// From src/ThirdParty_PhysX/0x008B7170_NXU_SchemaStream_setCurrentShape.cpp
// FUNCTION: 0x008B7170
void NXU::SchemaStream::setCurrentShape(unsigned int shape)
{
    m_currentShape = shape;
}

// From src/ThirdParty_PhysX/0x008B7180_NXU_SchemaStream_setCurrentFluid.cpp
// FUNCTION: 0x008B7180
void NXU::SchemaStream::setCurrentFluid(unsigned int fluid)
{
    m_currentFluid = fluid;
}

// From src/ThirdParty_PhysX/0x008B7190_NXU_SchemaStream_setCurrentCloth.cpp
// FUNCTION: 0x008B7190
void NXU::SchemaStream::setCurrentCloth(unsigned int cloth)
{
    m_currentCloth = cloth;
}

// From src/ThirdParty_PhysX/0x008B7320_NXU_SchemaStream_writeMem.cpp
// FUNCTION: 0x008B7320
void NXU::SchemaStream::writeMem(const void *data, unsigned int size)
{
    if (file && size)
    {
        if (!nxu_fwrite((void *)data, size, 1, file))
            invalidate(this, "Write failure saving NxuStream data");
    }
}

// From src/ThirdParty_PhysX/0x008B7360_NXU_SchemaStream_readMem.cpp
// FUNCTION: 0x008B7360
void NXU::SchemaStream::readMem(const void *data, unsigned int size)
{
    if (file && size)
    {
        if (!nxu_fread((void *)data, size, 1, file))
            invalidate(this, "Read failure loading NxuStream file.");
    }
}

// From src/ThirdParty_PhysX/0x008B7740_NXU_SchemaStream_write.cpp
// FUNCTION: 0x008B7740
void NXU::SchemaStream::write(unsigned char value)
{
    writeMem(&value, 1);
}

// From src/ThirdParty_PhysX/0x008B7A60_NXU_SchemaStream_read.cpp
// FUNCTION: 0x008B7A60
void NXU::SchemaStream::read(unsigned char *param)
{
    readMem(param, 1);
}

// From src/ThirdParty_PhysX/0x008B7B00_NXU_SchemaStream_read.cpp
// FUNCTION: 0x008B7B00
void NXU::SchemaStream::read(NxVec3 *param)
{
    if (swapBytes)
    {
        FUN_008B7AB0((unsigned int *)param);
        FUN_008B7AB0((unsigned int *)((char *)param + 4));
        FUN_008B7AB0((unsigned int *)((char *)param + 8));
    }
    else
    {
        readMem(param, 0xc);
    }
}

// From src/ThirdParty_PhysX/0x008B7ED0_NXU_SchemaStream_load.cpp
// FUNCTION: 0x008B7ED0
void NXU::SchemaStream::load(int *param1, const char *param2, unsigned int param3)
{
    param2 = getElement(param2);
    if (flag9e)
    {
        if (flag9c)
        {
            read(param1);
        }
        else if (schema_2B4)
        {
            return schema_2B4->load(param1, param2, param3);
        }
    }
}

// From src/ThirdParty_PhysX/0x008B7F20_NXU_SchemaStream_load.cpp
// FUNCTION: 0x008B7F20
void NXU::SchemaStream::load(unsigned short *param1, const char *param2, unsigned int param3)
{
    param2 = getElement(param2);
    if (flag9e)
    {
        if (flag9c)
        {
            read(param1);
        }
        else if (schema_2B4)
        {
            return schema_2B4->load(param1, param2, param3);
        }
    }
}

// From src/ThirdParty_PhysX/0x008B7F70_NXU_SchemaStream_load.cpp
// FUNCTION: 0x008B7F70
void NXU::SchemaStream::load(unsigned int *param1, const char *param2, unsigned int param3)
{
    param2 = getElement(param2);
    if (flag9e)
    {
        if (flag9c)
        {
            read(param1);
        }
        else if (schema_2B4)
        {
            return schema_2B4->load(param1, param2, param3);
        }
    }
}

// From src/ThirdParty_PhysX/0x008B8010_NXU_SchemaStream_load.cpp
// FUNCTION: 0x008B8010
void NXU::SchemaStream::load(const char **value, const char *element, unsigned int attribute)
{
    const char *e = getElement(element);
    if (flag9e)
    {
        if (flag9c)
        {
            *value = 0;
            unsigned int size = 0;
            FUN_008B7AB0(&size);
            if (size < 1024 && size)
            {
                char buffer[1024];
                unsigned int count = size + 1;
                memset(buffer, 0, count);
                read(buffer, count);
                *value = getGlobalString(buffer);
            }
        }
        else if (schema_2B4)
            schema_2B4->load(value, e, attribute);
    }
}

// From src/ThirdParty_PhysX/0x008B80E0_NXU_SchemaStream_load.cpp
// FUNCTION: 0x008B80E0
void NXU::SchemaStream::load(NxVec3 *param1, const char *param2, unsigned int param3)
{
    param2 = getElement(param2);
    if (flag9e)
    {
        if (flag9c)
        {
            read(param1);
        }
        else if (schema_2B4)
        {
            return schema_2B4->load(param1, param2, param3);
        }
    }
}

// From src/ThirdParty_PhysX/0x008BB230_NXU_SchemaStream_beginHeader.cpp
// FUNCTION: 0x008BB230
bool NXU::SchemaStream::beginHeader(unsigned int type, unsigned int attr)
{
    bool result = true;
    if (flag9e)
    {
        if (flag9d)
        {
            if (flag9c)
            {
                int pos = ftell();
                FUN_008B7AB0(&header.id);
                FUN_008B7AB0(&header.type);
                FUN_008B7AB0(&header.size);
                FUN_008B7AB0(&header.end);
                if (flag9e && header.isValid())
                {
                    if (depth < 32)
                    {
                        if (header.type == type)
                        {
                            headers[depth] = header;
                            ++depth;
                        }
                        else
                        {
                            result = false;
                            nxu_fseek(file, pos, 0);
                            if (depth)
                                header = headers[depth];
                        }
                    }
                    else
                        invalidate(this, "Header stack overflow.");
                }
                else
                    invalidate(this, "Encountered invalid header ID, file is corrupted");
            }
            else if (schema_2B4)
            {
                result = schema_2B4->beginHeader(type, attr);
            }
        }
        else if (flag9c)
        {
            FUN_008B7060(ftell());
            FUN_008B7790(0xabcdef);
            FUN_008B7790(type);
            FUN_008B7790(0);
            FUN_008B7790(0x1234567);
        }
        else
        {
            if (schema)
                schema->flush();
            const char *name = EnumToString(type) + 3;
            schema = new SchemaBlock(name, this, blocks.size() + 1);
            blocks.pushBack(schema);
        }
    }
    if (!flag9e)
        result = false;
    return result;
}

// From src/ThirdParty_PhysX/0x008BB4D0_NXU_SchemaStream_store.cpp
// FUNCTION: 0x008BB4D0
void NXU::SchemaStream::store(int param1, const char *param2, unsigned int param3)
{
    param2 = getElement(param2);
    if (flag9e)
    {
        if (schema)
        {
            return schema->FUN_008BA160(param1, param2, param3);
        }
        if (flag9c)
        {
            write(param1);
        }
    }
}

// From src/ThirdParty_PhysX/0x008BB520_NXU_SchemaStream_store.cpp
// FUNCTION: 0x008BB520
void NXU::SchemaStream::store(unsigned int param1, const char *param2, unsigned int param3)
{
    param2 = getElement(param2);
    if (flag9e)
    {
        if (schema)
        {
            return schema->FUN_008BA1E0(param1, param2, param3);
        }
        if (flag9c)
        {
            write(param1);
        }
    }
}

// From src/ThirdParty_PhysX/0x008BB5D0_NXU_SchemaStream_store.cpp
// FUNCTION: 0x008BB5D0
void NXU::SchemaStream::store(const char *value, const char *element, bool attribute)
{
    const char *name = getElement(element);
    if (flag9e)
    {
        if (schema)
        {
            schema->FUN_008BA350(value, name, attribute);
            return;
        }
        if (flag9c)
        {
            unsigned int len = 0;
            if (value)
            {
                len = strlen(value);
                if (len >= 1024)
                    len = 0;
            }
            FUN_008B7790(len);
            if (value && len)
                write(value, len + 1);
        }
    }
}

// From src/ThirdParty_PhysX/0x008BB650_NXU_SchemaStream_store.cpp
// FUNCTION: 0x008BB650
void NXU::SchemaStream::store(NxArray<float> *values, const char *type, unsigned int attribute)
{
    const char *element = getElement(type);
    if (flag9e)
    {
        if (schema)
        {
            schema->FUN_008BA3D0(values, element, attribute);
        }
        else if (flag9c)
        {
            unsigned int count = values->end() - values->begin();
            FUN_008B7790(count);
            if (count)
                write(values->begin(), count);
        }
    }
}

// From src/ThirdParty_PhysX/0x008BB6B0_NXU_SchemaStream_store.cpp
// FUNCTION: 0x008BB6B0
void NXU::SchemaStream::store(NxArray<unsigned int> *values, const char *element, unsigned int attribute)
{
    const char *name = getElement(element);
    if (flag9e)
    {
        if (schema)
        {
            schema->FUN_008BA510(values, name, attribute);
        }
        else if (flag9c)
        {
            unsigned int count = values->end() - values->begin();
            FUN_008B7790(count);
            if (count)
                write(values->begin(), count);
        }
    }
}

// From src/ThirdParty_PhysX/0x008BB770_NXU_SchemaStream_store.cpp
// FUNCTION: 0x008BB770
void NXU::SchemaStream::store(NxVec3 *param1, const char *param2, unsigned int param3)
{
    param2 = getElement(param2);
    if (flag9e)
    {
        if (schema)
        {
            return schema->FUN_008BA770(param1, param2, param3);
        }
        if (flag9c)
        {
            write(param1);
        }
    }
}

// From src/ThirdParty_PhysX/0x008BB8F0_NXU_SchemaStream_store.cpp
// FUNCTION: 0x008BB8F0
void NXU::SchemaStream::store(NxArray<NxVec3> *values, const char *element, unsigned int attribute)
{
    element = getElement(element);
    if (flag9e)
    {
        if (schema)
        {
            schema->FUN_008BADE0(values, element, attribute);
        }
        else if (flag9c)
        {
            unsigned int count = values->end() - values->begin();
            FUN_008B7790(count);
            if (count)
                write(values->begin(), count);
        }
    }
}

// From src/ThirdParty_PhysX/0x008BB960_NXU_SchemaStream_store.cpp
// FUNCTION: 0x008BB960
void NXU::SchemaStream::store(NxArray<NxTri> *values, const char *element, unsigned int attribute)
{
    element = getElement(element);
    if (flag9e)
    {
        if (schema)
        {
            schema->FUN_008BAF70(values, element, attribute);
        }
        else if (flag9c)
        {
            unsigned int count = values->end() - values->begin();
            FUN_008B7790(count);
            if (count)
                write(values->begin(), count);
        }
    }
}

// From src/ThirdParty_PhysX/0x008B78F0_FUN_008B78F0.cpp
// FUNCTION: 0x008B78F0
void NXU::SchemaStream::write(const NxVec3 *data, unsigned int count)
{
    if (swapBytes)
    {
        if (count > 0)
        {
            do
            {
                write(const_cast<NxVec3 *>(data));
                data = data + 1;
            } while (--count != 0);
        }
    }
    else
    {
        writeMem(data, count * 12);
    }
}

// Writes a 32-bit value: byte by byte, most significant first, when the
// stream's flag at +0x9f is set; otherwise the raw 4 bytes via writeMem.
namespace NXU
{
}

// From src/ThirdParty_PhysX/0x008B7790_FUN_008B7790.cpp
// FUNCTION: 0x008B7790
void NXU::SchemaStream::FUN_008B7790(unsigned int value)
{
    if (swapBytes)
    {
        unsigned char *b = (unsigned char *)&value;
        write(b[3]);
        write(b[2]);
        write(b[1]);
        write(b[0]);
        return;
        return;
    }
    writeMem(&value, 4);
}

// From src/ThirdParty_PhysX/0x008B7AB0_FUN_008B7AB0.cpp
// FUNCTION: 0x008B7AB0
void NXU::SchemaStream::FUN_008B7AB0(unsigned int *param)
{
    if (swapBytes)
    {
        read(reinterpret_cast<unsigned char *>(param) + 3);
        read(reinterpret_cast<unsigned char *>(param) + 2);
        read(reinterpret_cast<unsigned char *>(param) + 1);
        read(reinterpret_cast<unsigned char *>(param));
        return;
    }
    readMem(param, 4);
}
