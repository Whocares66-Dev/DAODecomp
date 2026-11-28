#include <string.h>
#include <math.h>

namespace NXU
{
class MemoryWriteBuffer
{
  public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void storeBuffer(const void *, unsigned);
    MemoryWriteBuffer &storeDouble(double value);
};
} // namespace NXU
// Writes a double through the buffer's virtual byte writer.

namespace NXU
{

class ImportMemoryReadBuffer
{
  public:
    int unk0;
    unsigned char *cursor; // +0x4
    void readBuffer(void *dst, unsigned int size);
};

} // namespace NXU

/*----------------------------------------------------------------------
                Copyright (c) 2004 Open Dynamics Framework Group
                                        www.physicstools.org
                All rights reserved.

                Redistribution and use in source and binary forms, with or
without modification, are permitted provided that the following conditions are
met:

                Redistributions of source code must retain the above copyright
notice, this list of conditions and the following disclaimer.

                Redistributions in binary form must reproduce the above
copyright notice, this list of conditions and the following disclaimer in the
documentation and/or other materials provided with the distribution.

                Neither the name of the Open Dynamics Framework Group nor the
names of its contributors may be used to endorse or promote products derived
from this software without specific prior written permission.

                THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND
CONTRIBUTORS 'AS IS' AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A
PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE INTEL OR CONTRIBUTORS
BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE
GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF
THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
-----------------------------------------------------------------------*/

class Vector3
{
  public:
    float coordinates[3];
    static Vector3 *Cross(Vector3 *out, const Vector3 *a, const Vector3 *b);
    static void *Scale3(void *out, const float *v, float scale);
};

// FUNCTION: 0x008D8B00
void *Vector3::Scale3(void *out, const float *v, float scale)
{
    Vector3 *product = static_cast<Vector3 *>(out);
    product->coordinates[0] = scale * v[0];
    product->coordinates[1] = v[1] * scale;
    product->coordinates[2] = scale * v[2];
    return out;
}

namespace NXU
{

template <class T> class Array
{
  public:
    T *element;
    int count;
    int array_size;

    __forceinline T &operator[](int i)
    {
        return element[i];
    }
};

class float3
{
  public:
    Vector3 value;
    float3()
    {
    }
};

const float3 &FUN_008D8A80(float3 &out, const float3 &a, const float3 &b);

__forceinline void cross(float3 &out, const float3 &a, const float3 &b)
{
    Vector3::Cross(&out.value, &a.value, &b.value);
}

float3 orth(const float3 &direction);
int FUN_008DA1D0(const float3 *points, int count, const float3 &direction, Array<int> &allow);

const float degreesToRadians = 3.14159265358979323846f / 180.0f;

__forceinline int sampleDirection(const float3 *points, int count, const float3 &direction, Array<int> &allow,
                                  const float3 &u, const float3 &v, float angle)
{
    float3 alongV, alongU, sum, offset, perturbed;
    float s = sinf(degreesToRadians * angle);
    float c = cosf(degreesToRadians * angle);
    return FUN_008DA1D0(
        points, count,
        FUN_008D8A80(
            perturbed, direction,
            *static_cast<const float3 *>(Vector3::Scale3(
                &offset,
                FUN_008D8A80(sum, *static_cast<const float3 *>(Vector3::Scale3(&alongU, u.value.coordinates, s)),
                             *static_cast<const float3 *>(Vector3::Scale3(&alongV, v.value.coordinates, c)))
                    .value.coordinates,
                0.025f))),
        allow);
}

// Finds the furthest allowed vertex and confirms it with neighboring
// directions.

// From src/ThirdParty_PhysX/0x008D8790_FUN_008D8790.cpp
// FUNCTION: 0x008D8790
NXU::MemoryWriteBuffer &NXU::MemoryWriteBuffer::storeDouble(double value)
{
    storeBuffer(&value, 8);
    return *this;
}

// From
// src/ThirdParty_PhysX/0x008D88B0_NXU_ImportMemoryReadBuffer_readBuffer.cpp
// FUNCTION: 0x008D88B0
void NXU::ImportMemoryReadBuffer::readBuffer(void *dst, unsigned int size)
{
    memcpy(dst, this->cursor, size);
    this->cursor += size;
}

// From src/ThirdParty_PhysX/0x008DAAD0_FUN_008DAAD0.cpp
// FUNCTION: 0x008DAAD0
template <class T> int maxdirsterid(const T *points, int count, const T &direction, Array<int> &allow)
{
    int result = -1;
    while (result == -1)
    {
        result = FUN_008DA1D0(points, count, direction, allow);
        if (allow[result] == 3)
            return result;

        T u = orth(direction);
        T v;
        cross(v, u, direction);
        int previous = -1;
        for (float angle = 0.0f; angle <= 360.0f; angle += 45.0f)
        {
            int current = sampleDirection(points, count, direction, allow, u, v, angle);
            if (previous == result && current == result)
            {
                allow[result] = 3;
                return result;
            }
            if (previous != -1 && previous != current)
            {
                int last = previous;
                for (float fine = angle - 40.0f; fine <= angle; fine += 5.0f)
                {
                    int found = sampleDirection(points, count, direction, allow, u, v, fine);
                    if (last == result && found == result)
                    {
                        allow[result] = 3;
                        return result;
                    }
                    last = found;
                }
            }
            previous = current;
        }
        allow[result] = 0;
        result = -1;
    }
    return result;
}

template int maxdirsterid<float3>(const float3 *, int, const float3 &, Array<int> &);

} // namespace NXU
