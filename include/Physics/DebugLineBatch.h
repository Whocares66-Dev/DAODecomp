#pragma once
// Drafted by tools/gen_headers.py for Physics::DebugLineBatch: verify and fix; every line is from what matched files prove.
// sizeof 0x3C (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
class IDirect3DDevice9;

namespace Physics {
class DebugLineBatch {
public:
    void Clear();  // 0x0053BA50
    DebugLineBatch(int dev);  // 0x0053BC10
    void Draw(void* materialInstance, void* context);  // 0x0053BA60
    static void __stdcall FillVertexElements(void* out);  // 0x0053BA00
    static Physics::DebugLineBatch* Get();  // 0x0053BD30
    static DebugLineBatch* s_instance;  // 0x00C318E4 (address library ID 100566; Get reads it at 0x0053BD52)
    void GrowBuffer(unsigned int count);  // 0x0053BB40
    void AddLines(unsigned int lineCount, void* vertices, void* colours);  // 0x0053BDB0

    char mutex[32];  // +0x0
    unsigned int vertexStride;  // +0x20 structs.csv
    void* vertexBuffer;  // +0x24
    unsigned int bufferBytes;  // +0x28 structs.csv
    void* cpuBuffer;  // +0x2C
    IDirect3DDevice9* device;  // +0x30 structs.csv
    void* vertexDeclaration;  // +0x34
    unsigned int usedLines;  // +0x38 structs.csv
};
}
typedef char Physics__DebugLineBatch_off_mutex[offsetof(Physics::DebugLineBatch, mutex) == 0x0 ? 1 : -1];
typedef char Physics__DebugLineBatch_off_vertexStride[offsetof(Physics::DebugLineBatch, vertexStride) == 0x20 ? 1 : -1];
typedef char Physics__DebugLineBatch_off_vertexBuffer[offsetof(Physics::DebugLineBatch, vertexBuffer) == 0x24 ? 1 : -1];
typedef char Physics__DebugLineBatch_off_bufferBytes[offsetof(Physics::DebugLineBatch, bufferBytes) == 0x28 ? 1 : -1];
typedef char Physics__DebugLineBatch_off_cpuBuffer[offsetof(Physics::DebugLineBatch, cpuBuffer) == 0x2C ? 1 : -1];
typedef char Physics__DebugLineBatch_off_device[offsetof(Physics::DebugLineBatch, device) == 0x30 ? 1 : -1];
typedef char Physics__DebugLineBatch_off_vertexDeclaration[offsetof(Physics::DebugLineBatch, vertexDeclaration) == 0x34 ? 1 : -1];
typedef char Physics__DebugLineBatch_off_usedLines[offsetof(Physics::DebugLineBatch, usedLines) == 0x38 ? 1 : -1];
typedef char Physics__DebugLineBatch_size[sizeof(Physics::DebugLineBatch) == 0x3C ? 1 : -1];
