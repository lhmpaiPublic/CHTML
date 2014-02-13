#if !defined(AFX_MYB_H__3832DDEF_0C12_11D5_B6BE_00E07D8144D0__INCLUDED_)
#define AFX_MYB_H__3832DDEF_0C12_11D5_B6BE_00E07D8144D0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CxSkinButton.h : header file
/** 15/03/2001 v1.00
 * ing.davide.pizzolato@libero.it
 ** 29/03/2001 v1.10
 * Milan.Gardian@LEIBINGER.com
 * - mouse tracking
 ** 02/04/2001 v1.20
 * ing.davide.pizzolato@libero.it
 * - new CreateRgnFromBitmap
 ** 14/04/2001 v1.21
 * - OnMouseLeave cast fixed
 * - Over bitmap consistency check
 ** 25/04/2001 v1.30
 * Fable@aramszu.net
 * - ExtCreateRegion replacement
 ** 24/06/2001 v1.40
 * - check & radio button add on
 * - added "focus" bitmap
 * - fixed CreateRgnFromBitmap bug
 * - fixed shortcut bug
 ** 27/10/2001 v1.41
 * - fixed memory leakage in CreateRgnFromBitmap
 */

#define WM_CXSHADE_RADIO WM_USER+0x100
/////////////////////////////////////////////////////////////////////////////
// CxSkinButton window
class CxSkinButton : public CButton
{
// Construction
public:
	CxSkinButton();										// 생성자

// Attributes
private:

// Operations
public:
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CxSkinButton)
	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);		// 버튼에 이미지 출력
	protected:
	virtual void PreSubclassWindow();					// 윈도우 종류에 따라 설정
	//}}AFX_VIRTUAL
// Implementation
public:
	void SetToolTipText(CString s);						// 툴팁 내용 설정
	COLORREF SetTextColor(COLORREF new_color);			// 글시색 설정
	void SetSkin(UINT normal,UINT down, UINT over=0, UINT disabled=0, UINT focus=0,UINT mask=0,
				short drawmode=1,short border=1,short margin=4);	// 버튼 이미지 설정
	virtual ~CxSkinButton();							// 소멸자
	// Generated message map functions
	int		GetBitmapWidth(HBITMAP hBitmap);			// 이미지 X
	int		GetBitmapHeight(HBITMAP hBitmap);			// 이미지 Y
														
	int		m_iSkinNum;									// 이미지 번호 저장
protected:												
	bool	m_Checked;									// radio & check buttons
	DWORD	m_Style;									// radio & check buttons
    bool m_tracking;									// 버튼에 tracking 되었나?
    bool m_button_down;									// 버튼이 눌러 졌나?
	void RelayEvent(UINT message, WPARAM wParam, LPARAM lParam);	// 툴팁에 이벤트 전달
	CToolTipCtrl m_tooltip;								// 툴팁 컨트롤 변수
	CBitmap m_bNormal,m_bDown,m_bDisabled,m_bMask,m_bOver,m_bFocus; //skin bitmaps
	short	m_FocusRectMargin;							//dotted margin offset
	COLORREF m_TextColor;								//button text color
	HRGN	hClipRgn;									//clipping region
	BOOL	m_Border;									//0=flat; 1=3D;
	short	m_DrawMode;									//0=normal; 1=stretch; 2=tiled;
	HRGN	CreateRgnFromBitmap(HBITMAP hBmp, COLORREF color);		// BMP 이미지로 시스템 이미지 생성
	void	FillWithBitmap(CDC* dc, HBITMAP hbmp, RECT r);			// 시스템 이미지 생성
	void	DrawBitmap(CDC* dc, HBITMAP hbmp, RECT r, int DrawMode);// 이미지 출력
	//{{AFX_MSG(CxSkinButton)
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);				// 뒷배경 삭세 이벤트 발생시
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);			// 왼마우스 버튼 클릭 이벤트 발생시
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);			// 왼마우스 버튼 UP 이벤트 발생시
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);			// 마우스 이동 이벤트 발생시
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);		// 왼마우스 버튼 더블클릭 이벤트 발생시
	afx_msg void OnKillFocus(CWnd* pNewWnd);			// 마우스가 영역을 벗어난 이벤트 발생시
	afx_msg BOOL OnClicked();							// 클릭 이벤트 발생시
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);	// 키누름 이벤트 발생시
	//}}AFX_MSG
	afx_msg LRESULT OnMouseLeave(WPARAM, LPARAM);		// 마우스가 버튼 영역을 벗어남
	afx_msg LRESULT OnRadioInfo(WPARAM, LPARAM);		// 라디오 버튼 정보
	afx_msg LRESULT OnBMSetCheck(WPARAM, LPARAM);		// 버튼 체크값 설정
	afx_msg LRESULT OnBMGetCheck(WPARAM, LPARAM);		// 버튼 체크값 반환
	DECLARE_MESSAGE_MAP()								// 메세지 멥
};
/////////////////////////////////////////////////////////////////////////////
//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.
#endif // !defined(AFX_MYB_H__3832DDEF_0C12_11D5_B6BE_00E07D8144D0__INCLUDED_)
