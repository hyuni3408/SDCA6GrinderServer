#if !defined(BROWSE_FOLDER_DIALOG_H)
#define BROWSE_FOLDER_DIALOG_H

#if _MSC_VER > 1000
#pragma once
#endif 

#include "ExtCtrlsDef.h"

class EXT_API CBrowseFolderDialog : public CWnd
{
public:

	CBrowseFolderDialog(CWnd* pParent = NULL, LPCTSTR lpszTitle = NULL, UINT ulFlags = 0, int nRootFolder = 0);
	virtual ~CBrowseFolderDialog(); 

	virtual void SetInfo(CWnd* pParent = NULL, LPCTSTR lpszTitle = NULL, UINT ulFlags = 0, int nRootFolder = 0);

	CString GetDirectoryPath();
	CString GetDisplayName();

	virtual int DoModal(LPCTSTR lpszSelect);      
	virtual int DoModal(int nSelectFolder);     
	virtual int DoModal();                      

protected:

	static int CALLBACK CallBackFunc(HWND hwnd,UINT uMsg,LPARAM lParam,LPARAM lpData); 
	virtual void Init();
	virtual int  Modal();                                 
	virtual BOOL GetPIDL(int nFolder,LPITEMIDLIST *pidl); 
	virtual void FreePIDL(LPITEMIDLIST pidl);             

	
	virtual BOOL OnInitDialog(){return TRUE;}                 
	virtual void OnChangedSel(HWND hwnd,LPITEMIDLIST pList){} 
	virtual void OnFailedValidate(LPCTSTR lpStr){}            

	LPITEMIDLIST m_rootPidl;          
	LPITEMIDLIST m_selectPidl;        
	int          m_nRootFolder;       
	int          m_nSelectFolder;     

	TCHAR m_lpszFirstPath[MAX_PATH];
	TCHAR m_lpszSelectedPath[MAX_PATH];
	TCHAR m_lpszDisplayName[MAX_PATH];
	TCHAR m_lpszTitle[MAX_PATH];

	CString m_strSelectedPath;
	CString m_strDisplayName;

	UINT m_ulFlags;

	CWnd* m_pParent;

	//{{AFX_MSG(CBrowseFolderDialog)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};
		
#endif
