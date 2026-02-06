#if !defined(GRID_CELL_NUMERIC_H)
#define GRID_CELL_NUMERIC_H

#if _MSC_VER > 1000
#pragma once
#endif 

#include "..\ExtCtrlsDef.h"
#include "GridCell.h"

class EXT_API CGridCellNumeric : public CGridCell
{
    DECLARE_DYNCREATE(CGridCellNumeric)

public:
    virtual BOOL Edit(int nRow, int nCol, CRect rect, CPoint point, UINT nID, UINT nChar);
    virtual void EndEdit();

};

#endif