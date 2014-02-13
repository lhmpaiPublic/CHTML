#pragma once

#ifdef	AFX_EXT_CLASS
	#undef	AFX_EXT_CLASS
	#ifdef	CHWARGAME_COMMUNICATION_
	#define	AFX_EXT_CLASS	AFX_CLASS_EXPORT
	#else
		#define	AFX_EXT_CLASS	AFX_CLASS_IMPORT
	#endif
#endif

class CCHReceiverDlg;

class CtmDistributeThread;
class CNaviClient;

// TCP/IP 통신 클래스
class  AFX_EXT_CLASS CtmDistributeManager
{
public:
	CtmDistributeManager(void);						// 생성자
	~CtmDistributeManager(void);					// 소멸자

////// Implementation
private:
	void	Initialize();							// 초기 설정
	void	Finalize();								// 소멸전 클리어

// Thread Sync
private:
	CRITICAL_SECTION		m_cs;					// 중첩 실행 방지

// 통신을 담당하는 Socket 변수
private:
	CNaviClient*	m_pSocket;

// 큐에 쌓인 데이터를 추출하기 위한 쓰레드 변수
private:
	CtmDistributeThread*	m_pDistributeThread;

// 데이터를 분배해야 하는 Subscriber 변수
private:
	CCHReceiverDlg*	m_pMainView;

// 네트웍 데이터 - IP, running Check
private:
	CString		m_strIP;							// IP값 문자열
	DWORD		m_dIP;								// IP값 DWORD
	int			m_nPort;							// 포트
	BOOL		m_bConnect;							// 연결 되었나?
	BOOL		m_bServer;

	BOOL	KillThread(CWinThread* pThread, int waitTime /* msec */);	// 스레드 정지
	
public:
	/// 연결 확인 여부
	BOOL	GetIsConnected();
	// 분배해야할 Subscriber 설정
	void	SetSubscriber(CCHReceiverDlg* pMainView);

	// 네트웍 IP 셋팅  -> 추후 데이터 전달 처리 모델의 발전에 따라 확장...
	void	SetNetworkConfig(CString strIP, int nPort, BOOL bServer = FALSE);
	// 네트웍 IP 셋팅
	void	SetNetworkConfig(DWORD dIP, int nPort, BOOL bServer = FALSE);

	// Manager 실행 함수...
	BOOL	ExecuteManager();
	// Manager 정지 함수
	void	StopManager();

	// 네트웍 연결이 끊어진걸 전달받는 함수...
	void	OnCloseNetwork();
	// 데이터 전송 여부 세팅
	void	SetSendData(BOOL bSend);
	// 데이터 전송 여부 받기
	BOOL	GetSendData();

	// 소켓 포인터 반환
	CNaviClient*	GetSocket();
	// 현재 연결되어져있는 포트정보를 얻는다.
	int GetPort(void);
};
