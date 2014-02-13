// PYH_Comm.cpp : implementation file
//

#include "stdafx.h"
//#include "	\ add additional includes here"
#include "NWGWarGameIO.h"
#include ".\..\CHToKNCCS\CHToKNCCSDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CNWGWarGameIO

IMPLEMENT_DYNCREATE(CNWGWarGameIO, CCmdTarget)

CNWGWarGameIO::CNWGWarGameIO(CString port,CString baudrate,CString parity,CString databit,CString stopbit)
{
	m_sComPort = port;
	m_sBaudRate = baudrate;
	m_sParity = parity;
	m_sDataBit = databit;
	m_sStopBit = stopbit;
	m_bFlowChk = 1;
	m_bIsOpenned = FALSE;
	m_nLength = 0;
	m_bSendMessage = TRUE;
	m_bSendMessageProg = FALSE;

	m_hComDev = NULL;

	memset(m_sInBuf, 0, MAXBUF*2);
	m_pEvent = new CEvent(FALSE,TRUE);

	m_pQueue = NULL;

	m_pRecvQueue = NULL;

	hfile = NULL;
	iEMSCount = 0;
	iAdd = 0;
	m_iRecvDataLen = 0;

	m_pCWinThread232 = NULL;
	m_pCWinThread_Recv = NULL;
}

CNWGWarGameIO::~CNWGWarGameIO()
{
	if (m_bIsOpenned)
		Close();

	delete m_pEvent;
	m_pEvent = NULL;
}


BEGIN_MESSAGE_MAP(CNWGWarGameIO, CCmdTarget)
	//{{AFX_MSG_MAP(CNWGWarGameIO)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNWGWarGameIO message handlers

void CNWGWarGameIO::CloseThread(CWinThread* pCWinThread)
{
	if(pCWinThread)
	{
		m_bIsOpenned = FALSE;
	
		DWORD dwRetCode;
		dwRetCode = ::WaitForSingleObject(pCWinThread->m_hThread, 2000);
	
		if(dwRetCode == WAIT_OBJECT_0)
		{
		}
		else if(dwRetCode == WAIT_TIMEOUT)
			::TerminateThread(pCWinThread->m_hThread, 0);
	}
}

void CNWGWarGameIO::ResetSerial()
{
	DCB		dcb;
	DWORD	DErr;
	COMMTIMEOUTS	CommTimeOuts;
	
	if (!m_bIsOpenned)
			return;

	ClearCommError(m_hComDev,&DErr,NULL);
	SetupComm(m_hComDev,InBufSize,OutBufSize);
	PurgeComm(m_hComDev,PURGE_TXABORT|PURGE_RXABORT|PURGE_TXCLEAR|PURGE_RXCLEAR);

	// set up for overlapped I/O
	CommTimeOuts.ReadIntervalTimeout = MAXDWORD ;
	CommTimeOuts.ReadTotalTimeoutMultiplier = 0 ;
	CommTimeOuts.ReadTotalTimeoutConstant = 0 ;
		
	// CBR_9600 is approximately 1byte/ms. For our purposes, allow
	// double the expected time per character for a fudge factor.
	CommTimeOuts.WriteTotalTimeoutMultiplier = 0;
	CommTimeOuts.WriteTotalTimeoutConstant = 1000;
	SetCommTimeouts(m_hComDev, &CommTimeOuts);	


	memset(&dcb,0,sizeof(DCB));
	dcb.DCBlength = sizeof(DCB);
	
	GetCommState(m_hComDev, &dcb);

	dcb.fBinary = TRUE;
	dcb.fParity = TRUE;

	if (m_sBaudRate == "300")
		dcb.BaudRate = CBR_300;
	else if (m_sBaudRate == "600")
		dcb.BaudRate = CBR_600;
	else if (m_sBaudRate == "1200")
		dcb.BaudRate = CBR_1200;
	else if (m_sBaudRate == "2400")
		dcb.BaudRate = CBR_2400;
	else if (m_sBaudRate == "4800")
		dcb.BaudRate = CBR_4800;
	else if (m_sBaudRate == "9600")
		dcb.BaudRate = CBR_9600;
	else if (m_sBaudRate == "14400")
		dcb.BaudRate = CBR_14400;
	else if (m_sBaudRate == "19200")
		dcb.BaudRate = CBR_19200;
	else if (m_sBaudRate == "28800")
		dcb.BaudRate = CBR_38400;
	else if (m_sBaudRate == "33600")
		dcb.BaudRate = CBR_38400;
	else if (m_sBaudRate == "38400")
		dcb.BaudRate = CBR_38400;
	else if (m_sBaudRate == "56000")
		dcb.BaudRate = CBR_56000;
	else if (m_sBaudRate == "57600")
		dcb.BaudRate = CBR_57600;
	else if (m_sBaudRate == "115200")
		dcb.BaudRate = CBR_115200;
	else if (m_sBaudRate == "128000")
		dcb.BaudRate = CBR_128000;
	else if (m_sBaudRate == "256000")
		dcb.BaudRate = CBR_256000;
	else if (m_sBaudRate == "PCI_9600")
		dcb.BaudRate = 1075;
	else if (m_sBaudRate == "PCI_19200")
		dcb.BaudRate = 2212;
	else if (m_sBaudRate == "PCI_38400")
		dcb.BaudRate = 4300;
	else if (m_sBaudRate == "PCI_57600")
		dcb.BaudRate = 6450;
	else if (m_sBaudRate == "PCI_500K")
		dcb.BaudRate = 56000;
	

	if (m_sParity == "None")
		dcb.Parity = NOPARITY;
	else if (m_sParity == "Even")
		dcb.Parity = EVENPARITY;
	else if (m_sParity == "Odd")
		dcb.Parity = ODDPARITY;

	if (m_sDataBit == "7 Bit")
		dcb.ByteSize = 7;
	else if (m_sDataBit == "8 Bit")
		dcb.ByteSize = 8;		

	if (m_sStopBit == "1 Bit")
		dcb.StopBits = ONESTOPBIT;
	else if (m_sStopBit == "1.5 Bit")
		dcb.StopBits = ONE5STOPBITS;
	else if (m_sStopBit == "2 Bit")
		dcb.StopBits = TWOSTOPBITS;

	dcb.fRtsControl = RTS_CONTROL_ENABLE;
	dcb.fDtrControl = DTR_CONTROL_ENABLE;
    dcb.fOutxDsrFlow = FALSE;

	if (m_bFlowChk) {
		dcb.fOutX = FALSE;
		dcb.fInX = FALSE;
		dcb.XonLim = 2048;
		dcb.XoffLim = 1024;
	}
	else {
		dcb.fOutxCtsFlow = TRUE;
		dcb.fRtsControl = RTS_CONTROL_HANDSHAKE;
	}

	SetCommState(m_hComDev, &dcb);
	SetCommMask(m_hComDev,EV_RXCHAR);
}

void CNWGWarGameIO::Close()
{
	if (!m_bIsOpenned)
		return;

	m_bIsOpenned = FALSE;
	SetCommMask(m_hComDev, 0);
	EscapeCommFunction(m_hComDev, CLRDTR);
	PurgeComm(m_hComDev, PURGE_TXABORT|PURGE_RXABORT|PURGE_TXCLEAR|PURGE_RXCLEAR);

	if(hfile)
	{
		CloseHandle(hfile);
		hfile = NULL;
	}
	Sleep(500);
}

void CNWGWarGameIO::HandleClose()
{
	CloseHandle(m_hComDev);
	CloseHandle(m_OLR.hEvent);
	CloseHandle(m_OLW.hEvent);
}

BOOL CNWGWarGameIO::Create(HWND hWnd)
{
	m_hWnd = hWnd;

	m_hComDev = CreateFile(m_sComPort, GENERIC_READ | GENERIC_WRITE,
			0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL|FILE_FLAG_OVERLAPPED,
			NULL);
	
	if (m_hComDev!=INVALID_HANDLE_VALUE)
		m_bIsOpenned = TRUE;
	else
		return FALSE;

	ResetSerial();

	m_OLW.Offset = 0;
	m_OLW.OffsetHigh = 0;
	m_OLR.Offset = 0;
	m_OLR.OffsetHigh = 0;

	m_OLR.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	if (m_OLR.hEvent == NULL) {
		CloseHandle(m_OLR.hEvent);
		return FALSE;
	}
	m_OLW.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	if (m_OLW.hEvent == NULL) {
		CloseHandle(m_OLW.hEvent);
		return FALSE;
	}

	EscapeCommFunction(m_hComDev, SETDTR);

	if(hfile)
	{
		CloseHandle(hfile);
		hfile = NULL;
	}

	char tmp[256];
    struct    tm *tblock;
	__time64_t long_time;
	_time64(&long_time);

    tblock = _localtime64(&long_time);
	sprintf(tmp, ".\\log\\SendQueue_%04d%02d%02d.log", tblock->tm_year+1900, tblock->tm_mon+1, tblock->tm_mday);
#ifdef B_LOG_WRITE
	hfile = CreateFile(tmp, FILE_APPEND_DATA, FILE_SHARE_READ, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
#else
	hfile = NULL;
#endif

	return TRUE;
}

void CNWGWarGameIO::MakeEMS(char *chEMS)
{
	int iOder = 0;
	char cTime[16], cOder[6];
    struct    tm *tblock;
	__time64_t long_time;
	_time64(&long_time);                /* Get time as long integer. */

    tblock = _localtime64(&long_time);
	sprintf(cTime, "%04d%02d%02d%02d%02d%02d",	tblock->tm_year + 1900, 
												tblock->tm_mon  + 1,
												tblock->tm_mday,
												tblock->tm_hour,
												tblock->tm_min,
												tblock->tm_sec);
	memcpy(cOder, chEMS+3, 5); cOder[5] = '\0';
	iOder = atoi(cOder);
	switch(iOder)
	{
	case 1:		// 표적
		iOder = 10;
		break;
	case 5:		// 연동 상태
		iOder = 30;
		break;
	case 999:	// 삭제
		iOder = 20;
		break;
	}

	CString strReturn;
	strReturn.Format("INTRO// KMTF/EXER/1.0/CHKN00%02d/KNCCS/CHUNGHAE/%s// EDX/CUDM:C// BODY// %s CLOSE//", iOder, cTime, chEMS);
	strReturn.Replace(' ', 0xA);

	iEMSCount++;
}

void CNWGWarGameIO::SetSubscriber(CCHToKNCCSDlg* pMainView)
{
	m_pMainView = pMainView;
}

void CNWGWarGameIO::SetQueue(CPacketQueue232* pQueue, CPacketQueue232* pQueueRe)
{
	m_pQueue = pQueue;
	m_pRecvQueue = pQueueRe;
}

BOOL CNWGWarGameIO::Send(LPCTSTR outbuf, int len)
{
	BOOL	bRet=TRUE;
	DWORD	ErrorFlags;
	COMSTAT	ComStat;

	DWORD	BytesWritten;
	DWORD	BytesSent=0;
	int		i, tmpLen = (len + 1) * -1;
	BYTE	byParity = 0;

	ClearCommError(m_hComDev, &ErrorFlags, &ComStat);

	for(i=0; i<len; i++)
		byParity += outbuf[i];

	if (!WriteFile(m_hComDev, &tmpLen, sizeof(len), &BytesWritten, &m_OLW)) {
		if (GetLastError() == ERROR_IO_PENDING)	{
			if (WaitForSingleObject(m_OLW.hEvent, 1000) != WAIT_OBJECT_0)
				bRet=FALSE;
			else
				GetOverlappedResult(m_hComDev, &m_OLW, &BytesWritten, FALSE);
		}
		else /* I/O error */
			bRet=FALSE; /* ignore error */
	}

	if (bRet && !WriteFile(m_hComDev, outbuf, len, &BytesWritten, &m_OLW)) {
		if (GetLastError() == ERROR_IO_PENDING)	{
			if (WaitForSingleObject(m_OLW.hEvent, 1000) != WAIT_OBJECT_0)
				bRet=FALSE;
			else
				GetOverlappedResult(m_hComDev, &m_OLW, &BytesWritten, FALSE);
		}
		else /* I/O error */
			bRet=FALSE; /* ignore error */
	}
	// 에러 검출 값
	if (bRet && !WriteFile(m_hComDev, &byParity, 1, &BytesWritten, &m_OLW)) {
		if (GetLastError() == ERROR_IO_PENDING)	{
			if (WaitForSingleObject(m_OLW.hEvent, 1000) != WAIT_OBJECT_0)
				bRet=FALSE;
			else
				GetOverlappedResult(m_hComDev, &m_OLW, &BytesWritten, FALSE);
		}
		else /* I/O error */
			bRet=FALSE; /* ignore error */
	}

	ClearCommError(m_hComDev, &ErrorFlags, &ComStat);
	
	return bRet;
}

int CNWGWarGameIO::Receive(LPSTR inbuf, int len, BOOL bLock)
{
	// argument value is not valid
	if(len == 0)
		return -1;
	else if(len > MAXBUF)
		return -1;

	if(m_nLength == 0) {
		inbuf[0] = '\0';
		return 0;
	}
	else if(m_nLength <= len) {
		if(bLock)
		{
			CSingleLock lockObj((CSyncObject*)m_pEvent, FALSE);
			lockObj.Lock();

			memcpy(inbuf, m_sInBuf, m_nLength);
			memset(m_sInBuf, 0, MAXBUF*2);
			int tmp = m_nLength;
			m_nLength = 0;

			lockObj.Unlock();

			return tmp;
		}
		else
		{
			memcpy(inbuf, m_sInBuf, m_nLength);
			memset(m_sInBuf, 0, MAXBUF*2);
			int tmp = m_nLength;
			m_nLength = 0;

			return tmp;
		}
	}
	else {
		if(bLock)
		{
			CSingleLock lockObj((CSyncObject*)m_pEvent, FALSE);
			lockObj.Lock();

			memcpy(inbuf, m_sInBuf, len);
			memmove(m_sInBuf, m_sInBuf+len, MAXBUF*2-len);
			m_nLength -= len;

			lockObj.Unlock();
		}
		else
		{
			memcpy(inbuf, m_sInBuf, len);
			memmove(m_sInBuf, m_sInBuf+len, MAXBUF*2-len);
			m_nLength -= len;
		}
		return len;
	}
}

int CNWGWarGameIO::ReceiveQueue(int len, BOOL bLock)
{
	// argument value is not valid
	if(len == 0 || len > MAXBUF || m_pQueue == NULL)
		return -1;
	if(m_nLength == 0)
		return 0;
	else if(m_nLength <= len) {
		int tmp;
		if(bLock)
		{
			CSingleLock lockObj((CSyncObject*)m_pEvent, FALSE);
			lockObj.Lock();

			char *inbuf = new char[m_nLength];
			memcpy(inbuf, m_sInBuf, m_nLength);
			m_pRecvQueue->Push232(m_sInBuf, m_nLength);
			memset(m_sInBuf, 0, MAXBUF*2);
			tmp = m_nLength;
			m_nLength = 0;

			delete [] inbuf;
			lockObj.Unlock();
		}
		else
		{
			char *inbuf = new char[m_nLength];
			memcpy(inbuf, m_sInBuf, m_nLength);
			m_pRecvQueue->Push232(m_sInBuf, m_nLength);
			memset(m_sInBuf, 0, MAXBUF*2);
			tmp = m_nLength;
			m_nLength = 0;

			delete [] inbuf;
		}
		return tmp;
	}
	else {
		if(bLock)
		{
			CSingleLock lockObj((CSyncObject*)m_pEvent, FALSE);
			lockObj.Lock();

			char *inbuf = new char[len];
			memcpy(inbuf, m_sInBuf, len);

			m_pRecvQueue->Push232(inbuf, len);
			memmove(m_sInBuf, m_sInBuf+len, MAXBUF*2-len);
			m_nLength -= len;

			delete [] inbuf;
			lockObj.Unlock();
		}
		else
		{
			char *inbuf = new char[len];
			memcpy(inbuf, m_sInBuf, len);

			m_pRecvQueue->Push232(inbuf, len);
			memmove(m_sInBuf, m_sInBuf+len, MAXBUF*2-len);
			m_nLength -= len;

			delete [] inbuf;
		}
		return len;
	}
}

void CNWGWarGameIO::Clear()
{
	PurgeComm(m_hComDev, PURGE_TXABORT|PURGE_RXABORT|PURGE_TXCLEAR|PURGE_RXCLEAR);
	memset(m_sInBuf, 0, MAXBUF*2);
	m_nLength = 0;
}

UINT CommThreadRecv(LPVOID lpData)
{
	CCHToKNCCSDlg* CHKDlg = (CCHToKNCCSDlg*)lpData;
	CNWGWarGameIO* Comm = CHKDlg->GetComm232();

	while (Comm && Comm->GetIsOpenned()) {
		if(CHKDlg->GetQueue()->GetSize()!=0 || CHKDlg->GetRecvQueue()->GetSize()!=0)
			PostMessage(Comm->GetMainHWND(), WM_MYQUEUEPROG, 0, 0);

		Sleep(1);
	}

	AfxEndThread(TRUE);
	return 0;
}


UINT CommThread(LPVOID lpData)
{
	char	buf[MAXBUF];
	DWORD       ErrorFlags;
	COMSTAT     ComStat;
	DWORD	EvtMask;
	DWORD	Length;
	int	size;
	int	insize = 0;

	CCHToKNCCSDlg* CHKDlg = (CCHToKNCCSDlg*)lpData;
	CNWGWarGameIO* Comm = CHKDlg->m_Comm232;

	while (Comm && Comm->GetIsOpenned()) {
		EvtMask = 0;
		
		WaitCommEvent(Comm->m_hComDev, &EvtMask, NULL);
		ClearCommError(Comm->m_hComDev, &ErrorFlags, &ComStat);

		if ((EvtMask & EV_RXCHAR) && ComStat.cbInQue) {
			if(Comm && !Comm->m_bSendMessageProg)
			{
				Comm->m_bSendMessageProg = TRUE;
				CHKDlg->SetButtonSkin(BUTTON_232, STATE_ON);

				RECT rt;
				CHKDlg->m_SkinButton_232.GetWindowRect(&rt);
				CHKDlg->m_SkinButton_232.SendMessage(WM_MOUSEMOVE, 0, MAKELPARAM(LOWORD(rt.left+1),LOWORD(rt.top+1)));
			}

			Length = 0;
			insize = 0;
			memset(buf, '\0', MAXBUF);

			if (ComStat.cbInQue > MAXBUF)
				size = MAXBUF;
			else
				size = ComStat.cbInQue;
			do {
				ClearCommError(Comm->m_hComDev, &ErrorFlags, &ComStat);
				if (!ReadFile(Comm->m_hComDev, buf+insize, size, &Length, &(Comm->m_OLR))) {
				// 에러
					TRACE("Error in ReadFile\n");
					if (GetLastError() == ERROR_IO_PENDING)	{
						if (WaitForSingleObject(Comm->m_OLR.hEvent, 1000) != WAIT_OBJECT_0)
							Length = 0;
						else
							GetOverlappedResult(Comm->m_hComDev, &(Comm->m_OLR), &Length, FALSE);
					}
					else
						Length = 0;
				}
				insize += Length;
			} while ((Length!=0) && (insize<size));
			ClearCommError(Comm->m_hComDev, &ErrorFlags, &ComStat);

			if (Comm->m_nLength + insize > MAXBUF*2)
				insize = (Comm->m_nLength + insize) - MAXBUF*2;

			Comm->m_pEvent->ResetEvent();
			memcpy(Comm->m_sInBuf+Comm->m_nLength, buf, insize);
			Comm->m_nLength += insize;
			Comm->m_pEvent->SetEvent();

			if(Comm->m_iRecvDataLen == 0)
			{
				if(Comm->m_nLength >= sizeof(int))
				{
					memcpy(&Comm->m_iRecvDataLen, Comm->m_sInBuf, sizeof(int));
					Comm->m_nLength -= sizeof(int);
					memmove(Comm->m_sInBuf, Comm->m_sInBuf+sizeof(int), Comm->m_nLength);
					Comm->m_iRecvDataLen = abs(Comm->m_iRecvDataLen);
				}
			}
			if(Comm->m_iRecvDataLen && Comm->m_nLength >= Comm->m_iRecvDataLen)
			{
				LPARAM temp = (LPARAM)Comm;
				SendMessage(Comm->m_hWnd, WM_MYRECEIVE, Comm->m_iRecvDataLen, temp);
			}
		}
	}
	PurgeComm(Comm->m_hComDev, PURGE_TXABORT|PURGE_RXABORT|PURGE_TXCLEAR|PURGE_RXCLEAR);
	LPARAM temp = (LPARAM)Comm;
	SendMessage(Comm->m_hWnd, WM_MYCLOSE, 0, temp);

	AfxEndThread(TRUE);
	return 0;
}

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
		m_packetQueue.pop_front();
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
			m_packetQueue.pop_front();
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

	m_packetQueue.push_back(pDat);

	iCount++;
	::LeaveCriticalSection(&m_cs);
}

char* CPacketQueue232::Pop()
{
	char* pDat;

	::EnterCriticalSection(&m_cs);
	pDat = m_packetQueue.front();
	m_packetQueue.pop_front();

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
