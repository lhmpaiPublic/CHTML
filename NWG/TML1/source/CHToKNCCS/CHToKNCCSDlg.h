// CHToKNCCSDlg.h : 헤더 파일
//
#pragma once

#include "resource.h"

#include "afxcmn.h"
#include "afxwin.h"

#include ".\..\CHToKNCCS\CommDef.h"
#include ".\..\CHWarGamePacket\Packet.h"

#include <map>

#include "xSkinButton.h"
#include ".\..\CHToKNCCS\NWGWarGameIO.h"

class CtmDistributeManager;
class CKNCCSParserTool;
class COneSocket;

class CCH232Data1001;
class CCH232Data0005;
class CCH232Data0999;

class stEnvironList
{
public:
	int	Area;						//전장환경 구역		
	int	Env_Type;					//전장환경 타입(1:해상, 2:공중, 3:육상)		
	CString Name;					//전장환경명

	CString Point;					//전장환경구역좌표(그룹)

	double	Wave;					//파고		
	CString	Ebbtide;				//간조시간		
	CString	Ebbtide_Sec;			//간조시간		
	CString	Tide;					//만조시간		
	CString	Tide_Sec;				//만조시간		
	double EbbtideHigh;				//간조높이
	double EbbtideHigh_Sec;			//간조높이
	double TideHigh;				//만조높이
	double TideHigh_Sec;			//만조높이

	CString	Sunrise;				//일출		
	CString	Sunset;					//일몰		
	int	Fog;						//안개		
	int	Rain;						//강우		
	int	Snow;						//강설		
	int	Wind_direct;				//풍향		
	int	Wind_speed;					//풍속		
	int	Clould_amount;				//운량		
	int	Clould_high;				//운고		
	int airtemp;					//기온
	int airpres;					//기압
	int humidity;					//습도

	stEnvironList() {
		Name = "";
		Area = 0;					//전장환경 구역		
		Env_Type = 0;				//전장환경 타입(1:해상, 2:공중, 3:육상)		
		Wave = 0.0;					//파고		
		EbbtideHigh = 0.0;			//간조높이
		EbbtideHigh_Sec = 0.0;		//간조높이
		TideHigh = 0.0;				//만조높이
		TideHigh_Sec = 0.0;			//만조높이
		Fog = 0;					//안개		
		Rain = 0;					//강우		
		Snow = 0;					//강설		
		Wind_direct = 0;			//풍향		
		Wind_speed = 0;				//풍속		
		Clould_amount = 0;			//운량		
		Clould_high = 0;			//운고		
		airtemp = 0;				//기온
		airpres = 0;				//기압
		humidity = 0;				//습도
	};
};

// CCHToKNCCSDlg 대화 상자
class CCHToKNCCSDlg : public CDialog
{
// 생성
public:
	CCHToKNCCSDlg(CWnd* pParent = NULL);				// 표준 생성자
	virtual ~CCHToKNCCSDlg();							// 소멸자

	// 대화 상자 데이터
	enum { IDD = IDD_CHTOKNCCS_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원

// 구현
private:
	CPacketQueue232* m_pSocket; 
	CtmDistributeManager *m_pManager;					// TCP/IP관련 클래스 변수
	COneSocket			 *m_pOneSocket;
	CKNCCSParserTool	 *m_pParserTool;				// 파싱관련 클래스 변수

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
	int			m_iSend232Count;						// 232로 보낸 데이터 갯수
	CTime		m_CurrentTime;							// 게임 시뮬레이션 현재 시간
	double		m_GameSpeed;							// 게임 시뮬레이션 배속

	HANDLE		fpCHLog;								// 파일 핸들 포인터(로그용)

	void deleteSocket(void);							// 소켓 삭제
	void InitSocket(void);								// 소켓 생성
	void InitValues();									// 초기값 세팅
	void sendPacket(CPacket* cmdPacket);				// TCP/IP로 페킷 보내기
	BOOL SettingNRunDistribute(BOOL bSw = FALSE);		// TCP/IP포트 바꿔 재접속
	BOOL Sendpck(void);									// 초기 접속 패킷 전송
	void SendEofPck(void);								// 접속 종료 패킷 전송
	CString GetVersionInfo(HMODULE hLib, CString csEntry);	// 프로그램 버전 정보값 세팅
	CString FormatVersion(CString cs);					// 버전 정보값 받기
	BOOL IsFillterOrder(char *pData);					// 필터링에 걸리는 패킷인가 검사

	void SendNullList232(int bSw);						// 리스트 전체 삭제 전송

	void PrintQueueInfo();								// 큐의 크기(갯수)를 출력

	void FileOpen();									// 파일을 오픈
	void FileClose();									// 파일을 닫는다

#ifdef TEST_SEND_DATA
	char* m_pTestPP[126];
	UINT m_uTimer;
	BOOL m_bSendTest;
#endif

public:
	CxSkinButton     m_SkinButton_TCP;					// 버튼 컨트롤 변수
	CxSkinButton     m_SkinButton_232;					// 버튼 컨트롤 변수

    DWORD		m_dwIP;									// IP 관련.
	int			m_nPort;								// 포트
	int			m_nReNewPort;							// 최초 접속시 다시 받기 포트
	CString		m_strPortNo;							// 시리얼 포트 설정
	CString		m_strBaudRate;							// 시리얼 포트 설정
	CString		m_strParity;							// 시리얼 포트 설정
	CString		m_strDataBit;							// 시리얼 포트 설정
	CString		m_strStopBit;							// 시리얼 포트 설정
	BOOL		m_Check_Router;							// 라우터 체크박스 변수
	BOOL		m_Check_Log;							// 로그남김 체크박스 변수

	int			m_iEnvironCount;						// 유닛 멥 갯수

	CNWGWarGameIO *m_Comm232;							// RS232관련 클래스 변수
	CPacketQueue232*	m_pQueue;						// TCP/IP로 받은 값을 저장하는 큐
	CPacketQueue232*	m_pRecvQueue;					// RS232로 보낼 값을 저장하는 큐
	std::map <int, stEnvironList*> m_EnvironList;		// 전장환경 리스트 저장용

	int m_iProgOrderCodeNum[2][MAX_TAPCOUNT][MAX_ODER_NUM_COUNT];	// 필터링 명령 번호 저장 [0], 필터링 체크박스 참조 인덱스 [1]
	BOOL m_bRadio[MAX_TAPCOUNT][MAX_RADIOCOUNT];		// 필터링 체크 여부 저장

	void SetButtonSkin(int iKind = 0, int iState = 0);	// 이미지 버튼 설정
	void ClearEnvironList();							// 리스트 클리어

	void OnLogon();										// 로그인 대화상자에서 확인 버튼 클릭시
	void LogonOK();										// 로그인 초기 설정
	void OnProg();										// 환경 설정 대화상자에서 확인 버튼 클릭시
	void Logon232OK();									// RS323 초기 설정
	void Logout232();									// RS323 접속 종료 설정

protected:
	HICON m_hIcon;										// 프로그램 아이콘 핸들

	CCH232Data1001 *pCH232_1001;						// 표적 생성 통신 메세지 클래스 변수
	CCH232Data0005 *pCH232_0005;						// 연동 상태 통신 메세지 클래스 변수
	CCH232Data0999 *pCH232_0999;						// 표적 삭제 통신 메세지 클래스 변수

	// 메시지 맵 함수를 생성했습니다.
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();								// 윈도우 페인트 함수
	afx_msg HCURSOR OnQueryDragIcon();					// 윈도우 아이콘 출력 함수
	DECLARE_MESSAGE_MAP()								// 메세지 멥

public:
	// 상대방의 연결여부 이벤트 수신
	LRESULT OnPeSocketConnect(WPARAM wParam, LPARAM lParam);
	// 상대방의 연결요청 이벤트수신
	LRESULT OnPeSocketAccept(WPARAM wParam, LPARAM lParam);
	// 상대방의 종료요청 이벤트수신
	LRESULT OnPeSocketClose(WPARAM wParam, LPARAM lParam);
	// 상대방의 수신요청 이벤트수신
	LRESULT OnPeSocketReceive(WPARAM wParam, LPARAM lParam);

	LRESULT OnCommunicate(WPARAM wParam, LPARAM lParam);	// TCP/IP에 메세지 이벤트가 발생 했을때 호출되는 콜백 함수
	LRESULT OnCommunicate232(WPARAM wParam, LPARAM lParam);	// RS323에 메세지 이벤트가 발생 했을때 호출되는 콜백 함수
	LRESULT	OnThreadClosed(WPARAM length, LPARAM lpara);	// 스레드 종료 이벤트가 발생 했을때 호출되는 콜백 함수
	LRESULT	OnReceive232(WPARAM length, LPARAM lpara);	// RS323에 수신 메세지 이벤트가 발생 했을때 호출되는 콜백 함수
	LRESULT	OnQueueProg(WPARAM length, LPARAM lpara);	// 큐에 데이터 저장 이벤트가 발생 했을때 호출되는 콜백 함수
	virtual BOOL PreTranslateMessage(MSG* pMsg);		// 윈도우에 메세지가 발생 했을때 호출되는 함수
	afx_msg void OnLogin();								// 로그인 메뉴 항목 선택시
	afx_msg void OnProgsetup();							// 환경설정 메뉴 항목 선택시
	afx_msg void OnDestroy();							// 윈도우 종료시
	afx_msg void OnBnClickedCheck1();					// 이미지 버튼이 눌러 졌을때 호출
	afx_msg void OnBnClickedCheck2();					// 이미지 버튼이 눌러 졌을때 호출 
	afx_msg void OnSize(UINT nType, int cx, int cy);	// 윈도우 사이즈 변경시 호출
	afx_msg void OnLogout();							// 로그아웃 메뉴 항목 선택시

	void Send232(int ilen);								// RS323로 메세지 송신

	CString GetWSId() { return m_strWSId; }				// 저장되어 있는 사용자 ID 반환
	CString GetSN() { return m_strSN; }					// 저장되어 있는 사용자 PW 반환
	UINT GetSide() { return m_nSide; }					// 저장되어 있는 사용자 청, 홍군 반환
	UINT GetType() { return m_nType; }					// 저장되어 있는 사용자 적아 구분 반환
	CPacketQueue232* GetQueue() { return m_pQueue; }	// 저장되어 있는 큐 반환
	CPacketQueue232* GetRecvQueue() { return m_pRecvQueue; }	// 저장되어 있는 큐 반환

	CCH232Data1001*		GetC1001()		{ return pCH232_1001; }		// 표적 생성 통신 메세지 클래스 변수 반환
	CCH232Data0005*		GetC0005()		{ return pCH232_0005; }		// 연동 상태 통신 메세지 클래스 변수 반환
	CCH232Data0999*		GetC0999()		{ return pCH232_0999; }		// 표적 삭제 통신 메세지 클래스 변수 반환
	CKNCCSParserTool*	GetParserTool()	{ return m_pParserTool; }	// 파싱 클래스 변수 반환
	CNWGWarGameIO*		GetComm232()	{ return m_Comm232; }		// RS323 클래스 변수 반환
#ifdef TEST_SEND_DATA
	afx_msg void OnTimer(UINT nIDEvent);				// 윈도우 타이머 함수
	afx_msg void OnBnClickedButton2();
#endif
	afx_msg void OnFillter();							// 필터 메뉴 항목 선택시
	afx_msg void OnBnClickedButton1();
	CButton m_ctlClearList;
};
