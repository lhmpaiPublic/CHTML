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
#pragma once

#include "IOCompletionPort.h"
#include "CommonDef.h"

#define PKTSIZE_MAX     10240

class CtmDistributeManager;
class CtmDistributeThread;
class CnmPacketQueue;

#ifdef	AFX_EXT_CLASS
	#undef	AFX_EXT_CLASS
	#ifdef	CHWARGAME_COMMUNICATION_
	#define	AFX_EXT_CLASS	AFX_CLASS_EXPORT
	#else
		#define	AFX_EXT_CLASS	AFX_CLASS_IMPORT
	#endif
#endif

#define SOCKQUEUESIZE_MAX 10240000		//2004년 9월14일 화요일 

// 큐 스케줄링 클래스
class AFX_EXT_CLASS CNaviClient: public IProcessThread
{
public:
	typedef union _size_u {
		unsigned short  m_size;
		unsigned char	m_buffer[sizeof(unsigned short)];
	} TSize;

private:
	pPerSocketCtx			m_sConnection;							// 소켓 상태 정보 변수
	CIOCompletionPort		m_hIocp;								// 스레드 스케줄링 변수
	CtmDistributeManager*	m_pManager;								// TCP/IP 통신 클래스 변수
	CtmDistributeThread*	m_pThread;								// TCP/IP 통신 스레드 클래스 변수
																	
	BOOL					m_bRun;									// 스레드가 살아 있나?
	char					m_receiveBuffer[PACKETBUFFERSIZE];		// 수신 데이터 저장용 임시 버퍼
	int						m_receivedPacketSize;					// 수신 데이터 길이
																	
//////////															
																	
	int m_buffer_index;												// 송수신 데이터 포인터
    bool m_status;													// 소켓 상태 저장
    char m_buffer[SOCKQUEUESIZE_MAX + PKTSIZE_MAX];					// 송수신 데이터 저장용 임시 버퍼
																	
	TSize	m_unionSize;											// 파싱 클래스 변수
																	
	int m_front_index,m_end_index;									// 큐의 시작과 끝 인덱스 

	

//////////////////////////////
public:
	CnmPacketQueue*			m_pQueue;								// 큐 클래스 변수
//	FILE *file;
//	FILE *fsocket;

////////////////////////////  Interface ////////////////////////////////
public:
	CNaviClient();													// 생성자
	~CNaviClient();													// 소멸자
																	
	BOOL GetIsRun() { return m_bRun; }								// 통신 연결이 되어 있나?
	BOOL Start(long laddr,char* addr, int port = 5150);				// 통신 시작
	void SetManager(CtmDistributeManager* pManager);				// TCP/IP 통신 클래스 설정
	void SetThread(CtmDistributeThread*	pThread);					// TCP/IP 통신 스레드 클래스 설정
	void CloseSocket();												// 통신 종료
	BOOL Send(char* data, DWORD dwSendBytes);						// 데이터 송신
	
	
///////////////////////////// Implementation  ////////////////////////////
protected:
	virtual void OnRecvData(char* data, DWORD dwRecvBytes);			// 데이터 수신 이벤트 발생시 호출 콜백
	virtual void OnSendData(char* data, DWORD dwSendBytes){ return; }	// 데이터 송신 이벤트 발생시 호출 콜백
	virtual void OnConnected(){ return; }
	virtual void OnDisconnected();									// 통신 종료시 호출 콜백

private:
	BOOL Init(long laddr, char* addr, int port);					// 초기 설정
	BOOL RecvPost(pPerSocketCtx pPerSockCtx);						// 데이터 수신
	BOOL SendPost(pPerSocketCtx pPerSockCtx);						// 데이터 송신
																	
private:															
	BOOL RecvCompleteEvent(pPerSocketCtx pSockCtx,DWORD dwBytes);	// 데이터 수신 완료시
	BOOL SendCompleteEvent(pPerSocketCtx pSockCtx,DWORD dwBytes);	// 데이터 송신 완료시
	BOOL OtherCompleteEvent(pPerSocketCtx pSockCtx,DWORD dwBytes);	// 그외 이벤트 완료시

	bool dynamicCompare(char* c_src, char *c_string, int c_buffer_index);	// 파싱 기본값 설정

	void Close();													// 통신 종료시 메모리 해제용
	void ProcessingThread(void);									// 스레드 함수
};
