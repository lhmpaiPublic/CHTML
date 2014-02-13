// CHReceiverDlg.h : 헤더 파일
//
#pragma once

#include "resource.h"

#include "afxcmn.h"
#include "afxwin.h"

#include ".\..\CHReceiver\CommDef.h"
#include ".\..\CHWarGamePacket\Packet.h"

#include <map>

#include "xSkinButton.h"

class CtmDistributeManager;
class CSocketServer;
class CPacketQueue232;

// CCHReceiverDlg 대화 상자
class CCHReceiverDlg : public CDialog
{
// 생성
public:
	CCHReceiverDlg(CWnd* pParent = NULL);				// 표준 생성자
	virtual ~CCHReceiverDlg();							// 소멸자

	// 대화 상자 데이터
	enum { IDD = IDD_CHTOKNCCS_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원

// 구현
private:
	bool		m_bLogin;								// 로그인 여부
	int			m_nResultCount;							// Result 갯수
	int			m_nOrderCount;							// Order 갯수

    CString		m_strWSId;								// 사용자관련. ID
    CString		m_strSN;								// PW
	UINT		m_nSide;								// 청, 홍군
	UINT		m_nType;								// 적아 구분

	int			m_nDelayStatus;							// delay 상태   9 :엔진 이상, 8:ennetd 이상
    int			m_nRunStatus;							// engine running status  1: 게임시작  , 2: 일시정지 , 3: 재시작 
	int			m_nInit;								// 처음초기화=2 또는 복구 초기화=4  여부

	int			m_iDlgX;								// 대화상자 위치 X
	int			m_iDlgY;								// 대화상자 위치 Y

	DWORD		m_iTestCount;							// 테스트시 필요한 변수

	BOOL		m_bMenuConnet;							// 메뉴로 로그인 했나?

	DWORD		m_nSendTime;							// 데이터를 보낸 시간
	CTime		m_CurrentTime;							// 게임 시뮬레이션 현재 시간
	double		m_GameSpeed;							// 게임 시뮬레이션 배속

	FILE *fpCHLog;										// 파일 핸들 포인터(로그용)

	void deleteSocket(void);							// 소켓 삭제
	void InitSocket(void);								// 소켓 생성
	void InitValues();									// 초기값 세팅
	void sendPacket(CPacket* cmdPacket);				// TCP/IP로 페킷 보내기
	BOOL SettingNRunDistribute(BOOL bSw = FALSE);		// TCP/IP포트 바꿔 재접속
#ifndef DEF_CSocketServer
	BOOL SettingNRunDistributeSever();
#endif
	BOOL Sendpck(void);									// 초기 접속 패킷 전송
	void SendEofPck(void);								// 접속 종료 패킷 전송
	CString GetVersionInfo(HMODULE hLib, CString csEntry);	// 프로그램 버전 정보값 세팅
	CString FormatVersion(CString cs);					// 버전 정보값 받기

#ifdef TEST_SEND_DATA
	char* m_pTestPP[126];
	UINT m_uTimer;
	BOOL m_bSendTest;
#endif

public:
	void PrintQueueInfo();								// 큐의 크기(갯수)를 출력

	CxSkinButton     m_SkinButton_TCP;					// 버튼 컨트롤 변수
	CxSkinButton     m_SkinButton_232;					// 버튼 컨트롤 변수
	CtmDistributeManager	*m_pManager;				// TCP/IP관련 클래스 변수
	CPacketQueue232			*m_pTerminalQueue;			// 연동용 단말기에 보낼 데이터 저장용
#ifdef DEF_CSocketServer
	CSocketServer			*m_pSocketServer;			// 서버용 클래스
#else
	CtmDistributeManager	*m_pSocketServer;
#endif
    DWORD		m_dwIP;									// IP 관련.
	int			m_nPort;								// 포트
	int			m_nReNewPort;							// 최초 접속시 다시 받기 포트
	int			m_dwServerIp;							// 서버 아이피
	int			m_iServerPort;							// 서버 포트
	int			m_dwClientIp;
	int			m_iClientPort;

	void SetButtonSkin(int iKind = 0, int iState = 0);	// 이미지 버튼 설정

	void OnLogon();										// 로그인 대화상자에서 확인 버튼 클릭시
	void LogonOK();										// 로그인 초기 설정
	void OnProg();										// 환경 설정 대화상자에서 확인 버튼 클릭시
	void TestCommunicate(char* lParam);					//
protected:
	HICON m_hIcon;										// 프로그램 아이콘 핸들

	// 메시지 맵 함수를 생성했습니다.
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();								// 윈도우 페인트 함수
	afx_msg HCURSOR OnQueryDragIcon();					// 윈도우 아이콘 출력 함수
	DECLARE_MESSAGE_MAP()								// 메세지 멥

public:
	LRESULT OnCommunicate(WPARAM wParam, LPARAM lParam);	// TCP/IP에 메세지 이벤트가 발생 했을때 호출되는 콜백 함수
	LRESULT OnCommunicateNumber(WPARAM wParam, LPARAM lParam);
	LRESULT OnSendQueue(WPARAM wParam, LPARAM lParam);

	virtual BOOL PreTranslateMessage(MSG* pMsg);		// 윈도우에 메세지가 발생 했을때 호출되는 함수
	afx_msg void OnLogin();								// 로그인 메뉴 항목 선택시
	afx_msg void OnProgsetup();							// 환경설정 메뉴 항목 선택시
	afx_msg void OnDestroy();							// 윈도우 종료시
	afx_msg void OnBnClickedCheck1();					// 이미지 버튼이 눌러 졌을때 호출
	afx_msg void OnBnClickedCheck2();					// 이미지 버튼이 눌러 졌을때 호출 
	afx_msg void OnSize(UINT nType, int cx, int cy);	// 윈도우 사이즈 변경시 호출
	afx_msg void OnLogout();							// 로그아웃 메뉴 항목 선택시

#ifdef TEST_SEND_DATA
	afx_msg void OnTimer(UINT nIDEvent);				// 윈도우 타이머 함수
	afx_msg void OnBnClickedButton1();
#endif
};
