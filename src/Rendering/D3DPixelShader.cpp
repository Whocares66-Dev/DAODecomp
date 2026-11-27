#include "D3DDriver/D3DPixelShader.h"
#include "D3DDriver/D3DStateCache.h" // verified class header (tools/adopt.py)

class ID3DXBuffer : public IUnknown {
public:
  virtual void *__stdcall GetBufferPointer() = 0;
  virtual DWORD __stdcall GetBufferSize() = 0;
};
extern "C" long __stdcall
D3DXCompileShaderFromFileW(const wchar_t *, const void *, void *, const char *,
                           const char *, DWORD, ID3DXBuffer **, ID3DXBuffer **,
                           IUnknown **);
extern "C" long __stdcall D3DXGetShaderConstantTable(const unsigned long *,
                                                     void **);

// From src/Rendering/0x008713D0_D3DDriver_D3DPixelShader_OnDeviceLost.cpp
// FUNCTION: 0x008713D0
void D3DDriver::D3DPixelShader::OnDeviceLost(int unused) {
  IDirect3DPixelShader9 *s = *(IDirect3DPixelShader9 **)((char *)this + 0x18);
  *(bool *)((char *)this + 0x10) = true;
  if (s != 0) {
    s->Release();
    *(IDirect3DPixelShader9 **)((char *)this + 0x18) = 0;
  }
}

// From src/Rendering/0x00871400_D3DDriver_D3DPixelShader_OnDeviceReset.cpp
// FUNCTION: 0x00871400
void D3DDriver::D3DPixelShader::OnDeviceReset(IDirect3DDevice9 *device) {
  if (*(bool *)((char *)this + 0x10) && *(void **)((char *)this + 0x90)) {
    *(void **)((char *)this + 0x20) = device;
    *(bool *)((char *)this + 0x10) = false;
    typedef int(__stdcall * CreateFn)(void *, void *, void *);
    CreateFn fn = (CreateFn)(*(void ***)device)[0x1a8 / 4];
    fn(device, *(void **)((char *)this + 0x90), (char *)this + 0x18);
  }
}

// From
// src/Rendering/0x00871430_D3DDriver_D3DPixelShader_GetParameterRegister.cpp
// FUNCTION: 0x00871430
int D3DDriver::D3DPixelShader::GetParameterRegister(
    const D3DPixelShader *param) {
  if (param == 0) {
    return -1;
  }
  return (int)param->device;
}

// From
// src/Rendering/0x00871450_D3DDriver_D3DPixelShader_GetParameterRegisterByName.cpp
// FUNCTION: 0x00871450
int D3DDriver::D3DPixelShader::GetParameterRegisterByName(
    const std::string &name) {
  void *p = ((ShaderConstantTable *)&parameters)->FindParameterByName(name);
  if (p == 0) {
    return -1;
  }
  return *(int *)((char *)p + 0x20);
}

// From src/Rendering/0x00871470_D3DDriver_D3DPixelShader_SetBoolConstant.cpp
// FUNCTION: 0x00871470
void D3DDriver::D3DPixelShader::SetBoolConstant(ShaderParameter *param,
                                                const void *data,
                                                unsigned int size) {
  if (param != 0 && param->unk1C == 3) {
    (*(IDirect3DDevice9 **)deviceRef)
        ->SetPixelShaderConstantB(param->startRegister, (const BOOL *)data,
                                  size >> 2);
  }
}

// From src/Rendering/0x008714B0_D3DDriver_D3DPixelShader_GetConstants.cpp
// FUNCTION: 0x008714B0
int *D3DDriver::D3DPixelShader::GetConstants() { return (int *)&constants; }

// From src/Rendering/0x008714F0_D3DDriver_D3DPixelShader_SetParameterBool.cpp
// FUNCTION: 0x008714F0
void D3DDriver::D3DPixelShader::SetParameterBool(unsigned reg, bool value) {
  SetBoolConstant(reg, &value, 1);
}

// From src/Rendering/0x00871790_D3DDriver_D3DPixelShader_SetFloatConstant.cpp
// FUNCTION: 0x00871790
void D3DDriver::D3DPixelShader::SetFloatConstant(ShaderParameter *param,
                                                 unsigned int a,
                                                 unsigned int b) {
  if (param && param->kind == 1) {
    unsigned int n = 0;
    void *data = param->PackData(a, b, &n);
    unsigned int count = param->count;
    if (n < count) {
      count = n;
    }
    ((D3DStateCache *)deviceRef)
        ->SetPixelShaderConstantF(param->startRegister, data, count, 0);
  }
}

// From src/Rendering/0x008717F0_D3DDriver_D3DPixelShader_SetIntConstant.cpp
// FUNCTION: 0x008717F0
void D3DDriver::D3DPixelShader::SetIntConstant(ShaderParameter *param,
                                               unsigned int a, unsigned int b) {
  if (param != 0 && param->kind == 2) {
    unsigned int count = 0;
    void *data = param->PackData(a, b, &count);
    unsigned int n = param->unk24;
    if (count < n) {
      n = count;
    }
    ((D3DStateCache *)deviceRef)
        ->SetPixelShaderConstantI(param->unk20, data, n, 0);
  }
}

// From src/Rendering/0x00871880_D3DDriver_D3DPixelShader_SetParameterScalar.cpp
// FUNCTION: 0x00871880
void D3DDriver::D3DPixelShader::SetParameterScalar(int a, int b) {
  this->SetFloatConstant(a, b, 4);
}

// From src/Rendering/0x008718A0_D3DDriver_D3DPixelShader_SetParameterData.cpp
// FUNCTION: 0x008718A0
void D3DDriver::D3DPixelShader::SetParameterData(ShaderParameter *param,
                                                 const void *data,
                                                 unsigned int size) {
  if (param != 0 && data != 0) {
    switch (param->type) {
    case 1:
      SetFloatConstant(param, (unsigned int)data, size);
      return;
    case 2:
      SetIntConstant(param, (unsigned int)data, size);
      return;
    case 3:
      SetBoolConstant(param, data, size);
      return;
    }
  }
}

// From src/Rendering/0x00871900_D3DDriver_D3DPixelShader_SetParameterVector.cpp
// FUNCTION: 0x00871900
void D3DDriver::D3DPixelShader::SetParameterVector(unsigned int reg,
                                                   const float *data) {
  SetFloatConstant(reg, data, 0x10);
}

// From src/Rendering/0x00871920_D3DDriver_D3DPixelShader_SetParameterMatrix.cpp
// FUNCTION: 0x00871920
void D3DDriver::D3DPixelShader::SetParameterMatrix(int param1, int param2) {
  SetFloatConstant(param1, param2, 0x40);
}

// From src/Rendering/0x00873330_D3DDriver_D3DPixelShader_D3DPixelShader.cpp
// FUNCTION: 0x00873330
D3DDriver::D3DPixelShader::~D3DPixelShader() {
  if (unkC != 0) {
    while (((IUnknown *)unkC)->Release() > 0) {
    }
  }
  if (d3dResource != 0) {
    while (d3dResource->Release() > 0) {
    }
  }
  if (bytecodeCopy != 0) {
    operator delete(bytecodeCopy);
    bytecodeCopy = 0;
  }
}

// From src/Rendering/0x008739B0_D3DDriver_D3DPixelShader_D3DPixelShader.cpp
// FUNCTION: 0x008739B0
D3DDriver::D3DPixelShader::D3DPixelShader(const std::wstring &file,
                                          const std::wstring &entry,
                                          const std::wstring &profile,
                                          IDirect3DDevice9 *dev,
                                          D3DGraphicsDriver *driver)
    : D3DResetable(driver), deviceRef((int)driver + 0x1ac), parameters(0),
      unk8c(true), constants(0) {
  bytecodeCopy = 0;
  d3dResource = 0;
  unkC = 0;
  unk1c = false;
  device = dev;
  std::wstring e(entry.c_str());
  std::wstring p(profile.c_str());
  str58 = std::string(e.begin(), e.end());
  str74 = std::string(p.begin(), p.end());
  ID3DXBuffer *errors;
  IUnknown *table;
  D3DXCompileShaderFromFileW(file.c_str(), 0, 0, str58.c_str(), str74.c_str(),
                             1, (ID3DXBuffer **)&unkC, &errors, &table);
  if (errors)
    errors->Release();
  ((ShaderConstantTable *)&parameters)
      ->ReadParameters((D3DGraphicsDriver *)table);
  table->Release();
  dev->CreatePixelShader((DWORD *)((ID3DXBuffer *)unkC)->GetBufferPointer(),
                         (IDirect3DPixelShader9 **)&d3dResource);
}

// From src/Rendering/0x00873E40_D3DDriver_D3DPixelShader_D3DPixelShader.cpp
// FUNCTION: 0x00873E40
D3DDriver::D3DPixelShader::D3DPixelShader(const void *bytecode,
                                          IDirect3DDevice9 *dev,
                                          D3DGraphicsDriver *driver)
    : D3DResetable(driver), deviceRef((int)driver + 0x1ac), parameters(0),
      unk8c(false), constants(0) {
  device = dev;
  d3dResource = 0;
  unkC = 0;
  unk1c = false;
  bytecodeCopy = 0;

  dev->CreatePixelShader((const DWORD *)bytecode, &d3dResource);

  unsigned int size;
  void *table;
  D3DXGetShaderConstantTable((const unsigned long *)bytecode, &table);
  ShaderConstantTable::ReadConstants((D3DGraphicsDriver *)table, &constants);
  ((ShaderConstantTable *)&parameters)
      ->ReadParameters((D3DGraphicsDriver *)table);
  ((IUnknown *)table)->Release();

  d3dResource->GetFunction(0, &size);

  void *copy = ::operator new(size);
  memcpy(copy, bytecode, size);
  bytecodeCopy = copy;
}
