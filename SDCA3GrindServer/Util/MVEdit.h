#pragma once

class CMVEdit : public CMFCEditBrowseCtrl
{
public:
	CMVEdit(void);
	virtual ~CMVEdit(void);
	
	void OnDrawBrowseButton(CDC* pDC, CRect rect, BOOL bIsButtonPressed, BOOL bIsButtonHot) override;
	virtual void OnBrowse() override;

	enum {
		DSEDIT_BROWSE_NONE = 0,
		DSEDIT_BROWSE_DEFAULT,
		DSEDIT_BROWSE_FILE,
		DSEDIT_BROWSE_FOLDER
	};

	void SetBrowseMode(UINT uBrowseMode=DSEDIT_BROWSE_NONE);
	void SetFont(const LOGFONT& lf, BOOL bRedraw = TRUE);

	void SetBackColor(COLORREF rgb);
	void SetTextColor(COLORREF rgb);
	void SetColors(COLORREF rgbText, COLORREF rgbBase);

private:
	CFont m_font;
	COLORREF m_rgbBk;
	COLORREF m_rgbText;
	CBrush m_brBackGnd;
public:
	DECLARE_MESSAGE_MAP()
	afx_msg HBRUSH CtlColor(CDC* pDC, UINT nCtlColor);

};

