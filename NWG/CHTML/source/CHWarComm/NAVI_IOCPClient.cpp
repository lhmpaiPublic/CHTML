////////////////////////////////////////////////////////////////////////////
//	This is a part of the Naviworks Classes C++ library. 
//	Copyright (C) 1992-1998 Naviworks Co.,Ltd. 
//	All rights reserved.
//
//	This software is the confidential and proprietary information of 
//	Naviworks Co.,Ltd. ('Confidential Information'). You shall not 
//  disclose such Confidential Information and shall use it only in 
//	accordance with the terms of the license agreement you entered into 
//	with Naviworks.
//
//  Written By 박상배
//  Created 11/5/2002 
////////////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include "NAVI_IOCPClient.h"

#include "CtmDistributeManager.h"
#include "CnmPacketQueue.h"

#include <assert.h>
#define TRACE7	TraceDebug


void TraceDebug(LPCTSTR lpszFormat, ...)
{
	static char szBuf[256];

	va_list argList;
	va_start(argList,lpszFormat);
	vsprintf(szBuf,lpszFormat,argList);
	OutputDebugString(szBuf);
	va_end(argList);
}

CNaviClient::CNaviClient()
{
	m_sConnection = NULL;
	m_bRun = FALSE;
	m_pManager = NULL;

	srand(GetCurrentTime());
	m_pQueue = new CnmPacketQueue;
	m_pQueue->LoadFile();	// 미전송 데이터 로드
	
	m_receivedPacketSize = 0;
//	fsocket = fopen(".\\..\\bin\\WRITE_socket.txt","wt") ;

	m_status = false;
	m_buffer_index = 0;
	memset(m_buffer,0,SOCKQUEUESIZE_MAX + PKTSIZE_MAX);

	memset(&m_unionSize,0,sizeof(CPacket::TSize));

	m_front_index = 0;
    m_end_index = 0;

}

CNaviClient::~CNaviClient()
{
	WSACleanup();
	if(m_pQueue)
	{
		m_pQueue->ClearQueue(); // 미전송 데이터 저장

		delete m_pQueue;
		m_pQueue = NULL;
	}
	m_pManager = NULL;
//	fclose(file);
//	fclose(fsocket);
}

void CNaviClient::SetManager(CtmDistributeManager* pManager)
{
	m_pManager = pManager;
}

void CNaviClient::SetThread(CtmDistributeThread*	pThread)
{
	m_pQueue->SetThread(pThread);
}

int  CNaviClient::GetQueueNum() 
{ 
	if(m_pQueue)
		return m_pQueue->GetSize(); 
	else
		return 0;
}

BOOL CNaviClient::Start(long laddr, char* addr, int port /* = 5150 */)
{
	if(m_bRun)
		return TRUE;
	m_bRun = TRUE;
	BOOL bRet = Init(laddr, addr,port);
	return bRet;
}

void CNaviClient::CloseSocket()
{
	if(!m_bRun)
		return;

	LINGER LingerStruct;
	LingerStruct.l_onoff=1;
	LingerStruct.l_linger=0;
	assert(SOCKET_ERROR!=setsockopt(m_sConnection->socket,SOL_SOCKET,SO_LINGER,
		(char*)&LingerStruct,sizeof(LingerStruct)));

	closesocket(m_sConnection->socket);
}

void CNaviClient::Close()
{
	if(!m_bRun)
		return;
	
	// 클라이언트가 종료되었을때의 이벤트를 제공한다.
	OnDisconnected();

//	CloseSocket();
	closesocket(m_sConnection->socket);
	m_sConnection->socket = INVALID_SOCKET;

	m_hIocp.CloseAllThreads();
	if(m_sConnection)
	{
		delete m_sConnection->recvContext;
		delete m_sConnection->sendContext;
		delete m_sConnection;
		m_sConnection = NULL;
	}
	m_bRun = FALSE;
	//TRACE7("Server Close! \n");
	//AfxMessageBox("서버와의 연결이 해제 되었습니다.");
}

BOOL CNaviClient::Send(char* data, DWORD dwSendBytes)
{
//	fprintf(fsocket,"%s\r\n",data) ;
	if(m_sConnection == NULL)
	{
		AfxMessageBox("네트워크가 종료 되었습니다.");
		return FALSE;
	}
	m_sConnection->sendContext->wsaBuf.len = dwSendBytes;
	CopyMemory(m_sConnection->sendContext->SendBuffer,data,dwSendBytes);
	BOOL bRet = SendPost(m_sConnection);
	return bRet;
}

void CNaviClient::OnDisconnected()
{ 
	m_pManager->OnCloseNetwork();
	return; 
}

void CNaviClient::OnRecvData(char* data, DWORD dwRecvBytes)
{
	char buffer[PACKETBUFFERSIZE];

	memset(buffer,0,PACKETBUFFERSIZE);

	//if(dwRecvBytes > 0)
	//{
	//	CopyMemory(&m_receiveBuffer[m_receivedPacketSize],data,dwRecvBytes);
	//	m_receivedPacketSize += dwRecvBytes;
	//}

	if(dwRecvBytes > 0)
	{
		memcpy(&m_buffer[m_end_index], data, dwRecvBytes);
		m_end_index += dwRecvBytes;
	}

	char v_buffer[PKTSIZE_MAX];

	// 받은 Packet 정렬.
	while(true) {
		// 정렬큐에 데이터가 있는지여부 판단.
		if((m_front_index+1+(int)sizeof(CPacket::TSize)) >= m_end_index) break;
	
		// Packet으로부터 길이값 추출.
		if(m_unionSize.m_size==0) {
			memcpy(m_unionSize.m_buffer, &m_buffer[m_front_index+1], sizeof(CPacket::TSize));
		}
	
		// 수신된 Packet이 완성 되었는지를 판단.
		if(m_front_index+(int)(m_unionSize.m_size+1+(UINT)sizeof(CPacket::TSize)) <= m_end_index) {

			//char v_buffer[PKTSIZE_MAX];		2006.2.9 현진철 while 밖으로 빼냄

			memset(v_buffer, 0x00, PKTSIZE_MAX);
			// Packet추출.
			memcpy(v_buffer, &m_buffer[m_front_index+1+sizeof(CPacket::TSize)], m_unionSize.m_size);
			// [중요:Packet정렬완료] Client Data 수신 Event발생.
			//if(m_unionSize.m_size !=0)
			m_pQueue->Push(v_buffer,m_unionSize.m_size);

//			fsocket = fopen(DEV_CHDATA, "at+");
//			fprintf(fsocket,"%s\r\n",v_buffer);// 백업 버퍼
//			fclose(fsocket);

			// Front Index 이동.
			m_front_index += (m_unionSize.m_size + 1 + sizeof(CPacket::TSize));
			memset(&m_unionSize, 0x00, sizeof(CPacket::TSize));
			// 각 Index가 Queue의 Max Size를 넘어가면.
			if(m_front_index >= SOCKQUEUESIZE_MAX) {
				// Temp공간에 잔여 데이터가 존재함. 마지막 Index설정.
				if((m_end_index - m_front_index) > 0) {
					memcpy(m_buffer, &m_buffer[m_front_index], (m_end_index -m_front_index));
					m_end_index = m_end_index - m_front_index;
				} else
					m_end_index = 0;
				// 첫 Index설정.
				m_front_index = 0;

			}

		} else
			break;
	} // Packet정렬.

	//for(int v_recv_index=0; v_recv_index < m_receivedPacketSize; v_recv_index++) 
	//{

	//	m_buffer[m_buffer_index++] = m_receiveBuffer[v_recv_index];

	//	if(m_status && dynamicCompare(m_buffer, (char*)PKT_REAR, m_buffer_index)) 
	//	{

	//		::CopyMemory(buffer,m_buffer,m_buffer_index);

	//		fprintf(file,"%s\r\n",buffer);// 임시 버퍼
	//		
	//		// queue에 적재
	//		m_pQueue->Push(buffer,m_buffer_index);
	//		memset(buffer,0,PACKETBUFFERSIZE);

	//		// 그리구 전달한 패킷은 지운다.
	//		memset(m_buffer, 0, PKTSIZE_MAX);
	//		m_buffer_index = 0;
	//		m_status = false;

	//	}
	//	else if (!m_status && dynamicCompare(m_buffer, (char*)PKT_HEAD, m_buffer_index))
	//		m_status = true;
	//}
	//memset(m_receiveBuffer,0,PACKETBUFFERSIZE);

	//memcpy(m_receiveBuffer,m_buffer,m_buffer_index);
	//m_receivedPacketSize = m_buffer_index ;
	//memset(m_buffer,0,PKTSIZE_MAX);
	//m_buffer_index = 0 ;

	return;
}

BOOL CNaviClient::Init(long laddr, char* addr, int port)
{
	WSADATA wsd;
	SOCKADDR_IN servAddr;
	SOCKET sockConnection;
	///////////////////////////////////////////
	// 소켓 처리화 처리
	if(WSAStartup(MAKEWORD(2,2),&wsd)!= 0)
	{
		TRACE7("WSAStartup failed: %d\n", WSAGetLastError());
		return FALSE;
	}

	sockConnection = WSASocket(AF_INET,SOCK_STREAM,0,NULL,0,WSA_FLAG_OVERLAPPED);
	if(sockConnection == INVALID_SOCKET)
	{
		TRACE7("Connection Socket Creation Failed: %d\n",WSAGetLastError());
		return FALSE;
	}

	if(laddr == 0)
		servAddr.sin_addr.s_addr = inet_addr(addr);
	else
		servAddr.sin_addr.s_addr = htonl(laddr);

	servAddr.sin_family = AF_INET;
	servAddr.sin_port = htons((short)port);

	//if(m_bServer)
	//{
	//	if(bind(sockConnection, (struct sockaddr *)&servAddr, sizeof(servAddr))==SOCKET_ERROR){
	//		AfxMessageBox("bind() error");
	//		return 0;
	//	}
	//	// 연결 대기 요청 상태로의 진입 (신호가 들어올때까지 대기)
	//	if(listen(sockConnection, 5)==SOCKET_ERROR){
	//		ErrorHandling("listen() error");
	//		return 0;
	//	}
	//}
	//else
	{
		if (connect(sockConnection, (struct sockaddr *)&servAddr, 
			sizeof(servAddr)) == SOCKET_ERROR)
		{
			TRACE7("Connection Failed: %d\n", WSAGetLastError());
			return FALSE;
		}
	}
	TRACE7("\n Socket Connection Success\n");

	/////////////////////////////////////////////////
	// IOCP 초기화 처리
	int ErrCode;
	if(!m_hIocp.Create(0,&ErrCode))
	{
		TRACE7("Create IO Completion Port Error:%d\n",ErrCode);
		return FALSE;
	}

	if(!m_hIocp.CreateThreadPool(this))
	{
		TRACE7("Create Thread Pool Failed \n");
		return FALSE;
	}

	TRACE7("IOCP Initation Success \n");
	
	// 소켓 컨텍스트 할당
	m_sConnection = new PerSocketCtx;
	m_sConnection->recvContext = new PerIoCtx;
	m_sConnection->recvContext->wsaBuf.buf = m_sConnection->recvContext->Buffer;
	m_sConnection->recvContext->wsaBuf.len = MAX_BUFFER;
	m_sConnection->sendContext = new PerIoCtx;
	m_sConnection->sendContext->wsaBuf.buf = m_sConnection->sendContext->SendBuffer;
	m_sConnection->sendContext->wsaBuf.len = MAX_SEND_BUFFER;
	m_sConnection->socket = sockConnection;

	// IOCP 커널 객체와 연결
	if(!m_hIocp.Associate(sockConnection,PtrToUlong(m_sConnection),&ErrCode))
//	if(!m_hIocp.Associate(sockConnection,reinterpret_cast<DWORD>(m_sConnection),&ErrCode))
	{
		TRACE7("Associating Error: %d \n",ErrCode);
		return FALSE;
	}
	OnConnected();
	//초기 Recv 요청
	BOOL bRet = RecvPost(m_sConnection);

	return bRet;
}

BOOL CNaviClient::RecvPost(pPerSocketCtx pPerSockCtx)
{
	DWORD dwRecvBytes=0;
	DWORD dwFlags=0;

	ZeroMemory(&pPerSockCtx->recvContext->overlapped,sizeof(WSAOVERLAPPED));

	int ret = WSARecv(pPerSockCtx->socket,&(pPerSockCtx->recvContext->wsaBuf),1,
				&dwRecvBytes,&dwFlags,&(pPerSockCtx->recvContext->overlapped),NULL);
	
	if(SOCKET_ERROR == ret)
	{
		int ErrCode = WSAGetLastError();
		if(ErrCode != WSA_IO_PENDING)
		{
			TRACE7("[%d] Recv Request Error(WSASend Function Failed): %d \n",GetTickCount(),ErrCode);
			TRACE7("Client will Close. \n");
			return FALSE;
		}
	}
	return TRUE;
}

BOOL CNaviClient::SendPost(pPerSocketCtx pPerSockCtx)
{

	DWORD dwSendBytes=0;
	DWORD dwFlags =0;

	 ZeroMemory(&pPerSockCtx->sendContext->overlapped,sizeof(WSAOVERLAPPED));

	 int ret = WSASend(pPerSockCtx->socket,&(pPerSockCtx->sendContext->wsaBuf),1,
				&dwSendBytes,dwFlags,&(pPerSockCtx->sendContext->overlapped),NULL);

	 if(SOCKET_ERROR == ret)
	 {
		 int ErrCode = WSAGetLastError();
		 if(ErrCode != WSA_IO_PENDING)
		 {
			 TRACE7("[%d] Send Request Error(WSASend Function Failed): %d \n",GetTickCount(),ErrCode);
			 TRACE7("Client will Close. \n");
			 return FALSE;
		 }
	 }
	 return TRUE;
}

void CNaviClient::ProcessingThread()
{
	pPerSocketCtx pSockCtx = NULL;
	pPerIoCtx	  pIoCtx   = NULL;
	DWORD dwBytesTransferred = 0;
	int ErrCode = 0;

	while(TRUE)
	{
		BOOL bRet = m_hIocp.GetCompletionStatus(reinterpret_cast<DWORD*>(&pSockCtx),
												&dwBytesTransferred,
												reinterpret_cast<LPOVERLAPPED*>(&pIoCtx),
												&ErrCode);
		if(bRet)
		{
			if(PtrToInt(pSockCtx) == THREAD_DIE)
//			if(((int)pSockCtx) == THREAD_DIE)
			{
				break;
			}
			
			if(NULL == pIoCtx)
			{
				TRACE7("Getting Completion Packet Failed %d \n",ErrCode);
				continue;
			}
		} // if
		else
		{
			if(NULL == pIoCtx)
			{
				TRACE7("Getting Completion Packet Failed %d \n",ErrCode);
			}
			else
			{
				TRACE7("Server Connection Close, Socket will Close. \n");
				Close();
			}
			continue;
		} // else

		try
		{
			if(dwBytesTransferred == 0)
			{
				TRACE7("Server Connection Closed\n");
				throw "dwBytesTransferred == 0 \n";
			}

			if(pIoCtx == pSockCtx->recvContext)
			{
				if(!RecvCompleteEvent(pSockCtx,dwBytesTransferred))
				{
					throw "RecvCompleteEvent Error \n";
				}
			}
			else if(pIoCtx == pSockCtx->sendContext)
			{
				if(!SendCompleteEvent(pSockCtx,dwBytesTransferred))
				{
					throw "SendCompleteEvent Error \n";
				}
			}
			else
			{
				if(!OtherCompleteEvent(pSockCtx,dwBytesTransferred))
				{
					throw "OtherCompleteEvent Error \n";
				}
			}
		} // try
		catch(char* errText)
		{
			TRACE7(errText);
			Close();
		}
//		Sleep(1);
	} // while
}

//
//		리시브 이벤트 처리 핸들러 함수
//
BOOL CNaviClient::RecvCompleteEvent(pPerSocketCtx pSockCtx,DWORD dwBytesTransferred)
{
//	TRACE7("RecvCompleteEvent Success \n");
	// 상속받은 클래스에서 구현하는 부분.. 받은 데이터를 어떻게 할 것인지 사용자에게 맡긴다.
	OnRecvData(pSockCtx->recvContext->Buffer,dwBytesTransferred);
	//꼭 해줘야 한다. 그래야 이 소켓으로의 리시브를 계속 할수 있음..
	ZeroMemory(pSockCtx->recvContext->Buffer,sizeof(char)*MAX_BUFFER);

	BOOL bRet=RecvPost(pSockCtx);
	if(!bRet)
		return FALSE;

	return TRUE;
}
//
//	Send 완료 패킷 처리 핸들러 함수
//
BOOL CNaviClient::SendCompleteEvent(pPerSocketCtx pSockCtx,DWORD dwBytesTransferred)
{
	OnSendData(pSockCtx->sendContext->SendBuffer,pSockCtx->sendContext->wsaBuf.len);
//	TRACE7("SendCompleteEvent Success \n");
	return TRUE;
}

BOOL CNaviClient::OtherCompleteEvent(pPerSocketCtx pSockCtx,DWORD dwBytesTransferred)
{
	TRACE7("Critical Error. Invalid Operation. Client Close!\n");

	// 현재 여기로 오면 Recv , Send 이외의 이상한 동작을 가리킴 소켓 끊어버리자.
    closesocket(pSockCtx->socket);
	pSockCtx->socket=INVALID_SOCKET;

	return FALSE; // 에러를 가라킴
}
bool CNaviClient::dynamicCompare(char* c_src, char *c_string, int c_buffer_index)
{
        bool    v_return = false;
        int     v_str_length = (int)strlen(c_string);
        int     v_start_index = 0;

        //
        //      검색을위한 시작 Index를 구함.
        //
        if (c_buffer_index>=v_str_length)
                v_start_index = c_buffer_index-v_str_length;

        //
        //      구해진 검색 Index만큼 Pointer 이동.
        //
        char    *v_ptr = &c_src[v_start_index];
        if(!strncmp(v_ptr, c_string,5)) v_return = true;

        return v_return;
}
