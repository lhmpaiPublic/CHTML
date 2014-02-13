#pragma once
#include "afxwin.h"

//#include ".\..\CHWarGamePacket\ItemConst.h"

// CtmLogInDlg 대화 상자입니다.
class CtmLogInDlg : public CDialog
{
	DECLARE_DYNAMIC(CtmLogInDlg)

public:
	CtmLogInDlg(CWnd* pParent = NULL);		// 표준 생성자입니다.
	virtual ~CtmLogInDlg();					// 표준 소멸자입니다.

/////  로그인 파일을 읽어서 게임어 타입을 저장하는 변수
public:
	UINT	m_nType;						// 사용자관련. ID
	UINT	m_nSide;						// PW
	CString m_strWSId;						// 청, 홍군
	CString m_strSN;						// 적아 구분
											
protected:									
	void	TestFunction();					// 테스트용
	BOOL	CheckLogIn();					// 로그인 정보 확인

public:
	static CtmLogInDlg* getInstance();		// CtmLogInDlg 클래스 반환 함수
	static void attach(CtmLogInDlg* pCtmLogInDlg);		// CtmLogInDlg클래스 적용

// 대화 상자 데이터입니다.
	enum { IDD = IDD_LOGINDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()					// 메세지 멥
public:
	virtual BOOL OnInitDialog();			// 대화상자 초기 설정
											
public:										
	CString m_strID;						// 로그인 성공시 ID저장
	CString m_strPassWord;					// 로그인 성공시 PW저장
	BOOL	m_bLinkLogin;					// 로그인 성공인지 여부 저장
public:										
	afx_msg void OnBnClickedOk();			// 확인 버튼 클릭시 
	afx_msg void OnBnClickedCancel();		// 취소 버튼 클릭시 
};
