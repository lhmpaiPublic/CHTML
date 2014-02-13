#pragma once
#include "afxwin.h"

#define BUFSIZE 10240000 //100		// 받아올 데이터 최대 크기
#define PORT 3000		// 포트번호 할당

// 해더파일 선언
#include <winsock2.h>
#include <iostream>

using namespace std;

// ws2_32.lib 링크
#pragma comment(lib, "ws2_32.lib")

class CCHReceiverDlg;

// PacketQueue.h: interface for the CPacketQueue class.
#include <queue>

// 큐 클래스
class CPacketQueue232
{
public:
	CPacketQueue232(int bReadFile = FALSE);			// 생성자
	virtual ~CPacketQueue232();						// 소멸자
	int		GetSize();								// 큐 사이즈 반환
	bool	IsEmpty();								// 큐가 비었는지
	char*	GetFront();								// 큐의 앞을 반환
	char*	Pop();									// 큐에서 추출
	void	Push232(char* pSrc, int nSize);			// 큐에 삽입
	void	ClearQueue(void);						// 큐 클리어

	static void	Release(char *pData);				// 데이터 삭제

	int		iCount;									// 큐의 갯수 저장 변수

	std::queue<char*> m_packetQueue;				// MFC 큐 std 변수

private:
	CRITICAL_SECTION		m_cs;					// 중첩 실행 방지
};

class CSocketServer// : public CWinThread
{
	private:
		// 변수 선언	
		WSADATA wsaData;
		SOCKET hServSock;
		SOCKADDR_IN servAddr;
		SOCKADDR_IN clientAddr;

		SOCKET hSockArray[WSA_MAXIMUM_WAIT_EVENTS]; //소켓 핸들배열 - 연결 요청이 들어올 때마다 생성되는 소켓의 핸들을 이 배열에 저장. (최대64)
		SOCKET hClntSock;
		SOCKADDR_IN clntAddr;

		WSAEVENT hEventArray[WSA_MAXIMUM_WAIT_EVENTS];	// 이벤트 배열 
		WSAEVENT newEvent;
		WSANETWORKEVENTS netEvents;

		int clntLen;
		int sockTotal;
		int index, i, iConnIndex, m_iSendCount;  
//		char message[BUFSIZE];
//		int strLen;

		CCHReceiverDlg* pCwnd;								// 메인 윈도우 포인터

		void CompressSockets(SOCKET* hSockArray, int omitIndex, int total);
		void CompressEvents(WSAEVENT* hEventArray, int omitIndex, int total);
		void ErrorHandling(char *message);

	public:
		BOOL m_bIsRun;
		BOOL m_bIsConn[WSA_MAXIMUM_WAIT_EVENTS];
		DWORD m_dwIp;
		int m_nPort;									// 포트번호
		CWinThread*	m_pCWinThread;

		CSocketServer(CCHReceiverDlg* pMain);
		~CSocketServer();
		virtual int Run();								// 스레드 함수

		BOOL SetServer();
		int StartServer();
		void StopThread();
		void SetPort(DWORD dwIp, int iport) { m_dwIp = dwIp; m_nPort = iport; }
		int GetPort(void) { return m_nPort; }
};

UINT CommThread(LPVOID p);							// 스레트 함수