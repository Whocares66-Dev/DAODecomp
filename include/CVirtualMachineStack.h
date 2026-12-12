#pragma once

namespace ECBase
{
class ECString;
}
class CVirtualMachine;
class ScriptArray;

// The script VM's operand stack (0x18 bytes; CVirtualMachine embeds one at
// +0x1738). Layout and members from the exe (structs.csv: PushCell 0x00A2D420
// reads sp/capacity/tags/values; the machine's constructor stores owner).
class CVirtualMachineStack
{
  public:
    int sp;                 // +0x0 cell count
    int bp;                 // +0x4
    int capacity;           // +0x8
    int *tags;              // +0xC cell types
    // A cell value: the tag in tags[] says which member is live
    union Cell {
        int i;
        unsigned int u;
        float f;
        void *p;
        ECBase::ECString *str;
        ScriptArray *array;
    };
    Cell *values;           // +0x10 cell values
    CVirtualMachine *owner; // +0x14

    CVirtualMachineStack() throw();                     // the compiler-made stack constructor, out of
                                                        // line in CVirtualMachine's constructor
    ~CVirtualMachineStack();                            // 0x00A2F7E0
    int GetDword_0x0();                                 // 0x004621C0, the linker-folded `mov eax,[ecx]` getter
                                                        // (reads sp)
    void AddToInteger(int index, int delta);            // 0x00A2D110
    void CopyCell(int sourceCell, int destinationCell); // 0x00A2F7F0
    void SetCellType(int type, int index);              // 0x00A2D090
    void PushCell(int tag);                             // 0x00A2D420: grows by 0x100 cells when full
    int WriteArrayElement(int valueIndex, int arrayIndex, unsigned int element,
                          int sizeInCells); // 0x00A2EC20
    int ReadArrayElement(int arrayCell, int destinationCell, unsigned int elementIndex,
                         int sizeInCells); // 0x00A2F840
    void CopyCellValue(int sourceIndex, int destIndex,
                       const CVirtualMachineStack *sourceStack); // 0x00A2D610
    void ClearCell(int index);                                   // 0x00A2F300
    void Clear();                                                // 0x00A2F330
    void Reset();                                                // 0x00A2F7E0, folded with the destructor
    void Truncate(int count);                                    // 0x00A2F390
    void SaveStack(const CVirtualMachineStack *source, int localsBytes,
                   int globalsBytes);                               // 0x00A2FB90
    void CopyValue(int tag, const Cell *source, Cell *destination); // 0x00A2D4E0
    void FreeCellValue(int type, Cell *cell);                // 0x00A2F260
};
