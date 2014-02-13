#pragma once
#include "afxcmn.h"

#define MAX_TAPCOUNT		2	// 6
#define MAX_RADIOCOUNT		3	// 23
#define RADIO_ID			ID_CUSTOM + 10
// CFillterDlg 대화 상자입니다.

class CKNCCSParserTool;
class CExButton;
//class CxSkinButton;

class CFillterDlg : public CDialog
{
	DECLARE_DYNAMIC(CFillterDlg)

public:
	CFillterDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CFillterDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_FILLTER_DIALOG };

protected:
	int	m_iDlgX;
	int	m_iDlgY;
	CKNCCSParserTool *m_pParserTool;

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	void SetCheck(void);

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	CTabCtrl m_tabCtrl;
	CExButton* m_pctrRadio[MAX_TAPCOUNT][MAX_RADIOCOUNT];
//	CButton* m_pctrRadio[MAX_TAPCOUNT][MAX_RADIOCOUNT];
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTcnSelchangeFillterTab(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnBnClickedOk();
};
