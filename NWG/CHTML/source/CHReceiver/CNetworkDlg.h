#pragma once
#include "afxwin.h"


// CCNetworkDlg 대화 상자입니다.
class CCHReceiverDlg;

class CCNetworkDlg : public CDialog
{
	DECLARE_DYNCREATE(CCNetworkDlg)

public:
	CCNetworkDlg(CWnd* pParent = NULL);					// 표준 생성자입니다.
	virtual ~CCNetworkDlg();							// 표준 소멸자입니다.
// 재정의
	void OnButtonOK();
	void OnButtonCancel();								// 취소 번튼 클릭시 호출

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_IP, IDH = IDR_HTML_CNETWORKDLG };

protected:
	CCHReceiverDlg* pCwnd;								// 메인 윈도우 포인터

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual BOOL OnInitDialog();						// 대화상자 초기 설정

	DECLARE_MESSAGE_MAP()								// 메세지 멥

public:
	DWORD m_dwIPAddress;								// 아이피
	int m_iPort;										// 포트번호
	int m_iReNewPort;									// 재접속 포트번호
	int m_iServerPort;
	DWORD m_dwServerIp;
	int m_iClientPort;
	DWORD m_dwClientIp;
};
