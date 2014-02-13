// PYH_Comm.cpp : implementation file
//

#include "stdafx.h"
//#include "	\ add additional includes here"
#include "NWGWarGameIO.h"
#include ".\..\KNCCSToCH\KNCCSToCHDlg.h"
#include ".\ch232data.h"
#include ".\cobjectmanager.h"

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
	m_iSendMessageProgTCP = 0;

	m_hComDev = NULL;

	memset(m_sInBuf, 0, MAXBUF*2);
	m_pEvent = new CEvent(FALSE,TRUE);

	m_pQueue = NULL;

	m_pRecvQueue = NULL;

	hfile = NULL;
	m_iRecvDataLen = 0;
	m_iSend232Count = 0;
	m_iReflashCount = 0;

	m_pCWinThread232 = NULL;
	m_pCWinThread_Recv = NULL;
}

CNWGWarGameIO::~CNWGWarGameIO()
{
	if (m_bIsOpenned)
		Close();
	delete m_pEvent;
	m_pEvent = NULL;

	if(::WaitForSingleObject(m_pCWinThread232, INFINITE)==WAIT_OBJECT_0) // 스레드가 리턴될 때까지 기다린다...
        CloseHandle(m_pCWinThread232);
	if(::WaitForSingleObject(m_pCWinThread_Recv, INFINITE)==WAIT_OBJECT_0) // 스레드가 리턴될 때까지 기다린다...
        CloseHandle(m_pCWinThread_Recv);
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
    struct    tm tblock;
	__time64_t long_time;
	_time64(&long_time);

    _localtime64_s(&tblock, &long_time);
	sprintf_s(tmp, 256, ".\\log\\CHDataLog_%04d%02d%02d.log", tblock.tm_year+1900, tblock.tm_mon+1, tblock.tm_mday);
#ifdef B_LOG_WRITE
	hfile = CreateFile(tmp, FILE_APPEND_DATA, FILE_SHARE_READ, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
#else
	hfile = NULL;
#endif

	return TRUE;
}

CString CNWGWarGameIO::MakeEDX(char *chEDX)
{
	CString strReturn, strConv = "";
	int iOder = 0;
	char cTime[16], cOder[6];
    struct    tm tblock;
	__time64_t long_time;
	_time64(&long_time);                /* Get time as long integer. */

    _localtime64_s(&tblock, &long_time);
	sprintf_s(cTime, 16, "%04d%02d%02d%02d%02d%02d",	tblock.tm_year + 1900, 
														tblock.tm_mon  + 1,
														tblock.tm_mday,
														tblock.tm_hour,
														tblock.tm_min,
														tblock.tm_sec);
	memcpy(cOder, chEDX+3, 5); cOder[5] = '\0';
	iOder = atoi(cOder);
	switch(iOder)
	{
	case 1:		// 표적
		iOder = 10;
		strConv = MakeKDCCSName(iOder, chEDX);
		break;
	case 5:		// 연동 상태
		memcpy(cOder, chEDX+33, 1); cOder[1] = '\0';
		if(atoi(cOder) == NULL_LIST)
		{
#ifdef B_EDX_ADDSENDMODE
			strReturn = "LST00010/0/-//";
#else
			strReturn.Format("INTRO// KMTF/EXER/1.0/CHKN0040/KNCCS/CHUNGHAE/%s// EDX/CUDM:C// BODY// LST00010/0/-// CLOSE//", cTime);
			m_pMainView->ClearUnitList();
#endif
			return strReturn;
		}
		else
			iOder = 30;
		strReturn.Format("%s", chEDX);
		return strReturn;
	case 999:	// 삭제
		iOder = 20;
		strConv = MakeKDCCSName(iOder, chEDX);
		break;
	case 8920:	// 시뮬타임
		iOder = 150;
		strReturn.Format("%s", chEDX);
		if(m_pMainView)
		{
			char chTmp[5];
			int ii, iy, im, id, is, ib;
			CDataBase recvPack;
			recvPack.split(chEDX, "/");

			ii = 0;
			memset(chTmp, 0, 5);
			memcpy(chTmp, recvPack.m_stdStr[1].c_str()+ii, 4); ii+=4;
			iy = atoi(chTmp);
			memset(chTmp, 0, 5);
			memcpy(chTmp, recvPack.m_stdStr[1].c_str()+ii, 2); ii+=2;
			im =atoi(chTmp);
			memset(chTmp, 0, 5);
			memcpy(chTmp, recvPack.m_stdStr[1].c_str()+ii, 2); ii+=2;
			id = atoi(chTmp);
			memset(chTmp, 0, 5);
			memcpy(chTmp, recvPack.m_stdStr[1].c_str()+ii, 2); ii+=2;
			is = atoi(chTmp);
			memset(chTmp, 0, 5);
			memcpy(chTmp, recvPack.m_stdStr[1].c_str()+ii, 2); ii+=2;
			ib = atoi(chTmp);
			m_pMainView->SendResult(iy, im, id, is, ib);
		}
		return strReturn;
	// 작전
	case 3625:	// 특수전침투완료
	case 3645:	// 상륙전돌격완료
	case 5601:	// 항공강습완료보고서
	case 5621:	// 특수부대정찰결과보고서
	case 5622:	// 특수부대장애물접촉보고서
	case 5623:	// 특수부대장애물제거보고서
	case 5625:	// 특수부대정찰보고서
	case 5626:	// 특수부대암무실패보고서
	case 5682:	// 기뢰부설완료보고
	case 5686:	// 기뢰발견보고
	case 5687:	// 기뢰탐색완료보고
	case 5688:	// 소해완료보고
	case 5392:	// 손상평가보고서
		iOder = 50;
		strConv = MakeKDCCSName(iOder, chEDX);
		break;
	// 정보
	case 15392:	// 적 생성
	case 25392:	// 손상평가보고서
	case 35392:	// 적 침몰
		iOder = 60;
		strConv = MakeKDCCSName(iOder, chEDX);
		break;
	// 전장환경
	case 2516:		// 전장환경
	case 2518:		// 장애물
	case 12518:		// 장애물 삭제
		strConv.Format("%s", chEDX);
		break;
	case 2231:
	case 2241:
		MakeKDCCSName(2230, chEDX);
		break;

	default:
		if(strncmp(cOder, "SS", 2) == 0)
		{
			iOder = 140;
			MakeKDCCSName(iOder, chEDX);
			return NULL;
		}
		else
		{
			strConv.Format("알수없는 명령이다. -> %d\n%s", iOder, chEDX);
			WriteErr_Log(chEDX, strConv);
			return NULL;
		}
		break;
	}
#ifdef B_EDX_ADDSENDMODE
	strReturn.Format("%s", strConv);
#else
	if(strConv.GetLength() > 0)
		strReturn.Format("INTRO// KMTF/EXER/1.0/CHKN00%02d/KNCCS/CHUNGHAE/%s// EDX/CUDM:C// BODY// %s CLOSE//", 
						iOder, cTime, strConv);
	else
		strReturn.Format("INTRO// KMTF/EXER/1.0/CHKN00%02d/KNCCS/CHUNGHAE/%s// EDX/CUDM:C// BODY// %s CLOSE//", 
						iOder, cTime, chEDX);
#endif
	return strReturn;
}

CString CNWGWarGameIO::MakeKDCCSName(int iOder, char* chEDX)
{
	if(m_pMainView == NULL) return NULL;

	int iIndex = 0, iUnitKind = -1, iKeyNum = 0;
	char chName[7];
	CString cs = "";

	memset(chName, 0, 7);
	CDataBase recvPack;

	if(iOder == 50)
	{
		std::string stdtext = chEDX;
		recvPack.m_stdStr.push_back(stdtext.substr(0, 8));
		recvPack.m_stdStr.push_back(stdtext.substr(9, 4));
		recvPack.m_stdStr.push_back(stdtext.substr(14, stdtext.length()-16));
	}
	else
		recvPack.split(chEDX, "/");

	const char *chKNCSName;

	switch(iOder)
	{
	case 10:		// 표적
		chKNCSName = recvPack.m_stdStr[4].c_str();

		iIndex = 6;
		iUnitKind = atoi(recvPack.m_stdStr[iIndex].c_str());
		switch(iUnitKind)
		{
		case 1: // 배
			iUnitKind = UNIT_SHIP;
			break;
		case 2: // 잠수함
			iUnitKind = UNIT_SUBMARINE;
			break;
		case 3: // 비행기
			iUnitKind = UNIT_AIRCRAFT;
			break;
		case 17:
			iUnitKind = UNIT_MISSILE;
			break;
		default:
			cs.Format("일치하는 유닛 유형이 없다. -> %d", iUnitKind);
			WriteErr_Log(chEDX, cs);
			return NULL;
		}
		iKeyNum = atoi(recvPack.m_stdStr[3].c_str());
		iIndex = atoi(recvPack.m_stdStr[9].c_str());

		if(iUnitKind==UNIT_MISSILE)
		{
			memcpy(chName, chKNCSName, 6);
		}
		else if(!m_pMainView->m_pExcelManager[iUnitKind]->GetKNCCSName(iIndex, chKNCSName, chName))
		{
			if(iUnitKind == UNIT_SHIP || iUnitKind == UNIT_SUBMARINE)
			{
				if(chKNCSName[0] == 'k' || chKNCSName[0] == 'K')
				{
					if(strlen(chKNCSName) > 6)
						memcpy(chName, chKNCSName+1, 6);
					else
						memcpy(chName, chKNCSName+1, strlen(chKNCSName)-1);
				}
				else if(strlen(chKNCSName) > 6)
				{
					memcpy(chName, chKNCSName, 6);
				}
				else
				{
					memcpy(chName, chKNCSName, strlen(chKNCSName));
				}
			}
			else
			{
				if(chKNCSName[0] == 'k' || chKNCSName[0] == 'K')
				{
					if(strlen(chKNCSName) > 6)
					{
						if(strlen(chKNCSName) > 7)
							memcpy(chName, chKNCSName+(strlen(chKNCSName)-6), 6);
						else
							memcpy(chName, chKNCSName+1, strlen(chKNCSName)-1);
					}
					else
						memcpy(chName, chKNCSName+1, strlen(chKNCSName)-1);
				}
				else if(strlen(chKNCSName) > 6)
				{
					memcpy(chName, chKNCSName+(strlen(chKNCSName)-6), 6);
				}
				else
				{
					memcpy(chName, chKNCSName, strlen(chKNCSName));
				}
			}
		}

		{
			CSingleLock lockObj((CSyncObject*)m_pEvent, FALSE);
			lockObj.Lock();

			std::map <int, stUnitList*>::iterator iTmpIndex;
			iTmpIndex = m_pMainView->m_UnitList.find(iKeyNum);

			if(iTmpIndex == m_pMainView->m_UnitList.end())
			{
				stUnitList *stList = new stUnitList;

				stList->iiD = iKeyNum;
				stList->iSide = atoi(recvPack.m_stdStr[5].c_str());
				if(stList->iSide != 2)
					stList->iView = 1;
				stList->iType = atoi(recvPack.m_stdStr[9].c_str());
				memcpy(stList->chName, chName, 7);

				m_pMainView->m_UnitList[iKeyNum] = stList;
				m_pMainView->m_iListCount++;

				if(stList->iSide != 2)
				{
					cs.Format("%s", chEDX);
					cs.Replace(chKNCSName, chName);

					stList->dwRecvTime = GetTickCount();
					stList->strPacket.Format("%s", cs);
				}
			}
			else
			{
				stUnitList *tmp = iTmpIndex->second;
				if(tmp->iView != 4 && tmp->iView != 0)
				{
					cs.Format("%s", chEDX);
					cs.Replace(chKNCSName, chName);

					tmp->dwRecvTime = GetTickCount();
					tmp->strPacket.Format("%s", cs);
				}
				else if(tmp->iView == 4)
				{
					if(recvPack.m_stdStr.size() > 20)
					{
						cs.Format("CHA00001/CHA00001/%s/%s/%s/4/%s/0/0/0/%s/%s/%s/%s/%s/%s/%s/%s/%s/%s/%s//", recvPack.m_stdStr[2].c_str(), recvPack.m_stdStr[3].c_str(), recvPack.m_stdStr[4].c_str(), recvPack.m_stdStr[6].c_str(),
							recvPack.m_stdStr[10].c_str(),recvPack.m_stdStr[11].c_str(),recvPack.m_stdStr[12].c_str(),recvPack.m_stdStr[13].c_str(),recvPack.m_stdStr[14].c_str(),recvPack.m_stdStr[15].c_str(),
							recvPack.m_stdStr[16].c_str(),recvPack.m_stdStr[17].c_str(),recvPack.m_stdStr[18].c_str(),recvPack.m_stdStr[19].c_str(),recvPack.m_stdStr[20].c_str());
					}
					else
						cs.Format("%s", chEDX);

					cs.Replace(chKNCSName, tmp->chSubName); 
					if(strncmp(tmp->chSubName, "SUF", 3) == 0) // 미식별 수상함
						cs.Replace(recvPack.m_stdStr[19].c_str(), "SUSP-----------");
					else if(strncmp(tmp->chSubName, "SUB", 3) == 0) // 미식별 잠수함
						cs.Replace(recvPack.m_stdStr[19].c_str(), "SUUP-----------");
					else // 미식별 비행기
						cs.Replace(recvPack.m_stdStr[19].c_str(), "SUAP-----------");

					tmp->dwRecvTime = GetTickCount();
					tmp->strPacket.Format("%s", cs);
				}
			}

			lockObj.Unlock();
		}
		break;
	case 20:	// 삭제
		{
			chKNCSName = recvPack.m_stdStr[4].c_str();

			iKeyNum = atoi(recvPack.m_stdStr[3].c_str());

			std::map <int, stUnitList*>::iterator iTmpIndex;
			iTmpIndex = m_pMainView->m_UnitList.find(iKeyNum);
			if(iTmpIndex == m_pMainView->m_UnitList.end())
			{
				CString tmp;
				return NULL;
			}

			stUnitList *tmp = iTmpIndex->second;
			iIndex = tmp->iiD;
			memcpy(chName, tmp->chName, 6);

			cs.Format("%s", chEDX);
			cs.Replace(chKNCSName, chName);

			delete tmp;
			m_pMainView->m_UnitList.erase(iKeyNum);
			m_pMainView->m_iListCount--;
		}
		break;
	case 50:	// 작전
		cs.Format("%s/%s/%s//", recvPack.m_stdStr[0].c_str(), recvPack.m_stdStr[1].c_str(), recvPack.m_stdStr[2].c_str());
		break;
	case 60:	// 정보
		{
			int i;
			BOOL bFindName = FALSE;
			memset(chName, 0, 7);
			chKNCSName = recvPack.m_stdStr[3].c_str();

			for(i=0; i<MAX_UNITNUM; i++)
			{
				if(m_pMainView->m_pExcelManager[i]->GetKNCCSName(0, chKNCSName, chName))
				{
					bFindName = TRUE;
					break;
				}
			}
			if(!bFindName)
			{
				memcpy(chName, chKNCSName, 6);
			}

			iKeyNum = atoi(recvPack.m_stdStr[2].c_str());
			std::map <int, stUnitList*>::iterator iTmpIndex;
			iTmpIndex = m_pMainView->m_UnitList.find(iKeyNum);
			if(iTmpIndex != m_pMainView->m_UnitList.end())
			{
				int iOrgLen = strlen(chEDX);
				if(chEDX)
				{
					// ID삭제
					memset(chEDX, 0, iOrgLen);

					stUnitList* tmpUnitList = iTmpIndex->second;
					if(tmpUnitList->iType < 2000 && tmpUnitList->iType > 999) // 함정만 처리
					{
						if(atoi(recvPack.m_stdStr[6].c_str()) == CItemConst::RED)
							sprintf_s(chEDX, iOrgLen,"%s/%s/%s/%s/%s//", recvPack.m_stdStr[0].c_str(), recvPack.m_stdStr[1].c_str(), recvPack.m_stdStr[3].c_str(), recvPack.m_stdStr[4].c_str(), recvPack.m_stdStr[5].c_str());
						else
						{
							char chTmp[9];
							char chTmp2[9];
							memcpy(chTmp2, recvPack.m_stdStr[0].c_str()+3, 5); chTmp2[5] = '\0';
							sprintf_s(chTmp, 9, "CHA%d", atoi(chTmp2)+30000);
							sprintf_s(chEDX, iOrgLen,"%s/%s/%s/%s/%s//", chTmp, recvPack.m_stdStr[1].c_str(), recvPack.m_stdStr[3].c_str(), recvPack.m_stdStr[4].c_str(), recvPack.m_stdStr[5].c_str());
						}
					}
					else
						return NULL;
				}
				else
					return NULL;
				cs.Format("%s", chEDX);
				cs.Replace(chKNCSName, chName);
			}
			else
			{
				return NULL;
			}
		}
		break;
	case 140:	// 군수
		{
			iKeyNum = atoi(recvPack.m_stdStr[1].c_str());
			std::map <int, stUnitList*>::iterator iTmpIndex;
			iTmpIndex = m_pMainView->m_UnitList.find(iKeyNum);
			if(iTmpIndex != m_pMainView->m_UnitList.end())
			{
				stUnitList *tmp = iTmpIndex->second;

				// 군수지원
				char chTmp[3];
				int iTmpOder, i, j, k, l;

				//CHCSS040
				memcpy(chTmp, recvPack.m_stdStr[0].c_str()+5, 2); chTmp[2] = '\0';
				iTmpOder = atoi(chTmp);
				switch(iTmpOder)
				{
				case 1:		// 무기현황
					j = atoi(recvPack.m_stdStr[2].c_str()); // 횟수
					k = atoi(recvPack.m_stdStr[3].c_str()); // 탄종류

					switch(*(recvPack.m_stdStr[0].c_str()+7))
					{
					case '0': // 초기값
						for(i=0; i<j; i++)
						{
							int ii, jj = 1;
							l = 0;

							if((int)recvPack.m_stdStr.size() <= 4+i*6) continue;

							for(ii=0; ii<(int)strlen(recvPack.m_stdStr[4+i*6].c_str()); ii++)
							{
								l += jj*(recvPack.m_stdStr[4+i*6].c_str()[ii]-'0');
								jj *= 10;
							}

							std::map <int, stAmmuniList*>::iterator pTmpMap;
							pTmpMap = tmp->m_AmmuniList[k].find(l);

							if(pTmpMap == tmp->m_AmmuniList[k].end())
							{
								typedef pair <int, stAmmuniList*> str_Pair;
								stAmmuniList *stList = new stAmmuniList;

								memcpy(stList->chAmmunition, recvPack.m_stdStr[4+i*6].c_str(), strlen(recvPack.m_stdStr[4+i*6].c_str()));
								for(ii=1; ii<6; ii++)
								{
									if((int)recvPack.m_stdStr.size() <= 5+i*6+ii-1) continue;
									stList->iAmmunition[ii-1] = atoi(recvPack.m_stdStr[5+i*6+ii-1].c_str());
								}
								(tmp->m_AmmuniList[k])[l] = stList;
								tmp->m_iListCount[k]++;
							}
							else
							{
								stAmmuniList *tmpAmmuni = pTmpMap->second;
								memcpy(tmpAmmuni->chAmmunition, recvPack.m_stdStr[4+i*6].c_str(), strlen(recvPack.m_stdStr[4+i*6].c_str()));
								for(ii=1; ii<6; ii++)
								{
									if((int)recvPack.m_stdStr.size() <= 5+i*6+ii-1) continue;
									tmpAmmuni->iAmmunition[ii-1] = atoi(recvPack.m_stdStr[5+i*6+ii-1].c_str());
								}
							}
						}
						break;
					case '1': // 공,수급
						for(i=0; i<j; i++)
						{
							int ii, jj = 1;
							l = 0;
							if((int)recvPack.m_stdStr.size() <= 4+i*6) continue;
							for(ii=0; ii<(int)strlen(recvPack.m_stdStr[4+i*6].c_str()); ii++)
							{
								l += jj*(recvPack.m_stdStr[4+i*6].c_str()[ii]-'0');
								jj *= 10;
							}

							std::map <int, stAmmuniList*>::iterator pTmpMap;

							pTmpMap = tmp->m_AmmuniList[k].find(l);
							if(pTmpMap != tmp->m_AmmuniList[k].end())
							{
								stAmmuniList *tmpAmmuni = pTmpMap->second;
								for(ii=1; ii<5; ii++)
								{
									if((int)recvPack.m_stdStr.size() <= 5+i*4+ii-1) continue;
									tmpAmmuni->iAmmunition[ii+1] = atoi(recvPack.m_stdStr[5+i*4+ii-1].c_str());
								}
							}
						}
						break;
					case '2': // 소비
						for(i=0; i<j; i++)
						{
							int ii, jj = 1;
							l = 0;
							if((int)recvPack.m_stdStr.size() <= 4+i*6) continue;
							for(ii=0; ii<(int)strlen(recvPack.m_stdStr[4+i*6].c_str()); ii++)
							{
								l += jj*(recvPack.m_stdStr[4+i*6].c_str()[ii]-'0');
								jj *= 10;
							}

							std::map <int, stAmmuniList*>::iterator pTmpMap;

							pTmpMap = tmp->m_AmmuniList[k].find(l);
							if(pTmpMap != tmp->m_AmmuniList[k].end())
							{
								stAmmuniList *tmpAmmuni = pTmpMap->second;
								if((int)recvPack.m_stdStr.size() <= 5+i*2) continue;
								tmpAmmuni->iAmmunition[4] = atoi(recvPack.m_stdStr[5+i*2].c_str());
							}
						}
						break;
					}
					break;
				case 2:		// 유류현황
					j = atoi(recvPack.m_stdStr[2].c_str());
					switch(*(recvPack.m_stdStr[0].c_str()+7))
					{
					case '0': // 초기값
						for(i=0; i<j; i++)
						{
							if((int)recvPack.m_stdStr.size() <= 3+i*6) continue;
							l = atoi(recvPack.m_stdStr[3+i*6].c_str())-1;
							for(k=0; k<5; k++)
							{
								if((int)recvPack.m_stdStr.size() <= 3+i*6+k+1) continue;
								tmp->iOil[l][k] = atoi(recvPack.m_stdStr[3+i*6+k+1].c_str());
							}
						}
						break;
					case '1': // 공,수급
						for(i=0; i<j; i++)
						{
							if((int)recvPack.m_stdStr.size() <= 3+i*4) continue;
							l = atoi(recvPack.m_stdStr[3+i*4].c_str())-1;
							for(k=1; k<5; k++)
							{
								if((int)recvPack.m_stdStr.size() <= 3+i*4+k) continue;
								tmp->iOil[l][k+1] = atoi(recvPack.m_stdStr[3+i*4+k].c_str());
							}
						}
						break;
					case '2': // 소비
						for(i=0; i<j; i++)
						{
							if((int)recvPack.m_stdStr.size() <= 3+i*2) continue;
							l = atoi(recvPack.m_stdStr[3+i*2].c_str())-1;
							if((int)recvPack.m_stdStr.size() <= 4+i*2) continue;
							tmp->iOil[l][4] = atoi(recvPack.m_stdStr[4+i*2].c_str());
						}
						break;
					}
					break;
				case 3:		// 인원현황 총
					switch(*(recvPack.m_stdStr[0].c_str()+7))
					{
					case '0':	// 총
						for(i=0; i<5; i++)
						{
							if((int)recvPack.m_stdStr.size() > 2+i*3+2)
							{
								j = atoi(recvPack.m_stdStr[2+i*3].c_str())-1; // 0:장교,1:부사관,2:병사...
								tmp->iCrewmanTot[j][0] = atoi(recvPack.m_stdStr[2+i*3+1].c_str());
								tmp->iCrewmanTot[j][1] = atoi(recvPack.m_stdStr[2+i*3+2].c_str());
							}
							else
								break;
						}
						break;
					case '1':	// 사망자 2
					case '2':	// 부상자 1
					case '3':	// 실종자 3
					case '4':	// 후송자 4
					case '5':	// 입원자 1
					case '6':	// 회복자 4
					case '7':	// 동원자 5
					case '8':	// 예비자 5
					case '9':	// 포로   6
						k = *(recvPack.m_stdStr[0].c_str()+7) - '1';
						for(i=0; i<4; i++)
						{
							if((int)recvPack.m_stdStr.size() > 2+i*3+2)
							{
								j = atoi(recvPack.m_stdStr[2+i*3].c_str())-1; // 0:장교,1:부사관,2:병사...
								tmp->iCrewman[j][k] = atoi(recvPack.m_stdStr[2+i*3+2].c_str());
							}
							else
								break;
						}
						break;
					case 'A':	// 삭제
						for(i=0; i<4; i++)
						{
							tmp->iCrewmanTot[i][0] = 0;
							tmp->iCrewmanTot[i][1] = 0;
							for(j=0; j<9; j++)
								tmp->iCrewman[i][j] = 0;
						}
						break;
					}
					break;
				case 4:		// 환자현황
					for(i=0; i<2; i++)
					{
						if((int)recvPack.m_stdStr.size() <= 2+i) continue;
						tmp->iEmbarper[i] = atoi(recvPack.m_stdStr[2+i].c_str());
					}
					break;
				default:
					cs.Format("알수없는 명령이다. -> %s\n%s", recvPack.m_stdStr[0].c_str(), chEDX);
					WriteErr_Log(chEDX, cs);
					break;
				}
			}
			return NULL;
		}
		break;
	case 2230:
		{
			int iSearchId = atoi(recvPack.m_stdStr[2].c_str());
			int icount = atoi(recvPack.m_stdStr[3].c_str());
			int iNo, iAliasIdent;
			CString strSubName;
			
			std::map <int, stUnitList*>::iterator iTmpIndex;

			CSingleLock lockObj((CSyncObject*)m_pEvent, FALSE);
			lockObj.Lock();

			if(icount != 0)
			{
				int strsize = recvPack.m_stdStr.size();

				for(int i=0; i<icount; i++)
				{
					if(strsize > 4+i*3+2)
					{
						iNo = atoi(recvPack.m_stdStr[4+i*3].c_str());
						iAliasIdent = atoi(recvPack.m_stdStr[4+i*3+1].c_str());
						strSubName.Format("%s", recvPack.m_stdStr[4+i*3+2].c_str());

						iTmpIndex = m_pMainView->m_UnitList.find(iNo);

						if(iTmpIndex != m_pMainView->m_UnitList.end())
						{
							stUnitList *tmp = iTmpIndex->second;
							if(tmp->iSide == 2)
							{
								tmp->iView = iAliasIdent;
								tmp->bCheck = TRUE;
								if(tmp->iView == 4)
								{
									memset(tmp->chSubName, 0, 7);
									memcpy(tmp->chSubName, (LPSTR)(LPCSTR)strSubName, 6);
								}
							}
						}
					}
				}
				if(icount != 100)
				{
					iTmpIndex = m_pMainView->m_UnitList.begin();
					for(; iTmpIndex != m_pMainView->m_UnitList.end(); )
					{
						stUnitList* object = iTmpIndex->second;
						iTmpIndex++;
						if(object->iSide == 2)
						{
							if(object->bCheck == FALSE)
								object->iView = FALSE;
							else
								object->bCheck = FALSE;
						}
					}
				}
			}
			lockObj.Unlock();
		}
		return NULL;
		break;
	case 150: // DMC 시간
		cs.Format("%s//", recvPack.m_stdStr[1].c_str());
		break;
	default:
		cs.Format("처리 할 수 있는 명령이 아니다. -> %d", iOder);
		WriteErr_Log(chEDX, cs);
		return NULL;
	}

	return cs;
}

void CNWGWarGameIO::SetSubscriber(CKNCCSToCHDlg* pMainView)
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
	int		tmpLen = len * -1;

	ClearCommError(m_hComDev, &ErrorFlags, &ComStat);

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

	ClearCommError(m_hComDev, &ErrorFlags, &ComStat);
	
	return bRet;
}

int CNWGWarGameIO::InputQueue(LPSTR strinbuf, int len, BOOL bLock)
{
	// argument value is not valid
	if(len == 0) {
		strinbuf[0] = '\0';
		return 0;
	}
	else
	{
		if(bLock)
		{
			CSingleLock lockObj((CSyncObject*)m_pEvent, FALSE);
			lockObj.Lock();
			m_pQueue->Push232(strinbuf, len);
			lockObj.Unlock();

			return len;
		}
		else
		{
			m_pQueue->Push232(strinbuf, len);

			return len;
		}
	}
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
			m_pQueue->Push232(m_sInBuf, m_nLength);
			memset(m_sInBuf, 0, MAXBUF*2);
			int tmp = m_nLength;
			m_nLength = 0;

			lockObj.Unlock();

			return tmp;
		}
		else
		{
			memcpy(inbuf, m_sInBuf, m_nLength);
			m_pQueue->Push232(m_sInBuf, m_nLength);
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
			m_pQueue->Push232(inbuf, m_nLength);
			memmove(m_sInBuf, m_sInBuf+len, MAXBUF*2-len);
			m_nLength -= len;

			lockObj.Unlock();
		}
		else
		{
			memcpy(inbuf, m_sInBuf, len);
			m_pQueue->Push232(inbuf, m_nLength);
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

			m_pRecvQueue->Push232(m_sInBuf, m_nLength);
			memset(m_sInBuf, 0, MAXBUF*2);
			tmp = m_nLength;
			m_nLength = 0;

			lockObj.Unlock();
		}
		else
		{
#ifdef _ADDSENDMODE
			int i, ilen, iadd=sizeof(int);
			char *pData = NULL;

			memcpy(&m_iSend232Count, m_sInBuf, iadd);
			for(i=0; i<m_iSend232Count; i++)
			{
				memcpy(&ilen, m_sInBuf+iadd, sizeof(int)); iadd+=sizeof(int);
				pData = m_sInBuf+iadd;
				m_pRecvQueue->Push232(pData, ilen);
				iadd += ilen;
			}
#else
			m_pRecvQueue->Push232(m_sInBuf, m_nLength);
#endif
			memset(m_sInBuf, 0, MAXBUF*2);
			tmp = m_nLength;
			m_nLength = 0;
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
#ifdef _ADDSENDMODE
			int i, ilen, iadd=sizeof(int);

			memcpy(&m_iSend232Count, inbuf, iadd);
			for(i=0; i<m_iSend232Count; i++)
			{
				memcpy(&ilen, m_sInBuf+iadd, sizeof(int)); iadd+=sizeof(int);
				m_pRecvQueue->Push232(inbuf+iadd, ilen);
				iadd += ilen;
			}
#else
			m_pRecvQueue->Push232(inbuf, len);
#endif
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

void CNWGWarGameIO::ClearZero(int iSize)
{
}

void CNWGWarGameIO::WriteErr_Log(char* chEDX, CString Msg)
{
	//에러 로그를 남기기 시작.
	FILE* file;
	fopen_s(&file, DEV_ERRLOG,"at+");

	fprintf(file,"%s",chEDX);
	fprintf(file,"\r\n%s\r\n",((LPSTR)(LPCTSTR)Msg));
	fclose(file);
}

UINT CommThreadRecv(LPVOID lpData)
{
	CKNCCSToCHDlg* CHKDlg = NULL;
	CNWGWarGameIO* Comm = NULL;

	CHKDlg = (CKNCCSToCHDlg*)lpData;
	if(CHKDlg) Comm = CHKDlg->GetComm232();

	while ((Comm && CHKDlg->m_SkinButton_232.GetCheck()) || (CHKDlg && CHKDlg->GetQueue()->iCount > 0)) {
		if((CHKDlg && CHKDlg->GetRecvQueue()->GetSize()!=0) || (CHKDlg && CHKDlg->GetQueue()->GetSize()))
			PostMessage(Comm->GetMainHWND(), WM_MYQUEUEPROG, 0, 0);

		if(CHKDlg && CHKDlg->m_SkinButton_TCP.GetCheck())
			Sleep(1);
		else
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

	CKNCCSToCHDlg* CHKDlg = (CKNCCSToCHDlg*)lpData;
	CNWGWarGameIO* Comm = CHKDlg->m_Comm232;

	while (Comm && CHKDlg->m_SkinButton_232.GetCheck()) {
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

			if(!Comm->m_iRecvDataLen && Comm->m_nLength >= sizeof(int))
			{
				memcpy(&Comm->m_iRecvDataLen, Comm->m_sInBuf, sizeof(int));
				Comm->m_nLength -= sizeof(int);
				memmove(Comm->m_sInBuf, Comm->m_sInBuf+sizeof(int), Comm->m_nLength);
				Comm->m_iRecvDataLen = abs(Comm->m_iRecvDataLen);
			}
			if(Comm->m_iRecvDataLen && Comm->m_nLength >= Comm->m_iRecvDataLen)
			{
				int i;
				BYTE byParity = 0, byParity2;
				BOOL bReSend = TRUE;

				for(i=0; i<Comm->m_iRecvDataLen-1; i++)
					byParity += Comm->m_sInBuf[i];
				byParity2 = (BYTE)Comm->m_sInBuf[i];
				if(byParity == byParity2)
					bReSend = FALSE;
				SendMessage(Comm->m_hWnd, WM_MYRECEIVE, Comm->m_iRecvDataLen, (LPARAM)bReSend);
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
	m_iProgCount = 0;

	if(bReadFile)
	{
		FILE *fp = NULL;
		if(bReadFile == 1)
			fopen_s(&fp, ".\\QueueTCP.dat", "rt");
		else
			fopen_s(&fp, ".\\QueueSerial.dat", "rt");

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
			// TODO 테스트 때무에 잠시 막아 둠.
			if(bReadFile == 1)
				DeleteFile(".\\QueueTCP.dat");
			else
				DeleteFile(".\\QueueSerial.dat");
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

void CPacketQueue232::ClearQueue(char* chFile)
{
	int size = (int)m_packetQueue.size();
	if(size > 0) 
	{
		CString cs;
		FILE *fp;
		if(chFile)
			fopen_s(&fp, chFile, "at+");
		else
			fopen_s(&fp, ".\\QueueSerial.dat", "at+");
		for(int i=0; i<size; ++i)
		{
			char* pDat = m_packetQueue.front();
			m_packetQueue.pop();
			cs.Format("%s\n", pDat);
			fwrite((LPSTR)(LPCTSTR)cs, 1, cs.GetLength(), fp);
			delete [] pDat;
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
	m_iProgCount++;
	if(m_iProgCount > 100000000) m_iProgCount = 0;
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
