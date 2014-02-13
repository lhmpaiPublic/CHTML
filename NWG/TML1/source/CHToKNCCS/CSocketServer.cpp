//////////////////////////////////////////////////////////////////////////////////////////////////
// 
//	비동기 소켓 서버
//	열혈강의 TCP/IP 21장의 예제를 클레스화
//	일단 에코 서버이며. 167 번째 줄에서 서버에서 해줄 코드를 입력하면 될듯..
//	
#include "stdafx.h"
#include "CSocketServer.h"
#include ".\CSocketServer.h"
#include ".\..\CHWarComm\CtmDistributeManager.h"

#include "CHReceiverDlg.h"

CSocketServer::CSocketServer(CCHReceiverDlg* pMain)
{
	sockTotal=0;
	m_dwIp = 0;
	m_nPort = 0;
	m_bIsRun = FALSE;
	iConnIndex = 0;

	for(int i=0; i<WSA_MAXIMUM_WAIT_EVENTS; i++)
		m_bIsConn[i] = FALSE;

	pCwnd = pMain;
//	CreateThread();
}

CSocketServer::~CSocketServer()
{
	if(m_bIsRun)
	{
//		WSACleanup();

		m_bIsRun = FALSE;
//		StopThread();
	}
}

int CSocketServer::Run()
{
	if(m_nPort != 0)
		return StartServer();
	else
		AfxMessageBox("포트번호 설정이 필요합니다.");
	return 0;
}

void CSocketServer::StopThread()
{
//	WSACleanup();

//	DWORD dwRetCode;
//	dwRetCode = ::WaitForSingleObject(m_hThread, 2000);

//	if(dwRetCode == WAIT_TIMEOUT)
//		::TerminateThread(m_hThread,0);
}

BOOL CSocketServer::SetServer()
{
	// 윈속 초기화 (성공시 0, 실패시 에러 코드리턴)
	if(WSAStartup(MAKEWORD(2, 2), &wsaData) != 0){
		ErrorHandling("WSAStartup() error!");
		WSACleanup();
		return 0;
	}
#ifdef DEF_TCPIP	
	// 소켓 생성 (성공시 핸들을, 실패시 "INVALID_SOCKET" 반환)
	hServSock = socket(PF_INET, SOCK_STREAM, 0);
#else
	hServSock = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
#endif
	// 소켓 생성 실패 처리
	if(hServSock==INVALID_SOCKET){
		ErrorHandling("socket() error");
		WSACleanup();
		return 0;
	}

	// 소켓 통신을 위한 기본 정보 
	servAddr.sin_family = AF_INET;
	if(m_dwIp != 0)
		servAddr.sin_addr.s_addr = htonl(m_dwIp);
	else
		servAddr.sin_addr.s_addr = htonl(INADDR_ANY);
	servAddr.sin_port = htons(m_nPort);

	// 주소와 Port 할당 (바인드!!)
//	if(bind(hServSock, (struct sockaddr *) &servAddr, sizeof(servAddr))==SOCKET_ERROR){
//		ErrorHandling("bind() error");
//		WSACleanup();
//		return 0;
//	}

	// 이벤트 발생을 확인 (성공시 0, 실패시 "SOCKET_ERROR" 반환)
	newEvent = WSACreateEvent();
	if(WSAEventSelect(hServSock, newEvent, FD_ACCEPT)==SOCKET_ERROR){
		ErrorHandling("WSAEventSelect() error");
		WSACleanup();
		return 0;
	}

#ifdef DEF_TCPIP
	// 연결 대기 요청 상태로의 진입 (신호가 들어올때까지 대기)
	if(listen(hServSock, 5)==SOCKET_ERROR){
		ErrorHandling("listen() error");
		WSACleanup();
		return 0;
	}
#else
	clientAddr.sin_family = AF_INET;
	clientAddr.sin_addr.s_addr = htonl(pCwnd->m_dwClientIp);
	clientAddr.sin_port = htons(pCwnd->m_iClientPort);
#endif

	return TRUE;
}

int CSocketServer::StartServer()
{
	// 서버 소켓 핸들 정보
	hSockArray[sockTotal]=hServSock;

	// 이벤트 오브젝트 핸들 정보
	hEventArray[sockTotal]=newEvent;

	// 전체 소켓수
	sockTotal++;
	m_bIsRun = TRUE;

	pCwnd->SetButtonSkin(BUTTON_232, STATE_CONN);
	pCwnd->m_SkinButton_232.Invalidate();
	//UpdateWindow(pCwnd->m_SkinButton_232.m_hWnd);

	char message[1024];
	BOOL bSend[WSA_MAXIMUM_WAIT_EVENTS];
	for(i=0; i<WSA_MAXIMUM_WAIT_EVENTS; i++)
		bSend[i] = FALSE;

	// 루프
	while(m_bIsRun)
	{
#ifdef DEF_TCPIP
		if(sockTotal < 2 || m_iSendCount >= 10)
		{
			m_iSendCount = 0;

			// 이벤트 종류 구분하기(WSAWaitForMultipleEvents)
			//index = WSAWaitForMultipleEvents(sockTotal, hEventArray, FALSE, WSA_INFINITE, FALSE);
			if(sockTotal < 2)
				index = WSAWaitForMultipleEvents(sockTotal, hEventArray, FALSE, 100, FALSE);
			else
				index = WSAWaitForMultipleEvents(sockTotal, hEventArray, FALSE, 10, FALSE);
			index = index-WSA_WAIT_EVENT_0;

			for(i=index; i<sockTotal; i++)
			{
				if(sockTotal < 2)
					index = WSAWaitForMultipleEvents(1, &hEventArray[i], TRUE, 100, FALSE);
				else
					index = WSAWaitForMultipleEvents(1, &hEventArray[i], TRUE, 10, FALSE);
				
				if((index==WSA_WAIT_FAILED || index==WSA_WAIT_TIMEOUT)) continue;
				else
				{
					index = i;
					WSAEnumNetworkEvents(hSockArray[index], hEventArray[index], &netEvents);

					// 초기 연결 요청의 경우.
					if(netEvents.lNetworkEvents & FD_ACCEPT) 
					{
						if(netEvents.iErrorCode[FD_ACCEPT_BIT] != 0)
						{
							TRACE("Accept Error");
							break;
						}

						clntLen = sizeof(clntAddr);
						
						// 연결을 수락 (accept | 성공시 소켓핸들 실패시 "INVALID_SOCKET" 반환)
						hClntSock = accept(hSockArray[index], (SOCKADDR*)&clntAddr, &clntLen);

						// 이벤트 커널 오브젝트 생성(WSACreateEvent)
						newEvent=WSACreateEvent();

						// 이벤트 발생 유무 확인(WSAEventSelect)
						WSAEventSelect(hClntSock, newEvent, FD_READ|FD_WRITE|FD_CLOSE);

						hEventArray[sockTotal]=newEvent;
						hSockArray[sockTotal]=hClntSock;
						iConnIndex = sockTotal;
						sockTotal++;

						pCwnd->m_pManager->SetSendData(TRUE);
						pCwnd->SetButtonSkin(BUTTON_232, STATE_ON);
						pCwnd->m_SkinButton_232.Invalidate();
					
						TRACE("새로 연결된 소켓의 핸들 %d \n", hClntSock);
	//					CString srtTmp;
	//					srtTmp.Format("접소자수 : %d", sockTotal-1);
	//					AfxMessageBox(srtTmp);
					}
					
					// 데이터 전송해올 경우.
					if(netEvents.lNetworkEvents & FD_READ) 
					{
						if(netEvents.iErrorCode[FD_READ_BIT] != 0)
						{
							TRACE("Read Error");
							break;
						}
	//////////////////////////////////////////////////////////////////////////////////////////////////
	//		서버 작업은 여기서 다하겠지..
						// 데이터를 받음 (message에 받은 데이터를 담음)
						int strLen;
#ifdef DEF_TCPIP
						strLen=recv(hSockArray[index-WSA_WAIT_EVENT_0], message, sizeof(message), 0);
#else
						int iClen = sizeof(clientAddr);
						strLen=recvfrom(hSockArray[index-WSA_WAIT_EVENT_0], message, sizeof(message), 0, (struct sockaddr *)&clientAddr, &iClen);
#endif
						// 데이터 끝에 널값 입력
						message[strLen]=0;
						
	//					// 에코(데이터를준 클라이언트에 다시 데이터쏘기)
	//					send(hSockArray[index-WSA_WAIT_EVENT_0], message, strLen,0);
	//					
	//					// 예의상 화면에도 한번 보여줘야지
	//					cout<<message;

						bSend[index] = FALSE;
						if(pCwnd && sockTotal > 1)
						{
							if(pCwnd->m_pTerminalQueue->iCount > 0)// >IsEmpty())
							{
								char *pBuff = pCwnd->m_pTerminalQueue->GetFront();
								int ir;
#ifdef DEF_TCPIP
								ir = send(hSockArray[index-WSA_WAIT_EVENT_0], pBuff, (int)strlen(pBuff), 0);
#else
								ir = sendto(hSockArray[iConnIndex], pBuff, (int)strlen(pBuff), 0, (struct sockaddr *)&clientAddr, sizeof(clientAddr));
#endif
								if(ir != SOCKET_ERROR)
								{
									pCwnd->m_pTerminalQueue->Pop();
									delete pBuff;
									m_iSendCount++;
								}
								else
								{
									TRACE("ir1 = %d\n", WSAGetLastError());
								}
								bSend[index] = TRUE;
								pCwnd->PrintQueueInfo();
							}
						}
						else
							TRACE("sockTotal = %d\n", sockTotal);
	//////////////////////////////////////////////////////////////////////////////////////////////////
					}

					// 연결 종료 요청의 경우.
					if(netEvents.lNetworkEvents & FD_CLOSE)
					{
						WSACloseEvent(hEventArray[index]);
						
						// 소켓 종류
						closesocket(hSockArray[index]);
						TRACE("종료 된 소켓의 핸들 %d \n", hSockArray[index]);

						iConnIndex = 0;
						m_iSendCount = 0;
						sockTotal--;
						
						// 배열 정리.
						CompressSockets(hSockArray, index, sockTotal);
						CompressEvents(hEventArray, index, sockTotal);

						pCwnd->SetButtonSkin(BUTTON_232, STATE_CONN);
						pCwnd->m_SkinButton_232.Invalidate();

						if(netEvents.iErrorCode[FD_CLOSE_BIT] != 0)
						{
							TRACE("Close Error = %d\n", WSAGetLastError());
	//						TRACE("Close Error");
							break;
						}

					}
				}//else
			}//for
		}
#endif
#ifdef DEF_TCPIP
		if(iConnIndex != 0)
#endif
		{
#ifdef DEF_TCPIP
			if(pCwnd && sockTotal > 1)
#else
			if(pCwnd)
#endif
			{
				if(pCwnd->m_pTerminalQueue->iCount > 0 && m_iSendCount < 10)// >IsEmpty())
				{
					char *pBuff = pCwnd->m_pTerminalQueue->GetFront();
					int ir;
#ifdef DEF_TCPIP
					ir = send(hSockArray[iConnIndex], pBuff, (int)strlen(pBuff), 0);
#else
					SOCKADDR_IN clientAddr2 = clientAddr;
					ir = sendto(hSockArray[iConnIndex], pBuff, (int)strlen(pBuff), 0, (struct sockaddr *)&clientAddr2, sizeof(clientAddr2));
#endif
					if(ir != SOCKET_ERROR)
					{
						pCwnd->m_pTerminalQueue->Pop();
						delete pBuff;
//						m_iSendCount++;
						Sleep(10);
					}
					else
					{
						TRACE("ir2 = %d\n", WSAGetLastError());
					}
					bSend[iConnIndex] = TRUE;
					pCwnd->PrintQueueInfo();
				}
				//else
				//{
				//	if(bSend[iConnIndex] == FALSE)
				//		TRACE("bSend[%d] = %d\n", iConnIndex, bSend[iConnIndex]);
				//}
			}
			else
				TRACE("sockTotal = %d\n", sockTotal);
		}
	}//while
  
	// 할당 받은 리소스 반환.
	WSACleanup();
	
	return 0;
}

/************************************
/* 
/*	CompressSockets
/*
*/
void CSocketServer::CompressSockets(SOCKET* hSockArray, int omitIndex, int total)
{
	int i;
	
	for(i=omitIndex; i<total; i++)
	{
		hSockArray[i]=hSockArray[i+1];
	}
}

/************************************
/* 
/*	CompressEvents
/*
*/
void CSocketServer::CompressEvents(WSAEVENT* hEventArray, int omitIndex, int total)
{
	int i;

	for(i=omitIndex; i<total; i++)
	{
		hEventArray[i]=hEventArray[i+1];
	}
}

/************************************
/* 
/*	ErrorHandling
/*
*/
void CSocketServer::ErrorHandling(char *message)
{	
//	fputs(message, stderr);
//	fputc('\n', stderr);
	AfxMessageBox(message);
//	exit(1);
}

UINT CommThread(LPVOID lpData)
{
	CCHReceiverDlg* CHKDlg = (CCHReceiverDlg*)lpData;
#ifdef DEF_CSocketServer
	if(CHKDlg && CHKDlg->m_pSocketServer->m_nPort != 0)
		return CHKDlg->m_pSocketServer->StartServer();
	else
		AfxMessageBox("포트번호 설정이 필요합니다.");
#endif
	return 0;
}

// 한번 실행해보는 메인함수!!
/************************************
/* 
/*	main
/*
*/
//int main(){
//
//	// 서버 인스턴트
//	socketServer server;
//	
//	// 서버시작
//	server.StartServer();
//}


//#include <stdio.h>
//#include "winsock2.h"
//
//void main() {
//
// // Initialize Winsock.
// WSADATA wsaData;
// int iResult = WSAStartup( MAKEWORD(2,2), &wsaData );
// if ( iResult != NO_ERROR )
//  printf("Error at WSAStartup()\n");
//
// // Create a socket.
// SOCKET sock;
// sock = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP );
//
// if ( sock == INVALID_SOCKET ) {
//  printf( "Error at socket(): %ld\n", WSAGetLastError() );
//  WSACleanup();
//  return;
// }
//
// // Connect to a server.
// sockaddr_in client;
// client.sin_family = AF_INET;
// client.sin_addr.s_addr = inet_addr( "211.233.12.250" );
// client.sin_port = htons( 5899 );
//
// sockaddr_in local;
// local.sin_family = AF_INET;
//// local.sin_addr.s_addr = htonl(INADDR_ANY);
// local.sin_addr.s_addr = inet_addr( "192.168.10.40" );
//
//
// int ret = 0 ;
// if (ret=bind( sock, (struct sockaddr*) &local, sizeof(local))<0) {
//  printf("error : %d",ret);
//  WSACleanup();
//  exit(0);
// }
//
// if ( connect( sock, (SOCKADDR*) &client, sizeof(client) ) == SOCKET_ERROR) {
//  printf( "Failed to connect.\n" );
//  WSACleanup();
//  return;
// }
//
// // Send and receive data.
///* size_t bytesSent;
// size_t bytesRecv = SOCKET_ERROR;
// char sendbuf[32] = "Client: Sending data.";
// char recvbuf[32] = "";
//
// bytesSent = send( sock, sendbuf, strlen(sendbuf), 0 );
// printf( "Bytes Sent: %ld\n", bytesSent );
//
// while( bytesRecv == SOCKET_ERROR ) {
//  bytesRecv = recv( sock, recvbuf, 32, 0 );
//  if ( bytesRecv == 0 || bytesRecv == WSAECONNRESET ) {
//   printf( "Connection Closed.\n");
//   break;
//  }
//  if (bytesRecv < 0)
//   return;
//  printf( "Bytes Recv: %ld\n", bytesRecv );
// }
//*/
// WSACleanup();
// return;
//}

// PacketQueue.cpp: implementation of the CnmPacketQueue class.
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CPacketQueue232::CPacketQueue232(int bReadFile)
{
	::InitializeCriticalSection(&m_cs);
	iCount = 0;

	if(bReadFile == 1)
	{
		FILE *fp = NULL;
		fp = fopen(".\\QueueSerial.dat", "rt");
		if(fp)
		{
			char ctmp[10240];
			while(1)
			{
				//if(EOF == fgets(ctmp, 1023, fp))
				if(fgets(ctmp, 10239, fp) == NULL)
					break;
				if(strlen(ctmp) > 5)
					Push232(ctmp, (int)strlen(ctmp)-1);
			}
			fclose(fp);
			DeleteFile(".\\QueueSerial.dat");
		}
	}
	else if(bReadFile == 2)
	{
		FILE *fp = NULL;
		fp = fopen(".\\QueueTCP.dat", "rt");
		if(fp)
		{
			char ctmp[10240];
			while(1)
			{
				//if(EOF == fgets(ctmp, 1023, fp))
				if(fgets(ctmp, 10239, fp) == NULL)
					break;
				if(strlen(ctmp) > 5)
					Push232(ctmp, (int)strlen(ctmp)-1);
			}
			fclose(fp);
			DeleteFile(".\\QueueTCP.dat");
		}
	}
}

CPacketQueue232::~CPacketQueue232()
{
	TRACE("CPacketQueue232 ==> m_packetQueue.size 값 1 : %d \n ", (int) m_packetQueue.size());
	int size = (int) m_packetQueue.size();
	for(int i = 0; i <size ; ++i)
	{
		char* pDat = m_packetQueue.front();
		m_packetQueue.pop();
		TRACE("CPacketQueue232 ==> m_packetQueue.size 값 2 : %d \n ", (int) m_packetQueue.size());
		
		delete[] pDat;
	}
	::DeleteCriticalSection(&m_cs);

	TRACE("CPacketQueue232 ==> m_packetQueue.size 값 3 : %d \n ", (int) m_packetQueue.size());
}

void CPacketQueue232::ClearQueue(void)
{
	int size = (int)m_packetQueue.size();
	if(size > 0) 
	{
		CString cs;
		FILE *fp = fopen(".\\QueueSerial.dat", "at+");
		for(int i=0; i<size; ++i)
		{
			char* pDat = m_packetQueue.front();
			m_packetQueue.pop();
			cs.Format("%s\n", pDat);
			fwrite((LPSTR)(LPCTSTR)cs, 1, cs.GetLength(), fp);
			delete[] pDat;
		}
		fclose(fp);
	}
}

int	CPacketQueue232::GetSize()
{
	int nSize;

	::EnterCriticalSection(&m_cs);
	nSize = (int)m_packetQueue.size();
	::LeaveCriticalSection(&m_cs);

	return nSize;
}

bool CPacketQueue232::IsEmpty()
{
	bool bRet;

	::EnterCriticalSection(&m_cs);
	bRet = m_packetQueue.empty();
	::LeaveCriticalSection(&m_cs);

	return bRet;
}

void CPacketQueue232::Push232(char* pSrc, int nSize)
{
	::EnterCriticalSection(&m_cs);
	char* pDat = new char[nSize+1];
	::CopyMemory(pDat,pSrc,nSize);
	pDat[nSize] = '\0';

	m_packetQueue.push(pDat);

	iCount++;
	::LeaveCriticalSection(&m_cs);
}

char* CPacketQueue232::Pop()
{
	char* pDat;

	::EnterCriticalSection(&m_cs);
	pDat = m_packetQueue.front();
	m_packetQueue.pop();

	iCount--;
	::LeaveCriticalSection(&m_cs);

	return pDat;
}

char* CPacketQueue232::GetFront()
{
	char* pDat;

	::EnterCriticalSection(&m_cs);
	pDat = m_packetQueue.front();
	::LeaveCriticalSection(&m_cs);

	return pDat;
}

void CPacketQueue232::Release(char *pData)
{
	delete[] pData;
}