#pragma once
#include "afxcmn.h"
#include "afxwin.h"

// CCNetworkDlg 대화 상자입니다.
class CKNCCSToCHDlg;

class CCNetworkDlg : public CDialog
{
	DECLARE_DYNCREATE(CCNetworkDlg)

public:
	CCNetworkDlg(CWnd* pParent = NULL);		// 표준 생성자입니다.
	virtual ~CCNetworkDlg();				// 표준 소멸자입니다.
// 재정의
	void OnButtonOK();
	void OnButtonCancel();					// 취소 번튼 클릭시 호출

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_IP, IDH = IDR_HTML_CNETWORKDLG };

	CString		m_strPortNo;							// 시리얼 포트 설정
	CString		m_strBaudRate;							// 시리얼 포트 설정
	CString		m_strParity;							// 시리얼 포트 설정
	CString		m_strDataBit;							// 시리얼 포트 설정
	CString		m_strStopBit;							// 시리얼 포트 설정

protected:
	CKNCCSToCHDlg* pCwnd;								// 메인 윈도우 포인터

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual BOOL OnInitDialog();						// 대화상자 초기 설정

	void SearchPort(void);								// 실행되는 PC에 있는 시리얼 포트 검색

	DECLARE_MESSAGE_MAP()								// 메세지 멥
public:
	CComboBox m_ctrPortNo;								// 시리얼 PortNo 콤보박스
	CComboBox m_ctrBaudRate;							// 시리얼 BaudRate 콤보박스
	CComboBox m_ctrParity;								// 시리얼 Parity 콤보박스
	CComboBox m_ctrDataBit;								// 시리얼 DataBit 콤보박스
	CComboBox m_ctrStopBit;								// 시리얼 StopBit 콤보박스
														
//	DECLARE_DHTML_EVENT_MAP()							
	afx_msg void OnCbnSelchangeCombo1();				// 시리얼 PortNo 콤보박스값 변경시
	afx_msg void OnCbnSelchangeCombo2();				// 시리얼 BaudRate 콤보박스값 변경시
	afx_msg void OnCbnSelchangeCombo3();				// 시리얼 Parity 콤보박스값 변경시
	afx_msg void OnCbnSelchangeCombo4();				// 시리얼 DataBit 콤보박스값 변경시
	afx_msg void OnCbnSelchangeCombo5();				// 시리얼 StopBit 콤보박스값 변경시

public:
	DWORD m_dwIPAddress;								// 아이피
	int m_iPort;										// 포트번호
	int m_iReNewPort;									// 재접속 포트번호
	CIPAddressCtrl ctrIPAddress;						// 아이피주소 컨트롤 변수
	// 로그 체크박스 변수
	BOOL m_Check_Log;
	BOOL m_Check_List;
	// 로그 체크박스 컨트롤 변수
	CButton m_ctrLog;
	afx_msg void OnBnClickedCheckLog();
	CButton m_ctrList;
	afx_msg void OnBnClickedCheckList();
};
