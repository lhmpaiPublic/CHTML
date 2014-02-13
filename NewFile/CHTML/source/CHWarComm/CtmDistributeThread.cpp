// CtmDistributeThread.cpp : 구현 파일입니다.
//

#include "stdafx.h"

#include "CtmDistributeThread.h"
#include "CnmPacketQueue.h"

// CtmDistributeThread

#define ID_COMMUNICATE  32789
#define ID_COMMUNICATENUMBER 32790

IMPLEMENT_DYNCREATE(CtmDistributeThread, CWinThread)

CtmDistributeThread::CtmDistributeThread()
{
	m_pMainView = NULL;

	m_bRun = FALSE;
	m_bStop = TRUE;
	m_bSendData = FALSE;

	m_pQueue = NULL;
}

CtmDistributeThread::~CtmDistributeThread()
{
	m_pMainView = NULL;

	m_pQueue = NULL;
}

BOOL CtmDistributeThread::InitInstance()
{
	// TODO: 여기에서 각 스레드에 대한 초기화를 수행합니다.
	return TRUE;
}

int CtmDistributeThread::ExitInstance()
{
	// TODO: 여기에서 각 스레드에 대한 정리를 수행합니다.
	TRACE("CtmDistributeThread Terminate!!!!");
	return CWinThread::ExitInstance();
}

BEGIN_MESSAGE_MAP(CtmDistributeThread, CWinThread)
END_MESSAGE_MAP()

void CtmDistributeThread::SetSubscriber(CCHReceiverDlg* pMainView)
{
	m_pMainView = pMainView;
}

void CtmDistributeThread::SetQueue(CnmPacketQueue*	pQueue)
{
	m_pQueue = pQueue;
}

BOOL CtmDistributeThread::IsRun()
{
	return m_bRun;
}

// CtmDistributeThread 메시지 처리기입니다.



int CtmDistributeThread::Run()
{
	int icount = 0, icountback = 0;

	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	while(m_bStop)
	{
		m_bRun = TRUE;
		if(m_pQueue->IsEmpty())
		{
			m_bRun = FALSE;
			SuspendThread();
		}
		else
		{
//			if(m_bSendData)
			{
				char* pDat = m_pQueue->Pop();

				// strPacket을 통하여 명령 종류를 파악하여 적절한 곳으로 전달한다.
				//  전송하는 함수는 OnReceiveMessage 함수..
				//for(int i = 0; i < 10; i++)
				//{
				//	Sleep(0);
				//}

				if(m_pMainView && m_pMainView->GetSafeHwnd() != NULL)
				{
					while(!m_pMainView->PostMessage(ID_COMMUNICATE,(WPARAM)m_pQueue->GetSize(),(LPARAM)pDat))
					{
						Sleep(0);
					}
					icount = m_pQueue->GetSize();
					if(abs(icount - icountback) > 10 || icount < 10)
					{
						icountback = icount;
						while(!m_pMainView->PostMessage(ID_COMMUNICATENUMBER, (WPARAM)icount))
						{
							Sleep(0);
						}
					}
				}
				else
				{
					TRACE("			!!!!!!!!!!!!!!!!		CtmDistributeThread	전송 실패!!!!!!!!!!!!\n");
					delete[] pDat;		//delete pDat; 
				}
			}
		}
//		Sleep(1);
	}
	return 0;
//	return CWinThread::Run();
}
