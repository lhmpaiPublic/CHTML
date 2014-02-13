// PacketQueue.cpp: implementation of the CnmPacketQueue class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"

#include "CnmPacketQueue.h"
#include "CtmDistributeThread.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CnmPacketQueue::CnmPacketQueue()
{
	m_pThread = NULL;
	iCount = 0;
	::InitializeCriticalSection(&m_cs);
}

CnmPacketQueue::~CnmPacketQueue()
{
	TRACE("CnmPacketQueue ==> m_packetQueue.size °ª 1 : %d \n ", (int) m_packetQueue.size());
	int size = (int) m_packetQueue.size();
	for(int i = 0; i <size ; ++i)
	{
		char* pDat = Pop();
		//char* pDat = m_packetQueue.front();
		//m_packetQueue.pop();
		TRACE("CnmPacketQueue ==> m_packetQueue.size °ª 2 : %d \n ", (int) m_packetQueue.size());
		
		delete[] pDat;
	}
	::DeleteCriticalSection(&m_cs);

	TRACE("CnmPacketQueue ==> m_packetQueue.size °ª 3 : %d \n ", (int) m_packetQueue.size());
}

void CnmPacketQueue::LoadFile(void)
{
	FILE *fp = NULL;
	fp = fopen(".\\QueueCH.dat", "rt");
	if(fp)
	{
		char ctmp[10240];
		while(1)
		{
			//if(EOF == fgets(ctmp, 1023, fp))
			if(fgets(ctmp, 10239, fp) == NULL)
				break;
			Push(ctmp, (int)strlen(ctmp)-1);
		}
		fclose(fp);
		DeleteFile(".\\QueueCH.dat");
	}
}

void CnmPacketQueue::ClearQueue(void)
{
	int size = (int)m_packetQueue.size();
	if(size > 0) 
	{
		CString cs;
		FILE *fp = fopen(".\\QueueCH.dat", "at+");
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

int	CnmPacketQueue::GetSize()
{
	int nSize;

	::EnterCriticalSection(&m_cs);
	nSize = (int)m_packetQueue.size();
	::LeaveCriticalSection(&m_cs);

	return nSize;
}

bool CnmPacketQueue::IsEmpty()
{
	bool bRet;

	::EnterCriticalSection(&m_cs);
	bRet = m_packetQueue.empty();
/*	if(bRet)
	{
		m_pThread->SetRun(FALSE);
		m_pThread->SuspendThread();
	}
/**/
	::LeaveCriticalSection(&m_cs);

	return bRet;
}

void CnmPacketQueue::Push(char* pSrc,int nSize)
{
	::EnterCriticalSection(&m_cs);
	char* pDat = new char[nSize+1];
	::CopyMemory(pDat,pSrc,nSize);
	pDat[nSize] = '\0';

	m_packetQueue.push(pDat);

	if(m_pThread && !m_pThread->IsRun())
	{
//		m_pThread->SetRun(TRUE);
		m_pThread->ResumeThread();
	}
	iCount++;

	::LeaveCriticalSection(&m_cs);
}

void CnmPacketQueue::Push232(char* pSrc, int nSize)
{
	::EnterCriticalSection(&m_cs);

	char* pDat = new char[nSize+1];
	::CopyMemory(pDat,pSrc,nSize);
	pDat[nSize] = '\0';

	m_packetQueue.push(pDat);
	iCount++;

	::LeaveCriticalSection(&m_cs);
}

char* CnmPacketQueue::Pop()
{
	::EnterCriticalSection(&m_cs);
	char* pDat = m_packetQueue.front();
	m_packetQueue.pop();

	iCount--;
	::LeaveCriticalSection(&m_cs);
	return pDat;
}

void CnmPacketQueue::SetThread(CtmDistributeThread* pThread)
{
	m_pThread = pThread;
}

void CnmPacketQueue::Release(char *pData)
{
	delete[] pData;
}