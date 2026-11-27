#pragma once

class C2DASource {
public:
  // slot 0, 0x004EBD60: inline, so the exe's G2DA/M2DA destructors store only
  // this vftable (the out-of-line copy 0x004EBD50 is the one the compiler emits
  // where the vftable is emitted)
  virtual ~C2DASource() {}
  virtual bool IsLoaded() = 0;
  virtual bool Load() = 0;
  virtual bool Reset() = 0;
  virtual unsigned int GetColumnCount() = 0;
  virtual int vf14() = 0;
  virtual int FindColumn(unsigned int columnHash) = 0;
  virtual int FindRow(int rowId) = 0;
  virtual bool GetStringByRowId(int rowId, unsigned int columnHash,
                                void *out) = 0;
  virtual bool GetFloatByRowId(int rowId, unsigned int columnHash,
                               float *out) = 0;
  virtual bool GetIntByRowId(int rowId, unsigned int columnHash, int *out) = 0;
  virtual bool GetBoolByRowId(int rowId, unsigned int columnHash,
                              unsigned char *out) = 0;
  virtual bool GetStringByIndices(int rowIndex, int columnIndex, void *out) = 0;
  virtual bool GetFloatByIndices(int rowIndex, int columnIndex, float *out) = 0;
  virtual bool GetIntByIndices(int rowIndex, int columnIndex, int *out) = 0;
  virtual bool GetBoolByIndices(int rowIndex, int columnIndex,
                                unsigned char *out) = 0;
  virtual bool GetStringByRowIndex(unsigned int rowIndex,
                                   unsigned int columnHash, void *out) = 0;
  virtual bool GetFloatByRowIndex(unsigned int rowIndex,
                                  unsigned int columnHash, void *out) = 0;
  virtual bool GetIntByRowIndex(int rowIndex, unsigned int columnHash,
                                int *out) = 0;
  virtual bool GetBoolByRowIndex(int rowIndex, unsigned int columnHash,
                                 unsigned char *out) = 0;
  virtual bool GetCellTypeByRowId(int rowId, unsigned int columnHash,
                                  int *out) = 0;
  virtual bool GetCellTypeByIndices(int rowIndex, int columnIndex,
                                    int *out) = 0;
  bool FindRowAndColumn(unsigned int rowId, unsigned int columnHash,
                        int *rowIndex, int *columnIndex);
};
