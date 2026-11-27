#include "D3DDriver/D3DVertexShader.h"
#include "D3DDriver/ShaderConstantTable.h"
class ID3DXConstantTable {
public:
  virtual long __stdcall QueryInterface(void *, void **);
  virtual unsigned long __stdcall AddRef();
  virtual unsigned long __stdcall Release();
};
long __stdcall D3DXGetShaderConstantTable(const unsigned long *,
                                          ID3DXConstantTable **);
long __stdcall D3DXCompileShaderFromFileW(const wchar_t *, const void *, void *,
                                          const char *, const char *,
                                          unsigned long, ID3DXBuffer **,
                                          ID3DXBuffer **,
                                          ID3DXConstantTable **);
void *__cdecl memcpy(void *, const void *, size_t);
// From src/Rendering/0x008740D0_D3DDriver_D3DVertexShader_OnDeviceReset.cpp
// FUNCTION: 0x008740D0
void D3DDriver::D3DVertexShader::OnDeviceReset(IDirect3DDevice9 *device) {
  if (lost != 0) {
    lost = 0;
    this->device = device;
    device->CreateVertexShader((const unsigned long *)bytecodeCopy, &shader);
  }
}

// From src/Rendering/0x00874100_D3DDriver_D3DVertexShader_SetFloatConstant.cpp
// FUNCTION: 0x00874100
void D3DDriver::D3DVertexShader::SetFloatConstant(ShaderParameter *param,
                                                  unsigned int a,
                                                  unsigned int b) {
  if (param) {
    unsigned int n = 0;
    void *data = param->PackData(a, b, &n);
    unsigned int count = param->count;
    if (n < count) {
      count = n;
    }
    stateCache->SetVertexShaderConstantF(param->startRegister, data, count, 0);
  }
}

// From src/Rendering/0x00874150_D3DDriver_D3DVertexShader_SetIntConstant.cpp
// FUNCTION: 0x00874150
void D3DDriver::D3DVertexShader::SetIntConstant(ShaderParameter *param,
                                                unsigned int a,
                                                unsigned int b) {
  if (param != 0) {
    unsigned int count = 0;
    void *data = param->PackData(a, b, &count);
    unsigned int n = param->unk24;
    if (count < n) {
      n = count;
    }
    unk24->SetVertexShaderConstantI(param->unk20, data, n, 0);
  }
}

// From src/Rendering/0x008741A0_D3DDriver_D3DVertexShader_SetBoolConstant.cpp
// FUNCTION: 0x008741A0
void D3DDriver::D3DVertexShader::SetBoolConstant(ShaderParameter *param, int a,
                                                 int b) {
  if (param != 0) {
    unsigned int n = 0;
    void *data = param->PackData(a, b, &n);
    unsigned int count = param->count;
    if (n < count) {
      count = n;
    }
    stateCache->SetVertexShaderConstantB(param->startRegister, data, count, 0);
  }
}

// From
// src/Rendering/0x008741F0_D3DDriver_D3DVertexShader_SetParameterScalar.cpp
// FUNCTION: 0x008741F0
void D3DDriver::D3DVertexShader::SetParameterScalar(unsigned int reg,
                                                    unsigned int value) {
  SetFloatConstant(reg, value, 4);
}

// From src/Rendering/0x00874210_D3DDriver_D3DVertexShader_SetParameterBool.cpp
// FUNCTION: 0x00874210
void D3DDriver::D3DVertexShader::SetParameterBool(unsigned int reg, int value) {
  SetBoolConstant(reg, &value, 1);
}

// From src/Rendering/0x00874230_D3DDriver_D3DVertexShader_SetParameterData.cpp
// FUNCTION: 0x00874230
void D3DDriver::D3DVertexShader::SetParameterData(ShaderParameter *param,
                                                  unsigned int a,
                                                  unsigned int b) {
  if (param != 0 && a != 0) {
    switch (param->kind) {
    case 1:
      SetFloatConstant(param, a, b);
      return;
    case 2:
      SetIntConstant(param, a, b);
      return;
    case 3:
      SetBoolConstant(param, a, b);
      return;
    }
  }
}

// From
// src/Rendering/0x00874290_D3DDriver_D3DVertexShader_SetParameterVector.cpp
// FUNCTION: 0x00874290
void D3DDriver::D3DVertexShader::SetParameterVector(unsigned int a,
                                                    unsigned int b) {
  SetFloatConstant(a, b, 0x10);
}

// From
// src/Rendering/0x008742B0_D3DDriver_D3DVertexShader_SetParameterMatrix.cpp
// FUNCTION: 0x008742B0
void D3DDriver::D3DVertexShader::SetParameterMatrix(int a, int b) {
  SetFloatConstant(a, b, 0x40);
}

// From src/Rendering/0x008742D0_D3DDriver_D3DVertexShader_D3DVertexShader.cpp
// FUNCTION: 0x008742D0
D3DDriver::D3DVertexShader::~D3DVertexShader() {
  if (unk14 != 0) {
    while (unk14->Release() > 0) {
    }
  }
  if (shader != 0) {
    while (shader->Release() > 0) {
    }
  }
  if (bytecodeCopy != 0) {
    ::operator delete(bytecodeCopy);
    bytecodeCopy = 0;
  }
}

// From src/Rendering/0x00874400_D3DDriver_D3DVertexShader_D3DVertexShader.cpp
// FUNCTION: 0x00874400
D3DDriver::D3DVertexShader::D3DVertexShader(const ECBase::ECString &file,
                                            const ECBase::ECString &entry,
                                            const ECBase::ECString &profile,
                                            IDirect3DDevice9 *dev,
                                            D3DGraphicsDriver *drv)
    : D3DResetable(drv), unk24((D3DStateCache *)((char *)drv + 0x1ac)),
      params(0), unk70(true), constants(0) {
  bytecodeCopy = 0;
  shader = 0;
  unk14 = 0;
  unk1C = false;
  device = dev;
  ECBase::PoolString e(entry.c_str());
  ECBase::PoolString p(profile.c_str());
  unk38 = ECBase::PoolCharString(e.begin(), e.end());
  unk54 = ECBase::PoolCharString(p.begin(), p.end());
  ID3DXConstantTable *table;
  ID3DXBuffer *errors;
  D3DXCompileShaderFromFileW(file.c_str(), 0, 0, unk38.c_str(), unk54.c_str(),
                             1, &unk14, &errors, &table);
  if (errors)
    errors->Release();
  ((ShaderConstantTable *)&params)->ReadParameters((D3DGraphicsDriver *)table);
  table->Release();
  dev->CreateVertexShader((const unsigned long *)unk14->GetBufferPointer(),
                          &shader);
  bytecodeCopy = 0;
}

// From src/Rendering/0x00874870_D3DDriver_D3DVertexShader_D3DVertexShader.cpp
// FUNCTION: 0x00874870
D3DDriver::D3DVertexShader::D3DVertexShader(const unsigned long *bytecode,
                                            IDirect3DDevice9 *dev,
                                            D3DGraphicsDriver *drv)
    : D3DResetable(drv), unk24((D3DStateCache *)((char *)drv + 0x1ac)),
      params(0), unk70(false), constants(0) {
  device = dev;
  shader = 0;
  unk14 = 0;
  unk1C = false;
  dev->CreateVertexShader(bytecode, &shader);
  ID3DXConstantTable *table;
  D3DXGetShaderConstantTable(bytecode, &table);
  ShaderConstantTable::ReadConstants((D3DGraphicsDriver *)table, &constants);
  ((ShaderConstantTable *)&params)->ReadParameters((D3DGraphicsDriver *)table);
  (table)->Release();
  unsigned int size;
  shader->GetFunction(0, &size);
  void *dst = ::operator new(size);
  memcpy(dst, bytecode, size);
  bytecodeCopy = dst;
}
