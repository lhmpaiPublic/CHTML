#pragma once
#include "afxcmn.h"

#include ".\..\CHReceiver\CommDef.h"

#define RADIO_ID			ID_CUSTOM + 10

class CCHReceiverDlg;
class CKNCCSParserTool;
class CExButton;
//class CxSkinButton;

// CFillterDlg 대화 상자입니다.
class CFillterDlg : public CDialog
{
	DECLARE_DYNAMIC(CFillterDlg)

public:
	CFillterDlg(CWnd* pParent = NULL);		// 표준 생성자입니다.
	virtual ~CFillterDlg();					// 표준 소멸자입니다.

// 대화 상자 데이터입니다.
	enum { IDD = IDD_FILLTER_DIALOG };

protected:
	int	m_iDlgX;							// 대화상자 위치 X
	int	m_iDlgY;							// 대화상자 위치 Y
	CCHReceiverDlg	 *m_pCHReceiverDlg;		// 메인 대화상자 클래스 변수
	CKNCCSParserTool *m_pParserTool;		// 파싱관련 클래스 변수

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	void SetCheck(void);					// 체크 박스에 체크를 설정한다.

	DECLARE_MESSAGE_MAP()					// 메세지 멥
public:
	virtual BOOL OnInitDialog();			// 대화상자 초기 설정
	CTabCtrl m_tabCtrl;						// 텝컨트롤 변수
	CExButton* m_pctrRadio[MAX_TAPCOUNT][MAX_RADIOCOUNT];	// 확장 버튼 컨트롤 변수
//	CButton* m_pctrRadio[MAX_TAPCOUNT][MAX_RADIOCOUNT];
	afx_msg void OnSize(UINT nType, int cx, int cy);		// 윈도우 사이즈 변경시 호출
	afx_msg void OnTcnSelchangeFillterTab(NMHDR *pNMHDR, LRESULT *pResult);	// 텝컨트롤의 텝이 변경 됐을때
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);	// 마우스 버튼업 이벤트
	afx_msg void OnBnClickedOk();			// 확인 버튼이 눌러졌을때
};
