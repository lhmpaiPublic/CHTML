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
//  Created 11/1/2002 
////////////////////////////////////////////////////////////////////////////
#pragma once

#include <winsock2.h>

#define MAX_BUFFER 10240
#define MAX_SEND_BUFFER 2048
#define	PACKETBUFFERSIZE	10240
#define THREAD_DIE 1

struct IProcessThread
{
	 virtual void ProcessingThread()=0;
};
typedef struct tagPerIoContext
{

	WSAOVERLAPPED overlapped;
	WSABUF wsaBuf;
	char Buffer[MAX_BUFFER];
	char SendBuffer[MAX_BUFFER];

	//DWORD dwBytesTransferred; // 현 IO 전송된 바이트 수 
	//DWORD dwTotalBytes;       // 총 얼마만큼 전송되었느냐를 저장하는 바이트 수 

} PerIoCtx, *pPerIoCtx;

typedef struct tagPerSocketContext
{

  SOCKET socket;
  pPerIoCtx recvContext;
  pPerIoCtx sendContext;

} PerSocketCtx, *pPerSocketCtx;
