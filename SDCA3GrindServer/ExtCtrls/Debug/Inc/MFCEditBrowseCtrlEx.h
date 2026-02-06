#if !defined(MFC_EDIT_BROWSE_CTRL_EX)
#define MFC_EDIT_BROWSE_CTRL_EX

#if _MSC_VER > 1000
#pragma once
#endif 

#include "ExtCtrlsDef.h"
#include <afxcontrolbars.h>
// CMFCEditBrowseCtrlEx

class EXT_API CMFCEditBrowseCtrlEx : public CMFCEditBrowseCtrl
{
	DECLARE_DYNAMIC(CMFCEditBrowseCtrlEx)

public:
	CMFCEditBrowseCtrlEx();
	virtual ~CMFCEditBrowseCtrlEx();

	virtual void OnBrowse();
	virtual void OnDrawBrowseButton(CDC* pDC, CRect rect, BOOL bIsButtonPressed, BOOL bIsButtonHot);
	void EnableFolderBrowseButton(BOOL bUseNewFolder = FALSE);

protected:
	DECLARE_MESSAGE_MAP()

private:
	BOOL m_bUseNewFolder;
};

#endif

