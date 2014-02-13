// KNCCSToCHDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "KNCCSToCH.h"
#include "KNCCSToCHDlg.h"
#include ".\KNCCSToCHdlg.h"
#include ".\ch232data.h"

#include ".\..\CHWarComm\CtmDistributeManager.h"
#include ".\..\CHWarComm\NAVI_IOCPClient.h"
#include ".\..\CHWarComm\CnmPacketQueue.h"
#include ".\cobjectmanager.h"
#include ".\STCP.h"
#include "CNetworkDlg.h"		// 네트워크 환경
#include "CSpreadSheet.h"		// 엑셀 관련

const CString APP_SECTION  = "KNCCSToCHTool";

const CString APP_SERVER = "SERVER";
const CString APP_IP = "IP";
const CString APP_PORT = "PORT";
const CString APP_RENEWPORT = "RENEWPORT";
const CString APP_PORTNO = "PORTNO";
const CString APP_BAUDRATE = "BAUDRATE";
const CString APP_PARITY = "PARITY";
const CString APP_DATABIT = "DATABIT";
const CString APP_STOPBIT = "STOPBIT";
const CString APP_LOGFILE = "LOGFILE";
const CString APP_SHOWUNITLIST = "SHOWUNITLIST";

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CKNCCSToCHDlg 대화 상자
CKNCCSToCHDlg::CKNCCSToCHDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CKNCCSToCHDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
//	SetTimer(
}

CKNCCSToCHDlg::~CKNCCSToCHDlg()
{
	int i;

	if(m_uTimer)
	{
		KillTimer(m_uTimer);
		m_uTimer = 0;
	}

	ClearUnitList();

	FileClose();

	if(m_pQueue)
	{
		m_pQueue->ClearQueue(".\\QueueTCP.dat"); // 미전송 데이터 저장

		delete m_pQueue;
		m_pQueue = NULL;
	}
	if(m_pRecvQueue)
	{
		m_pRecvQueue->ClearQueue(); // 미전송 데이터 저장

		delete m_pRecvQueue;
		m_pRecvQueue = NULL;
	}

	if(m_Comm232) 
	{
		m_Comm232->m_bIsOpenned = FALSE;
		m_Comm232->HandleClose();
		delete m_Comm232;
		m_Comm232 = NULL;
	}

	deleteSocket();

	if(pCH232_1001) delete pCH232_1001;
	if(pCH232_0005) delete pCH232_0005;
	if(pCH232_0999) delete pCH232_0999;

	ClearUnitList();

	for(i=0; i<MAX_UNITNUM; i++)
	{
		delete m_pExcelManager[i];
	}
}

void CKNCCSToCHDlg::ClearUnitList()
{
	if(m_iListCount == 0) return;

	std::map <int, stUnitList*>::iterator itr = m_UnitList.begin();
	try{
		for(; itr != m_UnitList.end(); )
		{
			stUnitList* object = itr->second;

			itr++;
			delete object;
		}
	}
	catch(...)
	{
		//에러 로그를 남기기 시작.
		FILE* file = NULL;
		fopen_s(&file, DEV_ERRLOG, "at+");
		fprintf(file,"%s\r\n","메모리 delete오류");
		fclose(file);
	}

	m_UnitList.clear();

	m_iListCount = 0;
}

void CKNCCSToCHDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BUTTON1, m_ctlClearList);
}

BEGIN_MESSAGE_MAP(CKNCCSToCHDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP

	ON_MESSAGE(ID_COMMUNICATE, OnCommunicate)
	ON_MESSAGE(ID_COMMUNICATE232, OnCommunicate232)
	ON_MESSAGE(WM_MYRECEIVE, OnReceive232)
	ON_MESSAGE(WM_MYCLOSE, OnThreadClosed)
	ON_MESSAGE(WM_MYQUEUEPROG, OnQueueProg)
	ON_COMMAND(IDM_LOGIN, OnLogin)
	ON_COMMAND(IDM_PROGSETUP, OnProgsetup)
	ON_COMMAND(ID_APP_EXIT, OnExitPro)
	ON_BN_CLICKED(ID_CHECK_TCP, OnBnClickedCheck1)
	ON_BN_CLICKED(ID_CHECK_232, OnBnClickedCheck2)
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_COMMAND(IDM_LOGOUT, OnLogout)
	ON_WM_TIMER()
ON_BN_CLICKED(IDC_BUTTON1, &CKNCCSToCHDlg::OnBnClickedButton1)
END_MESSAGE_MAP()


// CKNCCSToCHDlg 메시지 처리기
BOOL CKNCCSToCHDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CMenu *pMenu = GetSystemMenu(FALSE);
	pMenu->RemoveMenu(SC_CLOSE, MF_BYCOMMAND); // 종료버튼 비활성화

	// 이 대화 상자의 아이콘을 설정합니다. 응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	// 프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	m_dwIP = 0;
	m_nPort = 0;
	m_nReNewPort = 0;

	m_nResultCount = 0;

	m_uTimer = 0;
	m_iListCount = 0;

	m_iReadData232Num = -1;
	m_nSendTime = 0;
	m_dwRecvTime = 0;

	m_bMenuConnet = FALSE;

	fpCHLog = NULL;
	m_pManager = NULL;
	m_Comm232 = NULL;

	pCH232_1001 = NULL;
	pCH232_0005 = NULL;
	pCH232_0999 = NULL;

	//initialize socket
	InitSocket();
	//initialize value
	InitValues();

	return TRUE;  // 컨트롤에 대한 포커스를 설정하지 않을 경우 TRUE를 반환합니다.
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면 
// 아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
// 프레임워크에서 이 작업을 자동으로 수행합니다.
void CKNCCSToCHDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다. 
HCURSOR CKNCCSToCHDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CKNCCSToCHDlg::OnLogin()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	m_bMenuConnet = TRUE;
	m_SkinButton_TCP.SetCheck(BST_CHECKED);
	SendMessage(WM_COMMAND, MAKEWPARAM(ID_CHECK_TCP, BN_CLICKED));
}

void CKNCCSToCHDlg::OnProgsetup()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	OnProg();
}

LRESULT CKNCCSToCHDlg::OnThreadClosed(WPARAM length, LPARAM lpara)
{
	//overlapped i/o 핸들을 닫는다.
	if(m_Comm232)
	{
		m_Comm232->HandleClose();
		delete m_Comm232;
		m_Comm232 = NULL;
	}
	return 0;
}

LRESULT	CKNCCSToCHDlg::OnQueueProg(WPARAM length, LPARAM lpara)
{
	if(!m_pRecvQueue->IsEmpty())
	{
#ifdef _ADDSENDMODE
		if(!m_Comm232->m_pQueue)
			m_Comm232->SetQueue(m_pQueue, m_pRecvQueue);
		if(m_Comm232 && m_Comm232->m_iSendMessageProgTCP==1 && m_SkinButton_TCP.GetCheck())
			sendConnetState(1);

		if(m_iReadData232Num < 0)
		{
			int i;
			char *cTmp = NULL;
			char chTmp[10];
			DWORD dwWritten;

			for(i=0; i<m_Comm232->m_iSend232Count; i++)
			{
				cTmp = m_pRecvQueue->Pop();

				CString strEDX = m_Comm232->MakeEDX(cTmp);
				if(strEDX.GetLength() > 1)
				{
					m_Comm232->InputQueue((LPSTR)(LPCSTR)strEDX, strEDX.GetLength());

					CString strLog;
					struct    tm tblock;
					__time64_t long_time;
					_time64(&long_time);
					_localtime64_s(&tblock, &long_time);
					strLog.Format("%02d:%02d:%02d %s\n", tblock.tm_hour, tblock.tm_min, tblock.tm_sec, cTmp); // 전송 로그 남기기
					if(m_Comm232 && m_Comm232->hfile && m_Check_Log)
						WriteFile(m_Comm232->hfile, strLog, strLog.GetLength(), &dwWritten, NULL);
					memcpy(chTmp, cTmp, 8);
				}

				delete [] cTmp;
			}

			chTmp[8] = '1'; chTmp[9] = '\0';
			m_Comm232->Send(chTmp, (int)strlen(chTmp));
		}
		else
		{
			char *cTmp = NULL;
			DWORD dwWritten;

			cTmp = m_pRecvQueue->Pop();

			CString strEDX = m_Comm232->MakeEDX(cTmp);
			if(strEDX.GetLength() > 1)
			{
				m_Comm232->InputQueue((LPSTR)(LPCSTR)strEDX, strEDX.GetLength());

				CString strLog;
				struct    tm tblock;
				__time64_t long_time;
				_time64(&long_time);
				_localtime64_s(&tblock, &long_time);
				strLog.Format("%02d:%02d:%02d %s\n", tblock.tm_hour, tblock.tm_min, tblock.tm_sec, cTmp); // 전송 로그 남기기
				if(m_Comm232 && m_Comm232->hfile && m_Check_Log)
					WriteFile(m_Comm232->hfile, strLog, strLog.GetLength(), &dwWritten, NULL);
			}
			m_iReadData232Num--;
			delete [] cTmp;
		}
#else
		char *cTmp = NULL;

		cTmp = m_pRecvQueue->Pop();

		CString strEDX = m_Comm232->MakeEDX(cTmp);
		if(strEDX.GetLength() > 1)
		{
			char chTmp[10];

			memcpy(chTmp, cTmp, 8);
			chTmp[8] = '1'; chTmp[9] = '\0';
			if(!m_Comm232->m_pQueue)
				m_Comm232->SetQueue(m_pQueue, m_pRecvQueue);
			m_Comm232->InputQueue((LPSTR)(LPCSTR)strEDX, strEDX.GetLength());

			if(m_iReadData232Num < 0)
				m_Comm232->Send(chTmp, (int)strlen(chTmp));

			CString strLog;
			struct    tm tblock;
			__time64_t long_time;
			_time64(&long_time);
			_localtime64_s(&tblock, &long_time);
			strLog.Format("%02d:%02d:%02d %s\n", tblock.tm_hour, tblock.tm_min, tblock.tm_sec, cTmp); // 전송 로그 남기기
			if(m_Comm232 && m_Comm232->hfile && m_Check_Log)
				WriteFile(m_Comm232->hfile, strLog, strLog.GetLength(), &dwWritten, NULL);

			if(m_Comm232 && m_Comm232->m_iSendMessageProgTCP==1 && m_SkinButton_TCP.GetCheck())
				sendConnetState(1);
		}
		m_iReadData232Num--;
		delete [] cTmp;
#endif
	}

	BOOL bbb = m_SkinButton_TCP.GetCheck();
	bbb = m_pQueue->IsEmpty();
#ifdef B_EDX_ADDSENDMODE
	if(m_SkinButton_TCP.GetCheck() && !m_pQueue->IsEmpty() && (m_pQueue->GetSize() > 9 || GetTickCount()-m_nSendTime > 500))
#else
	if(m_SkinButton_TCP.GetCheck() && !m_pQueue->IsEmpty())
#endif
	{
#ifdef B_EDX_ADDSENDMODE
		m_nSendTime = GetTickCount();

		CString strSend, strConv, strSendBack;
		int i, iOder = 0, iOderBack = 0, iCount=0, iQueueCount = 0, iOderIntell;
		char cTime[16], cOder[10];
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

		iQueueCount = m_pQueue->GetSize();
		do
		{
			char *cTmp = m_pQueue->m_packetQueue._Get_container()[iCount];
			memcpy(cOder, cTmp+3, 5); cOder[5] = '\0';
			iOder = atoi(cOder);
			switch(iOder)
			{
			case 1:		// 표적
				iOder = 10;
				break;
			case 5:		// 연동 상태
				iOder = 30;
				break;
			case 10:
				iOder = 999;
				break;
			case 8920:	// 시뮬타임
				iOder = 150;
				break;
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
				break;
			// 정보
			case 15392:	// 적 생성
			case 25392:	// 손상평가보고서
			case 35392:	// 적 침몰
				iOderIntell = iOder;
				iOder = 60;
				break;
			case 45392:	// 적 생성
			case 55392:	// 손상평가보고서
			case 65392:	// 적 침몰
				iOderIntell = iOder;
				iOder = 110;
				break;
			// 전장환경
			case 2516:		// 전장환경
				iOder = 120;
				break;
			case 2518:		// 장애물
				iOder = 130;
				break;
			case 12518:		// 장애물 삭제
				iOder = 940;
				break;
			case 999:	// 삭제
				iOder = 20;
				break;
			default:
				if(strncmp(cTmp, "CHCSS", 5) == 0)
				{
					iOder = 140;
				}
				else
				{
					CString strLog;
					strLog.Format("알수없는 명령이다. -> %s\n", cTmp);
					m_Comm232->WriteErr_Log(cTmp, strLog);
				}
				break;
			}
			if(iOderBack == 0) iOderBack = iOder;
			if(iOderBack == iOder)
			{
				switch(iOderBack)
				{
				case 150:	// 시뮬타임
					sprintf_s(cOder, "DMC0010"); cTmp++;
					memcpy(cTmp, cOder, strlen(cOder));
					break;
				case 50:	// 작전
					sprintf_s(cOder, "CHOPR010");
					memcpy(cTmp, cOder, strlen(cOder));
					break;
				case 60:	// 정보
					sprintf_s(cOder, "CHINT010");
					memcpy(cTmp, cOder, strlen(cOder));
					break;
				case 110:	// 전근
					sprintf_s(cOder, "CHINT010");
					memcpy(cTmp, cOder, strlen(cOder));
					break;
				case 120:		// 전장환경
					sprintf_s(cOder, "CHINT020");
					memcpy(cTmp, cOder, strlen(cOder));
					break;
				case 130:		// 장애물
					sprintf_s(cOder, "CHINT030");
					memcpy(cTmp, cOder, strlen(cOder));
					break;
				case 140:		// 군수지원
					sprintf_s(cOder, "RMS0010");
					memcpy(cTmp, cOder, strlen(cOder));
					break;
				case 940:		// 장애물 삭제
					sprintf_s(cOder, "CHINT030");
					memcpy(cTmp, cOder, strlen(cOder));
					break;
				}
				if(iOderBack == 50)
					strConv.AppendFormat("%s", cTmp);
				else
					strConv.AppendFormat("%s ", cTmp);
				iCount++;
			}
		} while(iOderBack==iOder && iCount<10 && iQueueCount > iCount && iOderBack != 140 && iOderBack != 50); // 전투근무지원 전근지는 모아보내지 말고 한번씩 끊어서...

		int ilen;
		if(iOderBack == 60 || iOderBack == 110)
		{
			switch(iOderIntell)
			{
			case 15392:	// 적 생성
			case 45392:	// 적 생성
				strSend.Format("INTRO// KMTF/EXER/1.0/CHKN0%03d/KNCCS/CHUNGHAE/%s// EDX/CUDM:C// BODY// %sCLOSE//", 
									iOderBack, cTime, strConv);
				break;
			case 25392:	// 손상평가보고서
			case 55392:	// 손상평가보고서
				strSend.Format("INTRO// KMTF/EXER/1.0/CHKN0%03d/KNCCS/CHUNGHAE/%s// EDX/CUDM:U// BODY// %sCLOSE//", 
								iOderBack, cTime, strConv);
				break;
			case 35392:	// 적 침몰
			case 65392:	// 적 침몰
				strSend.Format("INTRO// KMTF/EXER/1.0/CHKN0%03d/KNCCS/CHUNGHAE/%s// EDX/CUDM:C// BODY// %sCLOSE//", 
								iOderBack, cTime, strConv);
				break;
			}
			strSendBack.Format("%s", strSend);
		}
		else
		{
			if(iOderBack == 940)
				strSend.Format("INTRO// KMTF/EXER/1.0/CHKN0%03d/KNCCS/CHUNGHAE/%s// EDX/CUDM:D// BODY// %sCLOSE//", 
								iOderBack, cTime, strConv);
			else if(iOderBack == 50)
				strSend.Format("INTRO//#KMTF/EXER/1.0/CHKN0%03d/KNCCS/CHUNGHAE/%s//#EDX/CUDM:C//#BODY//#%s#CLOSE//", 
								iOderBack, cTime, strConv);
			else
				strSend.Format("INTRO// KMTF/EXER/1.0/CHKN0%03d/KNCCS/CHUNGHAE/%s// EDX/CUDM:C// BODY// %sCLOSE//", 
								iOderBack, cTime, strConv);
			strSendBack.Format("%s", strSend);
			if(iOderBack == 50)
			{
				ilen = strSend.GetLength();
				strSend.Replace('#', 0xA);
			}
		}
		if(iOderBack != 50)
		{
			ilen = strSend.GetLength();
			strSend.Replace(' ', 0xA);
		}
		if(sendPacket((LPSTR)(LPCSTR)strSend, ilen))
		{
			if(m_Comm232 && m_Comm232->m_iSendMessageProgTCP==0)
			{
				m_Comm232->m_iSendMessageProgTCP = 1;
				SetButtonSkin(BUTTON_TCP, STATE_ON);

				RECT rt;
				m_SkinButton_TCP.GetWindowRect(&rt);
				m_SkinButton_TCP.SendMessage(WM_MOUSEMOVE, 0, MAKELPARAM(LOWORD(rt.left+1), LOWORD(rt.top+1)));
#ifndef B_LIST_CLEAR_TEST
				if(!m_uTimer)
					m_uTimer = SetTimer(ID_TIMER, 60000, NULL);

				if(!m_uTimer)
				{
					AfxMessageBox("Cannot set timer");
					PostQuitMessage(0);
					return 0;
				}
#endif
			}

			for(i=0; i<iCount; i++)
			{
				char *cTmp = m_pQueue->Pop();
				delete [] cTmp;
			}

			if(iOderBack == 999) // 리스트 클리어
				ClearUnitList();

			CString strLog;
			struct    tm tblock;
			__time64_t long_time;
			_time64(&long_time);
			_localtime64_s(&tblock, &long_time);
			DWORD dwWritten;

			strLog.Format("%02d:%02d:%02d %s\n", tblock.tm_hour, tblock.tm_min, tblock.tm_sec, strSendBack); // 전송 로그 남기기
			if(fpCHLog && m_Check_Log)
				WriteFile(fpCHLog, strLog, strLog.GetLength(), &dwWritten, NULL);
		}

#else
		char *cTmp = m_pQueue->GetFront();
		CString strSend;
		strSend.Format("%s", cTmp);
		int ilen = strSend.GetLength();
		strSend.Replace(' ', 0xA);

		if(sendPacket((LPSTR)(LPCSTR)strSend, ilen))
		{
			if(m_Comm232 && m_Comm232->m_iSendMessageProgTCP==0)
			{
				m_Comm232->m_iSendMessageProgTCP = 1;
				SetButtonSkin(BUTTON_TCP, STATE_ON);

				RECT rt;
				m_SkinButton_TCP.GetWindowRect(&rt);
				m_SkinButton_TCP.SendMessage(WM_MOUSEMOVE, 0, MAKELPARAM(LOWORD(rt.left+1), LOWORD(rt.top+1)));
#ifndef B_LIST_CLEAR_TEST
				if(!m_uTimer)
					m_uTimer = SetTimer(ID_TIMER, 60000, NULL);

				if(!m_uTimer)
				{
					AfxMessageBox("Cannot set timer");
					PostQuitMessage(0);
					return 0;
				}
#endif
			}

			m_pQueue->Pop();

			CString strLog;
			struct    tm tblock;
			__time64_t long_time;
			_time64(&long_time);
			_localtime64_s(&tblock, &long_time);
			DWORD dwWritten;

			strLog.Format("%02d:%02d:%02d %s\n", tblock.tm_hour, tblock.tm_min, tblock.tm_sec, cTmp); // 전송 로그 남기기
			if(fpCHLog && m_Check_Log)
				WriteFile(fpCHLog, strLog, strLog.GetLength(), &dwWritten, NULL);

			delete [] cTmp;
		}
#endif
	}

	PrintQueueInfo();

	return 0;
}

void CKNCCSToCHDlg::Send232(int ilen)
{
	if(m_Comm232)
	{
		m_Comm232->Send(m_pQueue->GetFront(), ilen);
	}
}

LRESULT CKNCCSToCHDlg::OnReceive232(WPARAM length, LPARAM lpara)
{
	if(m_Comm232)
	{
		if(length > 7)
		{
			// 전송된 데이터가 불안정하다.
			if(lpara)
			{
				m_Comm232->m_iErrorCount++;
				if(m_Comm232->m_iErrorCount > MAX_ERROR_COUNT)
				{
					AfxMessageBox("시리얼 케이블 상태가 좋지 않습니다. \n확인 후 다시 연결 해주세요.", MB_ICONINFORMATION);
					Logout232();
				}
				else
				{
					char chTmp[10];
					sprintf_s(chTmp, "CHA10002");
					m_Comm232->Send(chTmp, (int)strlen(chTmp));
				}
			}
			else
			{
				m_Comm232->m_iErrorCount = 0;
				m_Comm232->ReceiveQueue((int)length);
				m_Comm232->m_iRecvDataLen = 0;
				m_dwRecvTime = GetTickCount();
			}
		}
	}

	return 0;
}

LRESULT CKNCCSToCHDlg::OnCommunicate(WPARAM wParam, LPARAM lParam)
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	char *pData = (char*)lParam;
	CString strLog;

    struct    tm tblock;
	__time64_t long_time;
	_time64(&long_time);

    _localtime64_s(&tblock, &long_time);

	strLog.Format("%02d:%02d:%02d %s\r\n", tblock.tm_hour, tblock.tm_min, tblock.tm_sec, pData);

	delete[] pData;

	return 0;
}

LRESULT CKNCCSToCHDlg::OnCommunicate232(WPARAM wParam, LPARAM lParam)
{
	return 0;
}

BOOL CKNCCSToCHDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if (pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
    {
		pMsg->wParam = NULL;
    }

	return CDialog::PreTranslateMessage(pMsg);
}

void CKNCCSToCHDlg::OnDestroy()
{
	CDialog::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(m_uTimer)
	{
		KillTimer(m_uTimer);
		m_uTimer = 0;
	}
	deleteSocket();
}

void CKNCCSToCHDlg::OnBnClickedCheck1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(m_SkinButton_TCP.GetCheck())
	{
		OnLogon();
	}
	else
	{
		CMenu* pMenu = GetMenu();

		SetButtonSkin(BUTTON_TCP, STATE_OFF);

		pMenu->EnableMenuItem(IDM_LOGIN, MF_ENABLED);
		pMenu->EnableMenuItem(IDM_LOGOUT, MF_GRAYED);
		pMenu->EnableMenuItem(ID_APP_EXIT, MF_ENABLED);

		FileClose();
	}
}

void CKNCCSToCHDlg::OnBnClickedCheck2()
{
	if(m_SkinButton_232.GetCheck())
	{
		if(m_strPortNo.GetLength() < 1)
		{
			AfxMessageBox("COM 포트 설정이 안되어 있습니다.\n설정 후 다시 접속하세요.", MB_ICONINFORMATION);
			m_SkinButton_232.SetCheck(BST_UNCHECKED);
			SetButtonSkin(BUTTON_232, STATE_OFF);
			return;
		}

		if(Logon232OK())
		{
			SetButtonSkin(BUTTON_232, STATE_CONN);
			m_ctlClearList.EnableWindow(TRUE);
		}
		else
		{
			m_SkinButton_232.SetCheck(BST_UNCHECKED);
			SetButtonSkin(BUTTON_232, STATE_OFF);
			m_ctlClearList.EnableWindow(FALSE);
		}
	}
	else
	{
		SetButtonSkin(BUTTON_232, STATE_OFF);
		Logout232();

		m_ctlClearList.EnableWindow(FALSE);
	}
}

void CKNCCSToCHDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(nType == 0)
	{
		m_iDlgX = cx;
		m_iDlgY = cy;
	}
}

void CKNCCSToCHDlg::OnProg()
{
	CString strTmp;
	CWinApp* pApp = AfxGetApp();
	
	if(m_dwIP == 0)
	{
		strTmp = pApp->GetProfileString(APP_SECTION, APP_SERVER);
		m_dwIP = (DWORD)atol(strTmp);
		m_strIP = pApp->GetProfileString(APP_SECTION, APP_IP);
	}
	if(m_nPort == 0)
		m_nPort = pApp->GetProfileInt(APP_SECTION, APP_PORT, 0);
	if(m_nReNewPort == 0)
		m_nReNewPort = pApp->GetProfileInt(APP_SECTION, APP_RENEWPORT, 0);
	if(m_strPortNo.IsEmpty())
		m_strPortNo = pApp->GetProfileString(APP_SECTION, APP_PORTNO);
	if(m_strBaudRate.IsEmpty())
		m_strBaudRate = pApp->GetProfileString(APP_SECTION, APP_BAUDRATE);
	if(m_strParity.IsEmpty())
		m_strParity = pApp->GetProfileString(APP_SECTION, APP_PARITY);
	if(m_strDataBit.IsEmpty())
		m_strDataBit = pApp->GetProfileString(APP_SECTION, APP_DATABIT);
	if(m_strStopBit.IsEmpty())
		m_strStopBit = pApp->GetProfileString(APP_SECTION, APP_STOPBIT);
	m_Check_Log = pApp->GetProfileInt(APP_SECTION, APP_LOGFILE, 0);
	m_Check_List = pApp->GetProfileInt(APP_SECTION, APP_SHOWUNITLIST, 0);

	CCNetworkDlg dlg(this);

	dlg.m_dwIPAddress = m_dwIP;
	dlg.m_iPort = m_nPort;
	dlg.m_iReNewPort = m_nReNewPort;

	if(dlg.DoModal() == IDOK)
	{
		m_dwIP = dlg.m_dwIPAddress;
		m_nPort = dlg.m_iPort;
		m_nReNewPort = dlg.m_iReNewPort;

		BYTE byIP[4];
		byIP[0] = (BYTE)FIRST_IPADDRESS(m_dwIP);
		byIP[1] = (BYTE)SECOND_IPADDRESS(m_dwIP);
		byIP[2] = (BYTE)THIRD_IPADDRESS(m_dwIP);
		byIP[3] = (BYTE)FOURTH_IPADDRESS(m_dwIP);

		m_strIP.Format("%d.%d.%d.%d", byIP[0], byIP[1], byIP[2], byIP[3]);

		//레지스트리에 값 저장
		CWinApp* pApp = AfxGetApp();

		CString strTmp;
		strTmp.Format("%d", m_dwIP);
		pApp->WriteProfileString(APP_SECTION, APP_SERVER, strTmp);
		pApp->WriteProfileString(APP_SECTION, APP_IP, m_strIP);
		pApp->WriteProfileInt(APP_SECTION, APP_PORT, m_nPort);
		pApp->WriteProfileInt(APP_SECTION, APP_RENEWPORT, m_nReNewPort);

		pApp->WriteProfileString(APP_SECTION, APP_PORTNO, m_strPortNo);
		pApp->WriteProfileString(APP_SECTION, APP_BAUDRATE, m_strBaudRate);
		pApp->WriteProfileString(APP_SECTION, APP_PARITY, m_strParity);
		pApp->WriteProfileString(APP_SECTION, APP_DATABIT, m_strDataBit);
		pApp->WriteProfileString(APP_SECTION, APP_STOPBIT, m_strStopBit);
		pApp->WriteProfileInt(APP_SECTION, APP_LOGFILE, m_Check_Log);
		pApp->WriteProfileInt(APP_SECTION, APP_SHOWUNITLIST, m_Check_List);

		if(m_Check_List)
		{
			GetDlgItem(IDC_STATIC_UNITCOUNT2)->ShowWindow(SW_SHOWNORMAL);
			GetDlgItem(IDC_STATIC_UNITCOUNT)->ShowWindow(SW_SHOWNORMAL);
		}
		else
		{
			GetDlgItem(IDC_STATIC_UNITCOUNT2)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_STATIC_UNITCOUNT)->ShowWindow(SW_HIDE);
		}
	}
}

//  초기화 값을 지우는 함수
void CKNCCSToCHDlg::deleteSocket(void)
{
	if(m_pManager)
	{
		m_pManager->StopManager();
		Sleep(2000);

		delete m_pManager;
		m_pManager = NULL;
	}
}

// 초기화 변수 세팅함수
void CKNCCSToCHDlg::InitSocket(void)
{
}

// 변수값 초기화
void CKNCCSToCHDlg::InitValues()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CString strTmp;
	CWinApp* pApp = AfxGetApp();
	
	strTmp = pApp->GetProfileString(APP_SECTION, APP_SERVER);
	m_dwIP = (DWORD)atol(strTmp);
	m_strIP = pApp->GetProfileString(APP_SECTION, APP_IP);
	m_nPort = pApp->GetProfileInt(APP_SECTION, APP_PORT, 0);
	m_nReNewPort = pApp->GetProfileInt(APP_SECTION, APP_RENEWPORT, 0);

	m_strPortNo = pApp->GetProfileString(APP_SECTION, APP_PORTNO);
	m_strBaudRate = pApp->GetProfileString(APP_SECTION, APP_BAUDRATE);
	m_strParity = pApp->GetProfileString(APP_SECTION, APP_PARITY);
	m_strDataBit = pApp->GetProfileString(APP_SECTION, APP_DATABIT);
	m_strStopBit = pApp->GetProfileString(APP_SECTION, APP_STOPBIT);
	m_Check_Log = pApp->GetProfileInt(APP_SECTION, APP_LOGFILE, 0);
	m_Check_List = pApp->GetProfileInt(APP_SECTION, APP_SHOWUNITLIST, 0);

	if(m_Check_List)
	{
		GetDlgItem(IDC_STATIC_UNITCOUNT2)->ShowWindow(SW_SHOWNORMAL);
		GetDlgItem(IDC_STATIC_UNITCOUNT)->ShowWindow(SW_SHOWNORMAL);
	}
	else
	{
		GetDlgItem(IDC_STATIC_UNITCOUNT2)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_UNITCOUNT)->ShowWindow(SW_HIDE);
	}

	m_nSendTime = GetTickCount();

	CBitmap cb;
	cb.LoadBitmap(IDB_TCPOFF);

	int ix = m_SkinButton_TCP.GetBitmapWidth(cb);
	int iy = m_SkinButton_TCP.GetBitmapHeight(cb);

	m_SkinButton_TCP.Create(NULL, WS_BORDER | WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX | BS_PUSHLIKE, CRect(m_iDlgX-ix-7, 7, m_iDlgX-7, iy+7), this, ID_CHECK_TCP);
	m_SkinButton_232.Create(NULL, WS_BORDER | WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX | BS_PUSHLIKE, CRect(7, 7, ix+7, iy+7), this, ID_CHECK_232);

	SetButtonSkin(BUTTON_TCP, STATE_OFF);
	SetButtonSkin(BUTTON_232, STATE_OFF);

	SetDlgItemText(IDC_STATIC_QUEUE, "0");
	SetDlgItemText(IDC_STATIC_QUEUE232, "0");

	m_pQueue = NULL;
	m_pQueue = new CPacketQueue232(1);

	m_pRecvQueue = NULL;
	m_pRecvQueue = new CPacketQueue232(2);
	if(m_pRecvQueue->GetSize() > 0)
		m_iReadData232Num = m_pRecvQueue->GetSize();

	int i;
	for(i=0; i<MAX_UNITNUM; i++)
	{
		m_pExcelManager[i] = new CObjectManager();
		switch(i)
		{
		case UNIT_SHIP:
			m_pExcelManager[i]->Open(EXCEL_NAME, "Ship", false);
			m_pExcelManager[i]->SetUnitTypeList();
			m_pExcelManager[i]->SetKNCCSNameList();
			break;
		case UNIT_SUBMARINE:
			m_pExcelManager[i]->Open(EXCEL_NAME, "Submarine", false);
			m_pExcelManager[i]->SetUnitTypeList();
			m_pExcelManager[i]->SetKNCCSNameList();
			break;
		case UNIT_AIRCRAFT:
			m_pExcelManager[i]->Open(EXCEL_NAME, "Aircraft", false);
			m_pExcelManager[i]->SetUnitTypeList();
			m_pExcelManager[i]->SetKNCCSNameList();
			break;
		}

		m_pExcelManager[i]->Close();
	}

	PrintQueueInfo();

	m_ctlClearList.EnableWindow(FALSE);
}

void CKNCCSToCHDlg::OnLogon()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	LogonOK();
	m_SkinButton_TCP.SetCheck(BST_CHECKED);
	
	if(m_bMenuConnet)
	{
		m_SkinButton_232.SetCheck(BST_CHECKED);
		SendMessage(WM_COMMAND, MAKEWPARAM(ID_CHECK_232, BN_CLICKED));
	}
	SetButtonSkin(BUTTON_TCP, STATE_CONN);

	CMenu* pMenu = GetMenu();
	pMenu->EnableMenuItem(ID_APP_EXIT, MF_GRAYED);

	FileClose();
#ifdef B_LOG_WRITE
	FileOpen();
#else
	fpCHLog = NULL;
#endif

	m_bMenuConnet = FALSE;
}

void CKNCCSToCHDlg::PrintQueueInfo()
{
	CString srtTmp;
	if(m_pQueue)
	{
		srtTmp.Format("%d", m_pQueue->iCount);
		SetDlgItemText(IDC_STATIC_QUEUE, srtTmp);
	}
	if(m_pRecvQueue)
	{
		srtTmp.Format("%d", m_pRecvQueue->iCount);
		SetDlgItemText(IDC_STATIC_QUEUE232, srtTmp);
	}

	if(GetDlgItem(IDC_STATIC_UNITCOUNT)->IsWindowVisible())
	{
		srtTmp.Format("%d", m_UnitList.size());
		SetDlgItemText(IDC_STATIC_UNITCOUNT, srtTmp);
	}
	srtTmp.Format("%d", m_pQueue->m_iProgCount);
	SetDlgItemText(IDC_STATIC_PRO_QUEUE, srtTmp);
	srtTmp.Format("%d", m_pRecvQueue->m_iProgCount);
	SetDlgItemText(IDC_STATIC_PRO_QUEUE232, srtTmp);
}

void CKNCCSToCHDlg::FileOpen()
{
	char tmp[256];
    struct    tm tblock;
	__time64_t long_time;
	_time64(&long_time);

    _localtime64_s(&tblock, &long_time);
	sprintf_s(tmp, 256, ".\\log\\SendQueue_%04d%02d%02d.log", tblock.tm_year+1900, tblock.tm_mon+1, tblock.tm_mday);
	fpCHLog = CreateFile(tmp, FILE_APPEND_DATA, FILE_SHARE_READ, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
}

void CKNCCSToCHDlg::FileClose()
{
	if(fpCHLog)
	{
		CloseHandle(fpCHLog);
		fpCHLog = NULL;
	}
}

void CKNCCSToCHDlg::LogonOK()
{
	if(m_dwIP == 0 || m_nPort == 0)
	{
		AfxMessageBox("IP설정이 안되어 있습니다.\n설정 후 다시 로그인하세요", MB_ICONINFORMATION); 
		return;
	}

	CMenu* pMenu = GetMenu();
	
	pMenu->EnableMenuItem(IDM_LOGIN, MF_GRAYED);
	pMenu->EnableMenuItem(IDM_LOGOUT, MF_ENABLED);
}

BOOL CKNCCSToCHDlg::Logon232OK()
{
	if(m_Comm232 == NULL)
	{
		CString strTmp;
		strTmp.Format("\\\\.\\%s", m_strPortNo);
		m_Comm232 = new CNWGWarGameIO(strTmp, m_strBaudRate, m_strParity, m_strDataBit, m_strStopBit);
		if(m_Comm232)
		{
			m_Comm232->SetSubscriber(this);
			m_Comm232->SetQueue(m_pQueue, m_pRecvQueue);
			if(m_Comm232->Create(GetSafeHwnd()) != 0)	//통신포트를 열고 윈도우의 핸들을 넘긴다.
			{
				m_Comm232->m_pCWinThread232 = AfxBeginThread((AFX_THREADPROC)CommThread, (LPVOID)this);
				m_Comm232->m_pCWinThread_Recv = AfxBeginThread((AFX_THREADPROC)CommThreadRecv, (LPVOID)this);

				if(m_Comm232->m_pCWinThread232 == NULL || m_Comm232->m_pCWinThread_Recv == NULL)
				{
					SendMessage(WM_MYCLOSE, 0, (LPARAM)m_Comm232);
				}
				else
					m_Comm232->Clear();
			}
			else
			{
				delete m_Comm232; m_Comm232 = NULL;
				AfxMessageBox("232포트 열기 에러. 시리얼 상태를 재 확인해 주세요.", MB_ICONINFORMATION);
				return FALSE;
			}
		}
	}
	else
		m_Comm232->Clear();

	return TRUE;
}

void CKNCCSToCHDlg::Logout232()
{
	if(m_Comm232 && m_Comm232->m_bIsOpenned)	//컴포트가 존재하면
	{
		m_Comm232->m_iSendMessageProgTCP = 0;
		m_Comm232->m_bSendMessageProg = FALSE;
		m_Comm232->Close();
	}
}

// 인증 패킷
BOOL CKNCCSToCHDlg::Sendpck(void)
{
	return 0;
}

void CKNCCSToCHDlg::SendEofPck(void)
{
}

//   패킷보내기
void CKNCCSToCHDlg::sendPacket(char* cmdPacket) //(CPacket* cmdPacket)
{
}

BOOL CKNCCSToCHDlg::sendPacket(char* cmdPacket, int iLen)
{
	BOOL bReturn = FALSE;
	bReturn = STCPSendBuffer(cmdPacket, m_strIP, m_nPort);

	return bReturn;
}

void CKNCCSToCHDlg::sendPing232(void)
{
	char chTmp[10];

	strcpy_s(chTmp, 10, "CHA099991");
	m_Comm232->Send(chTmp, (int)strlen(chTmp));
}

void CKNCCSToCHDlg::sendConnetState(int bcs)
{
	if(m_Comm232 == NULL && bcs == 1) return;

	CString strParser, strReturn;
	int iLen;
	char cTime[16];
	struct    tm tblock;
	__time64_t long_time;
	_time64(&long_time);                /* Get time as long integer. */
	DWORD dwWritten;

	_localtime64_s(&tblock, &long_time);
	sprintf_s(cTime, 16, "%04d%02d%02d%02d%02d%02d",	tblock.tm_year + 1900, 
														tblock.tm_mon  + 1,
														tblock.tm_mday,
														tblock.tm_hour,
														tblock.tm_min,
														tblock.tm_sec);

	strParser.Format("%s/%s/%d//", M_CHA00005, M_CHA00005, bcs);
	strReturn.Format("INTRO// KMTF/EXER/1.0/CHKN0030/KNCCS/CHUNGHAE/%s// EDX/CUDM:C// BODY// %s CLOSE//", 
					cTime, strParser);

	CString strLog;
	strLog.Format("%02d:%02d:%02d %s\n", tblock.tm_hour, tblock.tm_min, tblock.tm_sec, strReturn); // 전송 로그 남기기
	if(fpCHLog && m_Check_Log)
		WriteFile(fpCHLog, strLog, strLog.GetLength(), &dwWritten, NULL);

	iLen = strReturn.GetLength();
	strReturn.Replace(' ', 0xA);
	sendPacket((LPSTR)(LPCTSTR)strReturn, iLen);

	if(bcs) m_Comm232->m_iSendMessageProgTCP = 2;
}

void CKNCCSToCHDlg::sendNullList(void)
{
	CString strReturn, strConv = "";
	char cTime[16];
	int iLen;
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
	strReturn.Format("INTRO// KMTF/EXER/1.0/CHKN0040/KNCCS/CHUNGHAE/%s// EDX/CUDM:C// BODY// LST00010/0/-// CLOSE//", cTime);
	iLen = strReturn.GetLength();
	strReturn.Replace(' ', 0xA);
	sendPacket((LPSTR)(LPCTSTR)strReturn, iLen);
}

//  Network 환경설정
BOOL CKNCCSToCHDlg::SettingNRunDistribute(BOOL bSw)
{
	m_pManager->SetSubscriber(this);
	if(bSw)
		m_pManager->SetNetworkConfig(m_dwIP, m_nPort);	
	else
		m_pManager->SetNetworkConfig(m_dwIP, m_nReNewPort);

	BOOL bRet = m_pManager->ExecuteManager();
	return bRet;
}

// 버전정보 읽어 오기.
CString CKNCCSToCHDlg::GetVersionInfo(HMODULE hLib, CString csEntry)
{
    CString csRet;
    
    if (hLib == NULL)
        hLib = AfxGetResourceHandle();
    
    HRSRC hVersion = FindResource( hLib, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION );
    if (hVersion != NULL)
    {
        HGLOBAL hGlobal = LoadResource( hLib, hVersion );
        if ( hGlobal != NULL)
        {
            LPVOID versionInfo = LockResource(hGlobal);
            if (versionInfo != NULL)
            {
                DWORD vLen,langD;
                BOOL retVal;
                
                LPVOID retbuf=NULL;
#ifdef _UNICODE
                static TCHAR fileEntry[256];
                wsprintf(fileEntry,_T("\\VarFileInfo\\Translation"));
#else
                static char fileEntry[256];
                sprintf_s(fileEntry, 256, _T("\\VarFileInfo\\Translation"));
#endif
                retVal = VerQueryValue(versionInfo,fileEntry,&retbuf,(UINT *)&vLen);
                if (retVal && vLen==4)
                {
                    memcpy(&langD,retbuf,4);
#ifdef _UNICODE
                    wsprintf(fileEntry, _T("\\StringFileInfo\\%02X%02X%02X%02X\\%s"),
                        (langD & 0xff00)>>8,langD & 0xff,(langD & 0xff000000)>>24,
                        (langD & 0xff0000)>>16, csEntry);
#else
                    sprintf_s(fileEntry, 256, _T("\\StringFileInfo\\%02X%02X%02X%02X\\%s"),
                        (langD & 0xff00)>>8,langD & 0xff,(langD & 0xff000000)>>24,
                        (langD & 0xff0000)>>16, csEntry);
#endif
                }
                else
#ifdef _UNICODE
                    wsprintf(fileEntry, L"\\StringFileInfo\\%04X04B0\\%s", GetUserDefaultLangID(), csEntry);
#else
                sprintf_s(fileEntry, 256, "\\StringFileInfo\\%04X04B0\\%s", GetUserDefaultLangID(), (LPCTSTR)csEntry);
#endif
                
                if (VerQueryValue(versionInfo,fileEntry,&retbuf,(UINT *)&vLen))
#ifdef _UNICODE
                    csRet = (TCHAR*)retbuf;
#else
                csRet = (char*)retbuf;
#endif
            }
        }
        
        UnlockResource( hGlobal );
        FreeResource( hGlobal );
    }
    
    return csRet;
}

CString CKNCCSToCHDlg::FormatVersion(CString cs)
{
    CString csRet;
    if (!cs.IsEmpty())
    {
        cs.TrimRight();
        int iPos = cs.Find(',');
        if (iPos == -1)
            return "";
        cs.TrimLeft();
        cs.TrimRight();
        csRet.Format("%s.", cs.Left(iPos));
        
        while (1)
        {
            cs = cs.Mid(iPos + 1);
            cs.TrimLeft();
            iPos = cs.Find(',');
            if (iPos == -1)
            {
                csRet +=cs;
                break;
            }
            csRet += cs.Left(iPos);
        }
    }
    
    return csRet;
}

void CKNCCSToCHDlg::OnLogout()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CMenu* pMenu = GetMenu();

	pMenu->EnableMenuItem(IDM_LOGIN, MF_ENABLED);
	pMenu->EnableMenuItem(IDM_LOGOUT, MF_GRAYED);
	pMenu->EnableMenuItem(ID_APP_EXIT, MF_ENABLED);

	Logout232();

	m_SkinButton_TCP.SetCheck(BST_UNCHECKED);
	m_SkinButton_232.SetCheck(BST_UNCHECKED);

	SetButtonSkin(BUTTON_TCP, STATE_OFF);
	SetButtonSkin(BUTTON_232, STATE_OFF);

	FileClose();

	m_ctlClearList.EnableWindow(FALSE);
}

void CKNCCSToCHDlg::OnExitPro()
{
	int i;

	for(i=0; i<3; i++)
	{
		sendConnetState(0);
		Sleep(100);
		sendNullList();
		Sleep(100);
	}

	DestroyWindow();
}

void CKNCCSToCHDlg::SetButtonSkin(int iKind, int iState)
{
	switch(iKind)
	{
	case BUTTON_TCP: // TCP
		switch(iState)
		{
		case STATE_OFF: // 오프 라인
			m_SkinButton_TCP.SetSkin(IDB_TCPOFF, IDB_TCPOFF);
			m_SkinButton_TCP.SetToolTipText("로그인이 필요합니다.");
			break;
		case STATE_CONN: // 연결중
			m_SkinButton_TCP.SetSkin(IDB_TCPOFF, IDB_TCPCON);
			m_SkinButton_TCP.SetToolTipText("연결중...");
			break;
		case STATE_ON: // 온라인
			m_SkinButton_TCP.SetSkin(IDB_TCPOFF, IDB_TCPON);
			m_SkinButton_TCP.SetToolTipText("온라인");
			break;
		}
		break;
	case BUTTON_232: // 232
		switch(iState)
		{
		case STATE_OFF: // 오프 라인
			m_SkinButton_232.SetSkin(IDB_232OFF, IDB_232OFF);
			m_SkinButton_232.SetToolTipText("로그인이 필요합니다.");
			break;
		case STATE_CONN: // 연결중
			m_SkinButton_232.SetSkin(IDB_232OFF, IDB_232CON);
			m_SkinButton_232.SetToolTipText("연결중...");
			break;
		case STATE_ON: // 온라인
			m_SkinButton_232.SetSkin(IDB_232OFF, IDB_232ON);
			m_SkinButton_232.SetToolTipText("온라인");
			break;
		}
		break;
	}
}

// 군수 데이터를 보내야 하면 군수 데이터를 보낸다.
void CKNCCSToCHDlg::SendResult(int iy, int im, int id, int is, int ib)
{
	if(!m_iListCount) return;

	m_nResultCount++;

	int iListCount = m_iListCount;
	if(iListCount)
	{
		int i=0, ii = 0;
		CString strReturn, strConv;
		char cTime[16];
		struct    tm tblock;
		__time64_t long_time;
		_time64(&long_time);                /* Get time as long integer. */
		DWORD dwWritten;

		_localtime64_s(&tblock, &long_time);
		sprintf_s(cTime, 16, "%04d%02d%02d%02d%02d%02d",	tblock.tm_year + 1900, 
															tblock.tm_mon  + 1,
															tblock.tm_mday,
															tblock.tm_hour,
															tblock.tm_min,
															tblock.tm_sec);
		char *cTmp;
		std::map <int, stUnitList*>::iterator itr;
#ifdef B_LIST_SEND
		CSingleLock lockObj((CSyncObject*)m_Comm232->m_pEvent, FALSE);
		if(lockObj.IsLocked() == FALSE)
		{
			lockObj.Lock();

			for(itr = m_UnitList.begin(); itr != m_UnitList.end(); itr++)
			{
				i++;
				stUnitList* object = itr->second;

				if(object->iView)
				{
					strConv.AppendFormat("%d", object->iiD);
					if(i>1) strConv.Append(" ");
					ii++;
				}
			}
			strConv.Append("//");

			lockObj.Unlock();

			strReturn.Format("INTRO//!KMTF/EXER/1.0/CHKN0040/KNCCS/CHUNGHAE/%s//!EDX/CUDM:C//!BODY//!LST00010/%d/%s!CLOSE//", 
							cTime, ii, strConv);
			cTmp = new char[strReturn.GetLength()+1]; cTmp[strReturn.GetLength()] = '\0';
			memcpy(cTmp, strReturn, strReturn.GetLength());
			strReturn.Replace('!', 0xA);

			if(sendPacket((LPSTR)(LPCSTR)strReturn, strReturn.GetLength()))
			{
				CString strLog;
				strLog.Format("%02d:%02d:%02d %s\n", tblock.tm_hour, tblock.tm_min, tblock.tm_sec, cTmp); // 전송 로그 남기기
				if(fpCHLog && m_Check_Log)
					WriteFile(fpCHLog, strLog, strLog.GetLength(), &dwWritten, NULL);
			}
			delete [] cTmp;
		}
#endif
	}

	if(m_nResultCount >= 5)
	{
		int i=0, iCountAdd = 0;
		CString strConv, strConvTmp;
		char cTime[16];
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
		m_nResultCount = 0;
		// 5분에 한번씩 군수 리스트 만들기 - 직접보내면 부하때문에 리스트에 삽입
		int j, k; //, iAdd[5];
		std::map <int, stUnitList*>::iterator itr;

		CSingleLock lockObj((CSyncObject*)m_Comm232->m_pEvent, FALSE);
		lockObj.Lock();

		for(itr = m_UnitList.begin(); itr != m_UnitList.end(); itr++)
		{
			stUnitList* object = itr->second;

			if(object->iView!=0 && object->dwRecvTime!=0 && object->strPacket.GetLength()>0 && GetTickCount()-object->dwRecvTime>360000)
			{
				object->dwRecvTime = GetTickCount();
				m_Comm232->InputQueue((LPSTR)(LPCSTR)object->strPacket, object->strPacket.GetLength());
			}
		}

		// 무기현황
		std::string stdStrConv;
		int l, iCount = 0;

		_time64(&long_time);                /* Get time as long integer. */
		_localtime64_s(&tblock, &long_time);

		strConv.Format("CHCSS01/CHKN0070/%02d%02d%02d%02d%02d/CHUNGHAE/#/PLAT_ID^CODE^CONFIRMATION^TOTAL^SUPPLY_DEMAND^SUPPLY^HOLDING/V^V^N^N^N^N^N/%04d%02d%02d%02d%02d// ", 
			tblock.tm_mon+1, tblock.tm_mday, tblock.tm_hour, tblock.tm_min, tblock.tm_sec+iCountAdd++, iy, im, id, is, ib);
		strConvTmp.Format("%s", strConv);
		l = 0;
		iCount = 0;
		stdStrConv = strConv;
		for(itr = m_UnitList.begin(); itr != m_UnitList.end(); itr++)
		{
			stUnitList* object = itr->second;

			if(iCount > 100)
			{
				iCount = 0;
				l = 0;

				if((int)stdStrConv.length() > strConvTmp.GetLength()+20)
					m_Comm232->InputQueue((LPSTR)stdStrConv.c_str(), stdStrConv.length());
				stdStrConv.clear();

				_time64(&long_time);                /* Get time as long integer. */
				_localtime64_s(&tblock, &long_time);

				strConv.Format("CHCSS01/CHKN0070/%02d%02d%02d%02d%02d/CHUNGHAE/#/PLAT_ID^CODE^CONFIRMATION^TOTAL^SUPPLY_DEMAND^SUPPLY^HOLDING/V^V^N^N^N^N^N/%04d%02d%02d%02d%02d// ", 
					tblock.tm_mon+1, tblock.tm_mday, tblock.tm_hour, tblock.tm_min, tblock.tm_sec+iCountAdd++, iy, im, id, is, ib);
				stdStrConv = strConv;
				strConvTmp.Format("%s", strConv);
			}
			iCount++;

			if(object->iSide == 1)
			{
				std::map <int, stAmmuniList*>::iterator itr2;
				CString strTmp;

				j = 0; // 현재 군수에 탄만 설정이 되어 있어서 탄만 보냄
				for(j=0; j<19; j++)
				{
					strTmp = "";
					for(itr2 = object->m_AmmuniList[j].begin(); itr2 != object->m_AmmuniList[j].end(); itr2++)
					{
						stAmmuniList* object2 = itr2->second;
						strTmp.Format("%s^%02d%s^", object->chName, j+1, object2->chAmmunition);
						for(k=1; k<5; k++)
						{
							strTmp.AppendFormat("%d^", object2->iAmmunition[k-1]);
						}
						strTmp.AppendFormat("%d// ", object2->iAmmunition[k-1]);
						l++;
						strConv.Format("RMS0020/%d/I/#/%s", l, strTmp);
						stdStrConv.append(strConv);
					}
				}
			}
		}
		if((int)stdStrConv.length() > strConvTmp.GetLength()+20)
		{
			m_Comm232->InputQueue((LPSTR)stdStrConv.c_str(), stdStrConv.length());
		}
		stdStrConv.clear();

		// 유류현황
		_time64(&long_time);                /* Get time as long integer. */
		_localtime64_s(&tblock, &long_time);

		strConv.Format("CHCSS01/CHKN0080/%02d%02d%02d%02d%02d/CHUNGHAE/#/PLAT_ID^CODE^CONFIRMATION^TOTAL^SUPPLY_DEMAND^SUPPLY^HOLDING/V^V^N^N^N^N^N/%04d%02d%02d%02d%02d// ", 
			tblock.tm_mon+1, tblock.tm_mday, tblock.tm_hour, tblock.tm_min, tblock.tm_sec+iCountAdd++, iy, im, id, is, ib);
		strConvTmp.Format("%s", strConv);
		l = 0;
		iCount = 0;
		stdStrConv = strConv;
		for(itr = m_UnitList.begin(); itr != m_UnitList.end(); itr++)
		{
			if(iCount > 100)
			{
				iCount = 0;
				l = 0;

				if((int)stdStrConv.length() > strConvTmp.GetLength()+20)
					m_Comm232->InputQueue((LPSTR)stdStrConv.c_str(), stdStrConv.length());
				stdStrConv.clear();

				_time64(&long_time);                /* Get time as long integer. */
				_localtime64_s(&tblock, &long_time);

				strConv.Format("CHCSS01/CHKN0080/%02d%02d%02d%02d%02d/CHUNGHAE/#/PLAT_ID^CODE^CONFIRMATION^TOTAL^SUPPLY_DEMAND^SUPPLY^HOLDING/V^V^N^N^N^N^N/%04d%02d%02d%02d%02d// ", 
					tblock.tm_mon+1, tblock.tm_mday, tblock.tm_hour, tblock.tm_min, tblock.tm_sec+iCountAdd++, iy, im, id, is, ib);
				stdStrConv = strConv;
				strConvTmp.Format("%s", strConv);
			}
			iCount++;

			stUnitList* object = itr->second;

			if(object->iSide == 1)
			{
				int m;
				CString strTmp;
				for(j=0; j<4; j++)
				{
					m = 0;
					for(k=0; k<5; k++)
						m += object->iOil[j][k];

					if(m > 0)
					{
						if(j < 3)
						{
							strTmp.Format("%s^%d^", object->chName, j+1);
							for(k=0; k<4; k++)
							{
								if(object->iOil[j][k] > -1)
									strTmp.AppendFormat("%d^", (int)((float)object->iOil[j][k]/200.0+0.5)); // KNCCS에서는 단위가 드럼이다.
							}
							if(object->iOil[j][k] > -1)
								strTmp.AppendFormat("%d// ", (int)((float)object->iOil[j][k]/200.0+0.5)); // KNCCS에서는 단위가 드럼이다.
						}
						else
						{
							strTmp.Format("%s^B^", object->chName); // 베터리
							for(k=0; k<4; k++)
							{
								if(object->iOil[j][k] > -1)
									strTmp.AppendFormat("%d^", object->iOil[j][k]);
							}
							if(object->iOil[j][k] > -1)
								strTmp.AppendFormat("%d// ", object->iOil[j][k]);
						}
						l++;
						strConv.Format("RMS0020/%d/I/#/%s", l, strTmp);
						stdStrConv.append(strConv);
					}
				}
			}
		}
		if((int)stdStrConv.length() > strConvTmp.GetLength()+20)
		{
			m_Comm232->InputQueue((LPSTR)stdStrConv.c_str(), stdStrConv.length());
		}
		stdStrConv.clear();

		// 인원현황
		_time64(&long_time);                /* Get time as long integer. */
		_localtime64_s(&tblock, &long_time);

		strConv.Format("CHCSS01/CHKN0090/%02d%02d%02d%02d%02d/CHUNGHAE/#/PLAT_ID^CODE^CAPACITY^PRESENT^WOUND^DEATH^MISSING^TAKE_IN^RECRUITMENT^PRISONER/V^V^N^N^N^N^N^N^N^N/%04d%02d%02d%02d%02d// ", 
			tblock.tm_mon+1, tblock.tm_mday, tblock.tm_hour, tblock.tm_min, tblock.tm_sec+iCountAdd++, iy, im, id, is, ib);
		strConvTmp.Format("%s", strConv);
		l = 0;
		iCount = 0;
		stdStrConv = strConv;
		for(itr = m_UnitList.begin(); itr != m_UnitList.end(); itr++)
		{
			if(iCount > 100)
			{
				iCount = 0;
				l = 0;

				if((int)stdStrConv.length() > strConvTmp.GetLength()+20)
					m_Comm232->InputQueue((LPSTR)stdStrConv.c_str(), stdStrConv.length());
				stdStrConv.clear();

				_time64(&long_time);                /* Get time as long integer. */
				_localtime64_s(&tblock, &long_time);

				strConv.Format("CHCSS01/CHKN0090/%02d%02d%02d%02d%02d/CHUNGHAE/#/PLAT_ID^CODE^CAPACITY^PRESENT^WOUND^DEATH^MISSING^TAKE_IN^RECRUITMENT^PRISONER/V^V^N^N^N^N^N^N^N^N/%04d%02d%02d%02d%02d// ", 
					tblock.tm_mon+1, tblock.tm_mday, tblock.tm_hour, tblock.tm_min, tblock.tm_sec+iCountAdd++, iy, im, id, is, ib);
				stdStrConv = strConv;
				strConvTmp.Format("%s", strConv);
			}
			iCount++;

			stUnitList* object = itr->second;

			if(object->iSide == 1)
			{
				CString strTmp;
				
				for(j=0; j<4; j++)
				{
					strTmp.Format("%s^%d^%d^%d^", object->chName, j+1, object->iCrewmanTot[j][0], object->iCrewmanTot[j][1]);

					int iOdd[] = {1,0,2,3,7,8};
					for(i = 0; i<5; i++)
					{
						k = iOdd[i];
						strTmp.AppendFormat("%d^", object->iCrewman[j][k]);
					}
					k = iOdd[i];
					strTmp.AppendFormat("%d// ", object->iCrewman[j][k]);
					l++;
					strConv.Format("RMS0020/%d/I/#/%s", l, strTmp);
					stdStrConv.append(strConv);
				}
			}
		}
		if((int)stdStrConv.length() > strConvTmp.GetLength()+20)
		{
			m_Comm232->InputQueue((LPSTR)stdStrConv.c_str(), stdStrConv.length());
		}
		stdStrConv.clear();

		lockObj.Unlock();
	}
}

void CKNCCSToCHDlg::OnTimer(UINT_PTR nIDEvent)
{
	if(m_SkinButton_TCP.GetCheck())
	{
		if(m_Comm232 && m_Comm232->m_iSendMessageProgTCP!=0 && (GetTickCount() - m_dwRecvTime < 360000))
			sendConnetState(1);
		else
			sendConnetState(0);
	}

	CDialog::OnTimer(nIDEvent);
}

void CKNCCSToCHDlg::OnBnClickedButton1()
{
	// TODO: Add your control notification handler code here
	sendNullList();
}
