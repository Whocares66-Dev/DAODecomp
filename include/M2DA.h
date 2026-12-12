#pragma once
#include "G2DA.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECList.h"
#include "Gff4/StructReader.h"

class M2DA : public C2DASource
{
  public:
    virtual ~M2DA();         // slot 0, deleting destructor 0x004ECC70
    virtual bool IsLoaded(); // slot 1, 0x0055B450
    virtual bool Load();     // slot 2, 0x005C5E80
    virtual bool Reset();    // override slot 3, matched, 0x004EC900
    virtual unsigned int GetColumnCount();
    virtual int vf14(); // C2DASource row-count slot, reads rowCount at 0x00424040
    __forceinline int GetRowCount()
    {
        return vf14();
    }
    virtual int FindColumn(unsigned int columnHash); // override slot 6, matched, 0x004EC0E0
    virtual int FindRow(int rowId);                  // override slot 7, matched, 0x004EC130
    virtual bool GetStringByRowId(int rowId, unsigned int columnHash,
                                  ECBase::ECString *outWString); // override slot 8, matched, 0x004EBD80
    virtual bool GetFloatByRowId(int rowId, unsigned int columnHash,
                                 float *out); // override slot 9, matched, 0x004EBDD0
    virtual bool GetIntByRowId(int rowId, unsigned int columnHash,
                               int *out); // override slot 10, matched, 0x004EBE20
    virtual bool GetBoolByRowId(int rowId, unsigned int columnHash,
                                unsigned char *out); // override slot 11, matched, 0x004EBE70
    virtual bool GetStringByIndices(int rowIndex, int columnIndex,
                                    ECBase::ECString *outWString); // override slot 12, matched, 0x004EC250
    virtual bool GetFloatByIndices(int rowIndex, int columnIndex,
                                   float *out); // override slot 13, matched, 0x004EC370
    virtual bool GetIntByIndices(int rowIndex, int columnIndex,
                                 int *out); // override slot 14, matched, 0x004EC420
    virtual bool GetBoolByIndices(int rowIndex, int columnIndex,
                                  unsigned char *out); // override slot 15, matched, 0x004EC4D0
    virtual bool GetStringByRowIndex(unsigned int rowIndex, unsigned int columnHash,
                                     ECBase::ECString *out); // override slot 16, matched, 0x004EBB70
    virtual bool GetFloatByRowIndex(unsigned int rowIndex, unsigned int columnHash,
                                    float *out); // override slot 17, matched, 0x004EBBB0
    virtual bool GetIntByRowIndex(int rowIndex, unsigned int columnHash,
                                  int *out); // override slot 18, matched, 0x004ECD50
    virtual bool GetBoolByRowIndex(int rowIndex, unsigned int columnHash,
                                   unsigned char *out); // override slot 19, matched, 0x004ECD90
    virtual bool GetCellTypeByRowId(int rowId, unsigned int columnHash,
                                    int *out); // override slot 20, matched, 0x004EBC50
    virtual bool GetCellTypeByIndices(int rowIndex, int columnIndex,
                                      int *out); // override slot 21, matched, 0x004EC580
    void ClearCounts();
    M2DA(const wchar_t *name);
    M2DA(const ECBase::ECString &nameWString);
    void Clear();
    int InsertRowForId(int rowId);
    bool MergePart(G2DA *g2da);
    bool AddPart(G2DA *g2da, bool reserveRows);
    bool AddPartFromResource(ECBase::ECString *resource, bool reserveRows);
    __forceinline bool AddOwnedPart(G2DA *part, bool reserveRows)
    {
        if (part)
        {
            if (AddPart(part, reserveRows))
            {
                ownedParts.push_back(part);
                return true;
            }
            delete part;
        }
        return false;
    }
    int AddMatchingParts(ECBase::ECList<ECBase::ECString> *resourceList, bool reserveRows);
    ECBase::ECString resourcePrefix;                   // +0x04
    ECBase::ECDynArray<Gff4::StructReader> rowReaders; // +0x20
    ECBase::ECDynArray<G2DA *> ownedParts;             // +0x30
    int columnCount;                                   // +0x40
    int rowCount;                                      // +0x44
    bool isLoaded;                                     // +0x48

  private:
    __forceinline bool HasCell(int rowIndex, int columnIndex)
    {
        return !rowReaders.empty() && rowIndex < static_cast<int>(rowReaders.size()) &&
               columnIndex < rowReaders[rowIndex].GetTemplateView().GetFieldCount();
    }
};
