// KNCCSToCHDlg.h : 헤더 파일
//
#pragma once

#include "resource.h"

#include "afxcmn.h"
#include "afxwin.h"

//#include ".\..\CHWarGamePacket\Packet.h"
//#include ".\..\CHUtil\OrderManager.h"
//#include ".\..\CHUtil\Util.h"

#include <map>

#include "xSkinButton.h"
#include ".\..\KNCCSToCH\NWGWarGameIO.h"

#define MAX_UNITNUM			4

#define M_CHA00001 "CHA00001"
#define M_CHA00005 "CHA00005"
#define M_CHA00999 "CHA00999"

class CtmDistributeManager;
class CObjectManager;

class CCH232Data1001;
class CCH232Data0005;
class CCH232Data0999;

// CKNCCSToCHDlg 대화 상자
class stAmmuniList
{
public:
	char	chAmmunition[64];
	int		iAmmunition[5];	// 무기현황 [타입,인가저장량,최초수량,수급량,공급량,현재량]

	stAmmuniList() {
		int j;
		memset(chAmmunition, 0, 64);
		for(j=0; j<5; j++)
			iAmmunition[j] = 0;
	};
};

class stUnitList
{
public:
	int		iiD;				// 대상 플랫폼 식별자 인덱스 번호	0~99999
	int		iSide;				// 적아 구분
	char	chSubName[7];		// 미식별 함정 이름
	int		iView;				// 보이기 설정
	BOOL	bCheck;				// 업데이트
	DWORD	dwRecvTime;			// 표적이 수신된 시간
	CString strPacket;			// 표적 페킷(10분에 한번씩 업데이트 해주기 위해 표적 데이터 저장)

	char	chName[7];			// 대상 플랫폼 명	KDDH979
	int		iType;				// 대상 플랫폼 탑입 번호
	int		iOil[4][5];			// 유류현황 [유형(경유,가솔린,항공유,베터리)][인가저장량,최초수량,수급량,공급량,현재량]
	int		iEmbarper[3];		// 환자현황 [수용능력,현인원,회복인원]
	int		iCrewmanTot[4][2];	// 인원현황 총 [장교,부사관,병,민간][정원,현재원]
	int		iCrewman[4][9];		// 인원현황 [장교,부사관,병,민간][사망자,부상자,실종자,후송자(편승),입원자,회복자,동원자,예비자(보충),포로 그룹코드]
	int		m_iListCount[19];	// 무기현황 리스트 갯수
	std::map <int, stAmmuniList*> m_AmmuniList[19];				// 무기현황 리스트 저장용[유형]

	stUnitList() {
		iSide = 0;				// 적아 구분
		iView = FALSE;			// 보이기 설정(0:안보임, 1,2,3:적아,중립, 4:미식별)
		bCheck = FALSE;
		dwRecvTime = 0;
		strPacket = "";

		int i, j;
		for(i=0; i<19; i++)
			m_iListCount[i] = 0;
		for(i=0; i<4; i++)
		{
			for(j=0; j<5; j++)
				iOil[i][j] = 0;
		}
		for(i=0; i<4; i++)
		{
			iEmbarper[i] = 0;
			for(j=0; j<2; j++)
				iCrewmanTot[i][j] = 0;
			for(j=0; j<9; j++)
				iCrewman[i][j] = 0;
		}
		for(i=0; i<2; i++)
			iEmbarper[i] = 0;
	};

	~stUnitList() {
		int i;
		for(i=0; i<19; i++)
		{
			if(m_iListCount[i] == 0) continue;

			std::map <int, stAmmuniList*>::iterator itr = m_AmmuniList[i].begin();
			for(; itr != m_AmmuniList[i].end(); )
			{
				stAmmuniList* object = itr->second;

				m_AmmuniList[i].erase(itr++);

				delete object;
			}
			m_AmmuniList[i].clear();

			m_iListCount[i] = 0;
		}
	};
};

class CKNCCSToCHDlg : public CDialog
{
// 생성
public:
	CKNCCSToCHDlg(CWnd* pParent = NULL);				// 표준 생성자
	virtual ~CKNCCSToCHDlg();							// 소멸자

	// 대화 상자 데이터
	enum { IDD = IDD_KNCCSToCH_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원

// 구현
private:
	CtmDistributeManager *m_pManager;					// TCP/IP관련 클래스 변수

	int			m_nResultCount;							// Result 갯수

	UINT		m_uTimer;								// 타이머 ID

	int			m_iDlgX;								// 대화상자 위치 X
	int			m_iDlgY;								// 대화상자 위치 Y
	int			m_iReadData232Num;						// 232로 전달된 데이터 길이

	BOOL		m_bMenuConnet;							// 메뉴로 로그인 했나?

	DWORD		m_nSendTime;							// 데이터를 보낸 시간
	DWORD		m_dwRecvTime;							// RS232로 받은 시간

	HANDLE		fpCHLog;								// 파일 핸들 포인터(로그용)

	void deleteSocket(void);							// 소켓 삭제
	void InitSocket(void);								// 소켓 생성
	void InitValues();									// 초기값 세팅
	void sendPacket(char* cmdPacket);					// TCP/IP로 페킷 보내기
	BOOL sendPacket(char* cmdPacket, int iLen);			// TCP/IP로 페킷 보내기 (길이 지정)
	BOOL SettingNRunDistribute(BOOL bSw = FALSE);		// TCP/IP포트 바꿔 재접속		
	BOOL Sendpck(void);									// 초기 접속 패킷 전송
	void sendPing232(void);								// 단말기1에 핑메세지 전송
	void SendEofPck(void);								// 접속 종료 패킷 전송
	void sendConnetState(int bcs = 1);					// 단말기1에 접속 상태 전송
	void sendNullList(void);							// 유닛 리스트 클리어 패킷 전송
	CString GetVersionInfo(HMODULE hLib, CString csEntry);	// 프로그램 버전 정보값 세팅
	CString FormatVersion(CString cs);					// 버전 정보값 받기

	void FileOpen();									// 파일을 오픈
	void FileClose();									// 파일을 닫는다

public:
	CxSkinButton     m_SkinButton_TCP;					// 버튼 컨트롤 변수
	CxSkinButton     m_SkinButton_232;					// 버튼 컨트롤 변수

    DWORD		m_dwIP;									// IP 관련.
	CString		m_strIP;								// IP
	int			m_nPort;								// 포트
	int			m_nReNewPort;							// 최초 접속시 다시 받기 포트
	CString		m_strPortNo;							// 시리얼 포트 설정
	CString		m_strBaudRate;							// 시리얼 포트 설정
	CString		m_strParity;							// 시리얼 포트 설정
	CString		m_strDataBit;							// 시리얼 포트 설정
	CString		m_strStopBit;							// 시리얼 포트 설정
	BOOL		m_Check_Log;							// 로그남김 체크박스 변수
	BOOL		m_Check_List;							// 유닛 리스트 출력

	int			m_iListCount;							// 유닛 멥 갯수

	CNWGWarGameIO *m_Comm232;							// RS232관련 클래스 변수
	CPacketQueue232*	m_pQueue;						// TCP/IP로 받은 값을 저장하는 큐
	CPacketQueue232*	m_pRecvQueue;					// RS232로 보낼 값을 저장하는 큐

	CObjectManager*		m_pExcelManager[MAX_UNITNUM];	// 유닛 종류별로 엑셀에서 값 참조 클래스 변수 선언
	std::map <int, stUnitList*> m_UnitList;				// 유닛 리스트 저장용

	void SetButtonSkin(int iKind = 0, int iState = 0);	// 이미지 버튼 설정
	void ClearUnitList();								// 리스트 클리어

	void OnLogon();										// 로그인 대화상자에서 확인 버튼 클릭시
	void LogonOK();										// 로그인 초기 설정
	void OnProg();										// 환경 설정 대화상자에서 확인 버튼 클릭시
	BOOL Logon232OK();									// RS323 초기 설정
	void Logout232();									// RS323 접속 종료 설정
	void PrintQueueInfo();								// 큐의 크기(갯수)를 출력

	void SendResult(int iy, int im, int id, int is, int ib);	// 군수 데이터를 보내야 하면 군수 데이터를 보낸다.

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
	afx_msg void OnExitPro();

	void Send232(int ilen);								// RS323로 메세지 송신

	CPacketQueue232* GetQueue() { return m_pQueue; }	// 저장되어 있는 큐 반환
	CPacketQueue232* GetRecvQueue() { return m_pRecvQueue; }	// 저장되어 있는 큐 반환

	CCH232Data1001*		GetC1001()		{ return pCH232_1001; }		// 표적 생성 통신 메세지 클래스 변수 반환
	CCH232Data0005*		GetC0005()		{ return pCH232_0005; }		// 연동 상태 통신 메세지 클래스 변수 반환
	CCH232Data0999*		GetC0999()		{ return pCH232_0999; }		// 표적 삭제 통신 메세지 클래스 변수 반환
	CNWGWarGameIO*		GetComm232()	{ return m_Comm232; }		// RS323 클래스 변수 반환
	afx_msg void OnTimer(UINT_PTR nIDEvent);						// 윈도우 타이머 함수
	afx_msg void OnBnClickedButton1();
	CButton m_ctlClearList;
};
