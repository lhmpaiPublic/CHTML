#if !defined(NWGWARGAMEIO_H__917AB8FF_5688_4cc2_AF3B_E58266EED17B__INCLUDED_)
#define NWGWARGAMEIO_H__917AB8FF_5688_4cc2_AF3B_E58266EED17B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PYH_Comm.h : header file
//

//#ifdef	AFX_EXT_CLASS
//	#undef	AFX_EXT_CLASS
//	#ifdef	CHWARGAME_PACKET_IMPL
//	#define	AFX_EXT_CLASS	AFX_CLASS_EXPORT
//	#else
//		#define	AFX_EXT_CLASS	AFX_CLASS_IMPORT
//	#endif
//#endif

#include <afxmt.h>

#define	MAXBUF		65536 // 50000
#define	InBufSize	MAXBUF
#define	OutBufSize	MAXBUF
#define ASCII_XON	0x11
#define ASCII_XOFF	0x13
#define	WM_MYRECEIVE	(WM_USER+1)
#define	WM_MYCLOSE		(WM_USER+2)
#define	WM_MYQUEUEPROG	(WM_USER+3)

#define	PING			9999
#define	SEND_ERROR		'0'
#define	SEND_DONE		'1'
#define	SEND_RESEND		'2'
#define	MAX_ERROR_COUNT	5

class CKNCCSToCHDlg;

// PacketQueue.h: interface for the CPacketQueue class.
#include <queue>

// 큐 클래스
class CPacketQueue232
{
public:
	CPacketQueue232(int bReadFile = 0);				// 생성자
	virtual ~CPacketQueue232();						// 소멸자
	int		GetSize();								// 큐 사이즈 반환
	bool	IsEmpty();								// 큐가 비었는지
	char*	GetFront();								// 큐의 앞을 반환
	char*	Pop();									// 큐에서 추출
	void	Push232(char* pSrc, int nSize);			// 큐에 삽입
	void	ClearQueue(char* chFile = NULL);		// 큐 클리어

	static void	Release(char *pData);				// 데이터 삭제

	int		iCount;									// 큐의 갯수 저장 변수
	UINT	m_iProgCount;							// 큐의 처리 갯수 저장 변수

	std::queue<char*> m_packetQueue;				// MFC 큐 std 변수
private:
	CRITICAL_SECTION		m_cs;					// 중첩 실행 방지
};

/////////////////////////////////////////////////////////////////////////////
// CNWGWarGameIO command target
// RS232관련 클래스
class CNWGWarGameIO : public CCmdTarget
{
	DECLARE_DYNCREATE(CNWGWarGameIO)

	CNWGWarGameIO() {};								// protected constructor used by dynamic creation
	CNWGWarGameIO(CString port,CString baudrate,CString parity,CString databit,CString stopbit);	// 생성자
	~CNWGWarGameIO();								// 소멸자

private:
	CKNCCSToCHDlg*		m_pMainView;				// 메인 윈도우 포인터
	BOOL				m_bRun;						// 스레드가 실행중인가

	void CloseThread(CWinThread* pCWinThread);		// 스레드 정지
	void ClearZero(int iSize);						// 특정문자 추출
	
// Attributes
public:
	CWinThread*			m_pCWinThread232;			// RS232 송신용 스레드 변수
	CWinThread*			m_pCWinThread_Recv;			// RS232 수신용 스레드 변수

	CPacketQueue232*	m_pQueue;					// RS232 송신 저장용 큐
	CPacketQueue232*	m_pRecvQueue;				// RS232 수신 저장용 큐
//	FILE*				hfile;						// 로그 파일 포인터
	HANDLE				hfile;						// 로그 파일 포인터

	CString				MakeEDX(char *chEDX);		// 청해 메세지를 EDX 메세지 형식으로 변환
	CString				MakeKDCCSName(int iOder, char* chEDX);	// 청해 유닛 이름을 KNCCS 유닛 이름으로 변환

	HANDLE	m_hComDev;								// RS232 핸들
	HWND	m_hWnd;									// 윈도우 핸들
												
	BOOL	m_bIsOpenned;							// RS232가 열려있나
	BOOL	m_bSendMessage;							// 송신을 했나?
	BOOL	m_bSendMessageProg;						// 송신 메세지 처리를 끝냈나?
	int		m_iSendMessageProgTCP;					// TCP 송신 메세지 처리를 끝냈나?
	int		m_iErrorCount;							// 전송 에러 횟수 정책으로 정한 횟수만큼 에러가 나면 메세지 출력

	CString	m_sComPort;								// 시리얼 PortNo 설정
	CString	m_sBaudRate;							// 시리얼 BaudRate 설정
	CString	m_sParity;								// 시리얼 Parity 설정
	CString	m_sDataBit;								// 시리얼 DataBit 설정
	CString	m_sStopBit;								// 시리얼 StopBit 설정
	BOOL	m_bFlowChk;								// 핸드쉐이크를 가능하게 하나?

	OVERLAPPED m_OLR, m_OLW;						// RS232 이벤트 분리용 변수
	char	m_sInBuf[MAXBUF*2];						// RS232 송수신 임시 버퍼
	int		m_nLength;								// 송수신된 데이터 길이
	int		m_iRecvDataLen;							// 수신된 데이터 길이
	CEvent*	m_pEvent;								// RS232 이벤트 변수

	int		m_iSend232Count;						// RS232로 받은 메세지 갯수
	int     m_iReflashCount;

// Operations
public:
	void Clear();									// 송수신 임시 버퍼 초기화
	void SetSubscriber(CKNCCSToCHDlg* pMainView);	// 메인 윈도우 설정
	void SetQueue(CPacketQueue232* pQueue, CPacketQueue232* pQueueRe);	// 저장할 큐 포인터 설정
	int InputQueue(LPSTR inbuf, int len, BOOL bLock = FALSE);			// 큐에 데이터 삽입
	int Receive(LPSTR inbuf, int len, BOOL bLock = FALSE);				// 데이터 수신 처리
	int ReceiveQueue(int len, BOOL bLock = FALSE);	// 데이터 수신 큐에 처리
	BOOL Send(LPCTSTR outbuf, int len);				// 데이터 송신
	BOOL Create(HWND hWnd);							// RS232 포트 열기
	void HandleClose();								// RS232 포트 닫기
	void Close();									// RS232 초기화
	void ResetSerial();								// RS232 설정 변경

	HWND GetMainHWND() { return m_hWnd; }			// 윈도우 핸들 반환
	BOOL GetIsOpenned() { return m_bIsOpenned; }	// RS232가 열려있는지 반환
	BOOL GetSendMessage() { return m_bSendMessage; }				// 송신을 했는지 반환
	BOOL GetSendMessageProg() { return m_bSendMessageProg; }		// 송신 메세지 처리를 끝냈는지 반환
	BOOL GetSendMessageProgTCP() { return m_iSendMessageProgTCP; }	// TCP 송신 메세지 처리를 끝냈는지 반환
	BOOL GetErrorCount() { return m_iErrorCount; }	// 에러난 횟수 반환
	CPacketQueue232* GetQueue() { return m_pQueue; }				// RS232 송신 저장용 큐 반환
	CPacketQueue232* GetRecvQueue() { return m_pRecvQueue; }		// RS232 수신 저장용 큐 반환
	void SetSendMessage(BOOL bSw) { CSingleLock lockObj((CSyncObject*)m_pEvent, FALSE); lockObj.Lock(); m_bSendMessage = bSw; lockObj.Unlock(); }		// 메세지 송신 설정
	void SetErrorCount(int iCount) { CSingleLock lockObj((CSyncObject*)m_pEvent, FALSE); lockObj.Lock(); m_iErrorCount = iCount; lockObj.Unlock(); }	// 에러난 횟수 설정

	void WriteErr_Log(char* chEDX, CString Msg);	// 에러 로그 파일에 저장
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CNWGWarGameIO)
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CNWGWarGameIO)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()							// 메세지 멥
};

UINT CommThread(LPVOID p);						// RS232 스레트 함수
UINT CommThreadRecv(LPVOID lpData);				// 수신 스레트 함수

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(NWGWARGAMEIO_H__917AB8FF_5688_4cc2_AF3B_E58266EED17B__INCLUDED_)
