#pragma once

#include "ECBase/ECString.h"
#include "CVirtualMachineCmdImplementer.h"

// The game's script command implementer (0x10 bytes; CClientExoApp::Initialize
// 0x005DBE0A, vftable 0x00B0030C with 26 slots). Its handlers (ScriptCommand,
// ScriptCommand.h) are called through commandTable as thiscall (this,
// commandId, argumentCount).
class CVirtualMachineCommands : public CVirtualMachineCmdImplementer {
public:
  virtual ~CVirtualMachineCommands() throw();
  virtual void InitializeCommands();
  virtual int ExecuteCommand(int commandId, int parameterCount);
  virtual void ReportMessage(void *text);
  virtual void ReportError(void *scriptName, int error);
  virtual void *CreateGameDefinedStructure(int type);
  virtual void DestroyGameDefinedStructure(int type, void *obj);
  virtual int CompareGameDefinedStructure(int type, void *a, void *b);
  virtual void *CopyGameDefinedStructure(int type, void *source);
  virtual int SaveGameDefinedStructure(int type, void *structure, void *gff,
                                       void *gffStruct);
  virtual int LoadGameDefinedStructure(int type, void **out, void *reader,
                                       int fieldId);
  virtual ECBase::ECString GetGameDefinedStructureName(int type);
  virtual ECBase::ECString GetGameDefinedStructureDisplayName(int type);
  virtual void DescribeGameDefinedStructure(int a1, void *a2, int *out,
                                            void **a4, void **a5);
  virtual void DescribeObject(unsigned int objectId, int *status,
                              void **outLabel, void **outValue);
  virtual int ConnectDebugger();
  virtual void DisconnectDebugger();
  virtual int SendToDebugger(void *buffer, int length);
  virtual int ReceiveFromDebugger(void *buffer, void *length);
  virtual void vf64();
  void Register(int index, void *handler, int unused); // 0x0064DD40
  void **commandTable;                                 // +0xC
};
typedef char
    CVirtualMachineCommands_size[sizeof(CVirtualMachineCommands) == 0x10 ? 1
                                                                         : -1];
