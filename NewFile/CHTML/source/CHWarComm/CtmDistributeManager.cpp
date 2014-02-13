#include "stdafx.h"
#include "CtmDistributeManager.h"
#include "CtmDistributeThread.h"
#include "NAVI_IOCPClient.h"
#include ".\ctmdistributemanager.h"

CtmDistributeManager::CtmDistributeManager(void)
{
	m_pSocket =	NULL;
	m_pDistributeThread = NULL;
	m_dIP = 0;
	m_bConnect = FALSE;
	m_pMainView = NULL;
	m_bServer = FALSE;
}

CtmDistributeManager::~CtmDistributeManager(void)
{
	Finalize();
}

/////////////////// Public Interface  ////////////////////
void CtmDistributeManager::SetSubscriber(CCHReceiverDlg* pMainView)
{
	m_pMainView = pMainView;
}

void CtmDistributeManager::SetNetworkConfig(CString strIP, int nPort, BOOL bServer)
{
	m_strIP = strIP;
	m_nPort	= nPort;
	m_bServer = bServer;
}

void CtmDistributeManager::SetNetworkConfig(DWORD dIP, int nPort, BOOL bServer)
{
	m_dIP = dIP;
	m_nPort = nPort;
	m_bServer = bServer;
}

void CtmDistributeManager::OnCloseNetwork()
{
	m_bConnect = FALSE;
}

CNaviClient* CtmDistributeManager::GetSocket()
{
	return m_pSocket;
}

BOOL CtmDistributeManager::GetIsConnected()
{
	return m_bConnect;
}

void CtmDistributeManager::SetSendData(BOOL bSend) 
{ 
	if(m_pDistributeThread) m_pDistributeThread->m_bSendData = bSend; 
}

BOOL CtmDistributeManager::GetSendData() 
{ 
	if(m_pDistributeThread) 
		return m_pDistributeThread->m_bSendData; 
	else 
		return FALSE; 
}


BOOL CtmDistributeManager::ExecuteManager()
{
	// 우선 네트웍부터 실행... 연결 실패시 에러 메시지를 보내야 한다...
	Initialize();
	if(!m_bConnect)
	{
		if(m_dIP == 0)
			m_bConnect = m_pSocket->Start(0,(LPTSTR)(LPCTSTR)m_strIP,m_nPort);
		else
			m_bConnect = m_pSocket->Start(m_dIP,"",m_nPort);
	}
	return m_bConnect;
}

void CtmDistributeManager::StopManager()
{
	// 우선 네트웍부터 중지..
	if(m_bConnect && m_pSocket)
	{
		m_pSocket->CloseSocket();
		m_bConnect = FALSE;
	}
	Sleep(1000);
	
	if(m_pDistributeThread)
	{
		m_pDistributeThread->m_bStop = FALSE;
	
		DWORD dwRetCode;
		dwRetCode = ::WaitForSingleObject(m_pDistributeThread->m_hThread, 2000);
	
		if(dwRetCode == WAIT_OBJECT_0)
		{
////			CloseHandle(m_pDistributeThread->m_hThread);
////			delete m_pDistributeThread;
//			m_pDistributeThread->m_hThread = NULL;
////			m_pDistributeThread = NULL;
//			return;
		}
		else if(dwRetCode == WAIT_TIMEOUT)
			::TerminateThread(m_pDistributeThread->m_hThread,0);
//		if(KillThread((CWinThread*)m_pDistributeThread, 2000))
//			return;
	}
	Finalize();
}

BOOL CtmDistributeManager::KillThread(CWinThread* pThread, int waitTime /* msec */)
{
	if(pThread==NULL) return FALSE;
	PostThreadMessage(pThread->m_nThreadID, WM_QUIT,0,0);

	DWORD dwExitCode;
	int i;
	for(i=0; i<20; i++)
	{
		WaitForSingleObject(pThread->m_hThread, waitTime/20);

		::GetExitCodeThread(pThread->m_hThread, &dwExitCode);
		if(dwExitCode==STILL_ACTIVE)
		{
			TRACE("Thread[%d] is still alive!!!...i[%d]\n", pThread->m_nThreadID, i);
		}
		else
		{
			break;
		}
	}

	::GetExitCodeThread(pThread->m_hThread, &dwExitCode);
	if(dwExitCode==STILL_ACTIVE)
	{
		if(::TerminateThread(pThread->m_hThread, 0) == TRUE)
		{
			TRACE("Thread[%d] is Killed by force!!!\n", pThread->m_nThreadID);
			CloseHandle(pThread->m_hThread);

			pThread->m_hThread = NULL;
		}
		else
		{ 
			TRACE("Thread[%d] Close Fail\n", pThread->m_nThreadID);
			return FALSE;
		}
	}
	else
	{
		TRACE("Thread[%d] is killed!!!...i[%d]\n", pThread->m_nThreadID, i);

		pThread->m_hThread = NULL;
	}

	return TRUE;
}

///////  Implementation
void CtmDistributeManager::Initialize()
{
	m_pSocket = new CNaviClient;
	m_pDistributeThread = new CtmDistributeThread;

	m_pSocket->SetManager(this);
	m_pSocket->SetThread(m_pDistributeThread);

	m_pDistributeThread->SetSubscriber(m_pMainView);
	m_pDistributeThread->SetQueue(m_pSocket->m_pQueue);
	m_pDistributeThread->CreateThread();
}

void CtmDistributeManager::Finalize()
{
	if(m_pSocket)
	{
		delete m_pSocket;
		m_pSocket = NULL;
	}
	if(m_pDistributeThread)
	{
		delete m_pDistributeThread;
		m_pDistributeThread = NULL;
	}
	m_bConnect = FALSE;
}

// 현재 연결되어져있는 포트정보를 얻는다.
int CtmDistributeManager::GetPort(void)
{
	return m_nPort;
}

