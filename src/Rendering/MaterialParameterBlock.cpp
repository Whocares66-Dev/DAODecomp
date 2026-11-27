#include "Graphics/MaterialParameterBlock.h"
#include "Graphics/MaterialPass.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/MaterialParam.h"
#include <string.h>

template <>
void std::vector<Graphics::MaterialParameterBlock::Range>::push_back(
    const Graphics::MaterialParameterBlock::Range &);

// FUNCTION: 0x00504470
void Graphics::MaterialParameterBlock::UploadConstantRanges(
    GraphicsDriver *device) {
  const unsigned int count = ranges.InlineSize();
  unsigned int i = 0;
  if (count > i) {
    do {
      Range *range = ranges.GetOrDefault(i);
      device->SetShaderConstants(
          range->startRegister,
          reinterpret_cast<void *>(range->slotOffset * 16 + parameterOffset +
                                   reinterpret_cast<unsigned int>(
                                       MaterialPass::s_parameterPoolBlock)),
          range->count, range->vertexStage, range->floatFlag);
      i++;
    } while (i < count);
  }
}

// FUNCTION: 0x00504DD0
void Graphics::MaterialParameterBlock::AddRange(unsigned int slotOffset,
                                                unsigned int startRegister,
                                                unsigned int count,
                                                unsigned char floatFlag,
                                                unsigned char vertexStage) {
  Range range;
  range.slotOffset = slotOffset;
  range.startRegister = startRegister;
  range.count = count;
  // Callers pass the two Boolean representations as bytes.
  memcpy(&range.vertexStage, &vertexStage, sizeof(range.vertexStage));
  memcpy(&range.floatFlag, &floatFlag, sizeof(range.floatFlag));
  ranges.push_back(range);
}

// FUNCTION: 0x00504E10
void Graphics::MaterialParameterBlock::Reset() {
  parameterOffset = -1;
  ranges.Clear(false);
  owner = 0;
}

// FUNCTION: 0x00505F00
void Graphics::MaterialParameterBlock::Allocate(unsigned int registers) {
  parameterOffset = MaterialPass::AllocParameterBytes(registers << 4);
}

namespace {
__forceinline void CopyRange(const Graphics::MaterialParameterBlock *block,
                             const unsigned short &offset,
                             const unsigned short &count, const void *data,
                             unsigned int bytes) {
  memcpy(reinterpret_cast<void *>(
             (offset << 4) + block->parameterOffset +
             reinterpret_cast<unsigned int>(
                 Graphics::MaterialPass::s_parameterPoolBlock)),
         data,
         bytes < static_cast<unsigned int>(count << 4)
             ? bytes
             : static_cast<unsigned int>(count << 4));
}
} // namespace

// FUNCTION: 0x0050FB30
void Graphics::MaterialParameterBlock::WriteParameter(void *param, void *src,
                                                      unsigned int bytes) {
  const MaterialParam *parameter = static_cast<const MaterialParam *>(param);
  if (parameter->unk8 != 0) {
    CopyRange(this, parameter->s10, parameter->s14, src, bytes);
  }
  if (parameter->unkC != 0) {
    CopyRange(this, parameter->s16, parameter->s1A, src, bytes);
  }
}

// From
// src/Rendering/0x0050FBC0_Graphics_MaterialParameterBlock_WriteFloatParameter.cpp
// FUNCTION: 0x0050FBC0
void Graphics::MaterialParameterBlock::WriteFloatParameter(void *param,
                                                           void *src) {
  WriteParameter(param, src, 4);
}

// From
// src/Rendering/0x0050FEB0_Graphics_MaterialParameterBlock_WriteVector4Parameter.cpp
// FUNCTION: 0x0050FEB0
void Graphics::MaterialParameterBlock::WriteVector4Parameter(void *param,
                                                             const void *data) {
  WriteParameter(param, (void *)data, 0x10);
}
