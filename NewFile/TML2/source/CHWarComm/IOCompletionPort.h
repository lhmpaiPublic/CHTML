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
//  Created 10/28/2002 
////////////////////////////////////////////////////////////////////////////
#pragma once

#include "CommonDef.h"

// 스레드 스케줄링 클래스
class CIOCompletionPort
{
public:
	CIOCompletionPort();			// 생성자
	~CIOCompletionPort();			// 소멸자
	// IOCP 생성 및 초기화
	BOOL Create(int nMaxNumberOfConcurrentThreads = 0, int* pnOutErrCode = NULL);
	// 소켓과 IOCP 와 연결
	BOOL Associate(SOCKET hSocket, DWORD CompletionKey, int* pnOutErrCode = NULL);
	// 파일 핸들과 IOCP 와의 연결
	BOOL Associate(HANDLE hDevice, DWORD CompletionKey, int* pnOutErrCode=NULL);
	// IO Completion Queue에 한 완료 레코드를 사용자 정의로 추가
	BOOL PostCompletionStatus(DWORD CompleitonKey, DWORD dwBytesTransferred=0,
							OVERLAPPED* pOverlapped=NULL, int* pnOutErrCode=NULL);
	// IO Completion Queue에서 완료 패킷을 얻어온다.
	BOOL GetCompletionStatus(DWORD* pOutCompletionKey, LPDWORD pdwOutBytesTransferred, 
							LPOVERLAPPED* pOutOverlapped, int* pnOutErrCode=NULL, DWORD dwWaitingTime=INFINITE);

	// IOCP Worker Thread 풀을 만듬
	BOOL CreateThreadPool(IProcessThread* piProcessThread, int nNumOfPooledThread=0);
	
public:
	// 현재 돌고 있는 쓰레드 모두 죽임
	void CloseAllThreads(void);

private:

	//IOCP 커널 객체에 대한 핸들
	HANDLE m_hIocp;

	// 만들어진 쓰레드의 수
	int m_nCreatedThreadNumber;

private:
	// IOCP 워커 쓰레드 시작 포인트로서만의 역활
	static DWORD __stdcall IocpWorkerThreadStartingPoint(PVOID pvParam);
};

