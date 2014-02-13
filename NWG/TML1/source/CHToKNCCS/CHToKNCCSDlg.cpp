// CHToKNCCSDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "CHToKNCCS.h"
#include "CHToKNCCSDlg.h"
#include ".\chtoknccsdlg.h"
#include ".\ch232data.h"

#include ".\..\CHWarComm\CtmDistributeManager.h"
#include ".\..\CHWarComm\NAVI_IOCPClient.h"
#include ".\..\CHWarComm\CnmPacketQueue.h"
#include ".\..\CHWarGamePacket\Order.h"
#include ".\..\KNCCSParserTool\knccsparsertool.h"
#include ".\..\KNCCSParserTool\CKNCCSMoveParser.h"
#include ".\..\KNCCSParserTool\CKNCCSSearchParser.h"
#include ".\..\KNCCSParserTool\CKNCCSCombatParser.h"
#include ".\..\KNCCSParserTool\CKNCCSControlParser.h"
#include ".\..\KNCCSParserTool\CKNCCSMunitionParser.h"
#include ".\..\KNCCSParserTool\CKNCCSoperationsParser.h"

#include "OneSocket.h"

#include "CtmLogInDlg.h"		// 로그인
#include "CNetworkDlg.h"		// 네트워크 환경
#include "FillterDlg.h"			// 데이터 필터링 설정

const CString APP_SECTION  = "CHToKNCCSTool";

const CString APP_SERVER = "SERVER";
const CString APP_PORT = "PORT";
const CString APP_RENEWPORT = "RENEWPORT";
const CString APP_PORTNO = "PORTNO";
const CString APP_BAUDRATE = "BAUDRATE";
const CString APP_PARITY = "PARITY";
const CString APP_DATABIT = "DATABIT";
const CString APP_STOPBIT = "STOPBIT";
const CString APP_ROUTER = "ROUTER";
const CString APP_LOGFILE = "LOGFILE";

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CCHToKNCCSDlg 대화 상자
CCHToKNCCSDlg::CCHToKNCCSDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCHToKNCCSDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

CCHToKNCCSDlg::~CCHToKNCCSDlg()
{
	FileClose();

	if(m_Comm232) delete m_Comm232;

	ClearEnvironList();

	if(m_pQueue)
	{
		m_pQueue->ClearQueue(); // 미전송 데이터 저장

		delete m_pQueue;
		m_pQueue = NULL;
	}
	if(m_pRecvQueue)
	{
		delete m_pRecvQueue;
		m_pRecvQueue = NULL;
	}

	deleteSocket();
	if(m_pParserTool) delete m_pParserTool;

	delete pCH232_1001;
	delete pCH232_0005;
	delete pCH232_0999;

#ifdef TEST_SEND_DATA
	int ii;
	for(ii=0; ii<126; ii++)
		if(m_pTestPP[ii])
			delete [] m_pTestPP[ii];
#endif
}

void CCHToKNCCSDlg::ClearEnvironList()
{
	if(m_iEnvironCount == 0) return;

	std::map <int, stEnvironList*>::iterator itr = m_EnvironList.begin();
	for(; itr != m_EnvironList.end(); )
	{
		stEnvironList* object = itr->second;

		m_EnvironList.erase(itr++);

		delete object;
	}
	m_EnvironList.clear();

	m_iEnvironCount = 0;
}

void CCHToKNCCSDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BUTTON1, m_ctlClearList);
}

BEGIN_MESSAGE_MAP(CCHToKNCCSDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP

	ON_MESSAGE(WM_SOCKET_ACCEPT, OnPeSocketAccept)
	ON_MESSAGE(WM_SOCKET_CONNECT,OnPeSocketConnect)
	ON_MESSAGE(WM_SOCKET_RECEIVE,OnPeSocketReceive)
	ON_MESSAGE(WM_SOCKET_CLOSE,  OnPeSocketClose)

	ON_MESSAGE(ID_COMMUNICATE, OnCommunicate)
	ON_MESSAGE(ID_COMMUNICATE232, OnCommunicate232)
	ON_MESSAGE(WM_MYRECEIVE, OnReceive232)
	ON_MESSAGE(WM_MYCLOSE, OnThreadClosed)
	ON_MESSAGE(WM_MYQUEUEPROG, OnQueueProg)
	ON_COMMAND(IDM_LOGIN, OnLogin)
	ON_COMMAND(IDM_PROGSETUP, OnProgsetup)
	ON_BN_CLICKED(ID_CHECK_TCP, OnBnClickedCheck1)
	ON_BN_CLICKED(ID_CHECK_232, OnBnClickedCheck2)
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_COMMAND(IDM_LOGOUT, OnLogout)
	ON_COMMAND(IDM_FILLTER, OnFillter)
	ON_BN_CLICKED(IDC_BUTTON1, OnBnClickedButton1)
	ON_BN_CLICKED(IDC_BUTTON2, OnBnClickedButton2)
END_MESSAGE_MAP()


// CCHToKNCCSDlg 메시지 처리기
BOOL CCHToKNCCSDlg::OnInitDialog()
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

	m_bLogin = FALSE;
	m_nResultCount = 0;
	m_nOrderCount = 0;

	m_nDelayStatus = 0;
    m_nRunStatus = 0;
	m_nInit = 0;

	m_nSide	= 0;
	m_nType	= 0;

	m_iTestCount = 0;
	m_nSendTime = 0;
	m_iSend232Count = 0;
	m_CurrentTime = 0;
	m_GameSpeed = 0.0;

	m_bMenuConnet = FALSE;

	fpCHLog = NULL;
	m_pManager = NULL;
	m_pOneSocket = NULL;
	m_Comm232 = NULL;

	pCH232_1001 = NULL;
	pCH232_0005 = NULL;
	pCH232_0999 = NULL;

	//initialize socket
	InitSocket();
	//initialize value
	InitValues();

#ifdef TEST_SEND_DATA

#define ID_TIMER			ID_CUSTOM+10

	FILE *fp = NULL;
	fp = fopen(".\\testp.dat", "rt");

	int ii=0;
	for(ii=0; ii<126; ii++)
		m_pTestPP[ii] = NULL;

	if(fp)
	{
		ii=0;
		char ctmp[10240];
		while(1)
		{
			if(fgets(ctmp, 10239, fp) == NULL)
				break;
			if(strlen(ctmp) > 5)
			{
				m_pTestPP[ii] = new char[strlen(ctmp)];
				memset(m_pTestPP[ii], 0, strlen(ctmp));
				memcpy(m_pTestPP[ii++], ctmp+1, (int)strlen(ctmp)-1);
			}
		}
		fclose(fp);

		CWnd *tt = GetDlgItem(IDC_BUTTON2);
		tt->ShowWindow(TRUE);
		tt->EnableWindow(TRUE);

		m_uTimer = (UINT)SetTimer(ID_TIMER, 3000, NULL); // AfxSetAllocStop(2367);
		m_bSendTest = FALSE;
	}
#endif

	return TRUE;  // 컨트롤에 대한 포커스를 설정하지 않을 경우 TRUE를 반환합니다.
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면 
// 아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
// 프레임워크에서 이 작업을 자동으로 수행합니다.
void CCHToKNCCSDlg::OnPaint() 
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
HCURSOR CCHToKNCCSDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CCHToKNCCSDlg::OnLogin()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	m_bMenuConnet = TRUE;
	m_SkinButton_TCP.SetCheck(BST_CHECKED);
	SendMessage(WM_COMMAND, MAKEWPARAM(ID_CHECK_TCP, BN_CLICKED));
}

void CCHToKNCCSDlg::OnProgsetup()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	OnProg();
}

LRESULT CCHToKNCCSDlg::OnThreadClosed(WPARAM length, LPARAM lpara)
{
	//overlapped i/o 핸들을 닫는다.
	m_Comm232->HandleClose();
	delete m_Comm232;
	m_Comm232 = NULL;

	return 0;
}

LRESULT	CCHToKNCCSDlg::OnQueueProg(WPARAM length, LPARAM lpara)
{
	if(!m_pRecvQueue->IsEmpty() && m_Comm232 && !m_Comm232->GetSendMessage())
	{
		char *OderNum;
		int	iOderNum = 0;
		int iErrorCount = m_Comm232->GetErrorCount();
		char *cTmp = m_pRecvQueue->Pop();
		DWORD dwWritten;

#ifdef _ADDSENDMODE
		int i;
#endif
		if(strlen(cTmp) >= 8) // Recv 데이터 최소 길이
		{
			OderNum = new char[strlen(cTmp)];
			memcpy(OderNum, cTmp+3, 5); OderNum[5] = '\0';
			iOderNum = atoi(OderNum);

			if(iOderNum != PING) // 핑 메세지가 아니면
			{
				if(cTmp[8] == SEND_DONE) // 정상 처리
				{
					m_Comm232->m_bSendMessage = TRUE;
					iErrorCount = 0;
					m_Comm232->m_iErrorCount = iErrorCount;
#ifdef _ADDSENDMODE
					for(i=0; i<m_iSend232Count; i++)
					{
#endif
						char *cTmp2 = m_pQueue->Pop();

						CString strLog;
						struct    tm *tblock;
						__time64_t long_time;
						_time64(&long_time);
						tblock = _localtime64(&long_time);

	////////////////////////////////////////////// EDX 테스트 소스 /////////////////////////////////////////////////////////////////////////////
						char cht[6];
						memcpy(cht, cTmp2+3, 5); cht[5] = 0;
						if(atoi(cht) == 1)
						{
							char *ccTmp = new char[(int)strlen(cTmp2)+10];
							memset(ccTmp, 0, (int)strlen(cTmp2)+10);
							memcpy(ccTmp, cTmp2, (int)strlen(cTmp2)-2);
							sprintf(ccTmp, "%s/0001//", ccTmp);
							strLog.Format("%02d:%02d:%02d %s\r\n", tblock->tm_hour, tblock->tm_min, tblock->tm_sec, ccTmp); // 전송 로그 남기기
							delete [] ccTmp;
						}
						else
							strLog.Format("%02d:%02d:%02d %s\r\n", tblock->tm_hour, tblock->tm_min, tblock->tm_sec, cTmp2); // 전송 로그 남기기
	////////////////////////////////////////////// EDX 테스트 소스 끝 /////////////////////////////////////////////////////////////////////////*/
						if(m_Comm232 && m_Comm232->hfile && m_Check_Log)
							WriteFile(m_Comm232->hfile, strLog, strLog.GetLength(), &dwWritten, NULL);

						delete [] cTmp2;
#ifdef _ADDSENDMODE
					}
					m_iSend232Count = 0;
#endif
#ifdef B_TEST_LOG
					if(m_pQueue->GetSize() == 0 && m_iTestCount)
					{
						CString ttt;
						m_nSendTime = GetTickCount();
						ttt.Format("Time = %d", GetTickCount() - m_iTestCount);
						m_iTestCount = 0;
						AfxMessageBox(ttt);
					}
#endif
				}
				else if(cTmp[8] == SEND_ERROR) // 오류
				{
					m_Comm232->m_bSendMessage = TRUE;
					iErrorCount++;
					m_Comm232->m_iErrorCount = iErrorCount;
					if(iErrorCount >= MAX_ERROR_COUNT)
					{
						AfxMessageBox("시리얼 케이블 상태가 좋지 않습니다. \n확인 후 다시 연결 해주세요.", MB_ICONINFORMATION);
						Logout232();
					}
#ifdef _ADDSENDMODE
					m_iSend232Count = 0;
#endif
				}
				else if(cTmp[8] == SEND_RESEND) // 재전송
				{
					m_Comm232->m_bSendMessage = TRUE;
					iErrorCount = 0;
					m_Comm232->m_iErrorCount = iErrorCount;
#ifdef _ADDSENDMODE
					m_iSend232Count = 0;
#endif
				}
			}
			else
			{
				m_Comm232->m_bSendMessage = TRUE;
			}

			delete [] OderNum;
		}

		delete [] cTmp;
	}
	else if(!m_pRecvQueue->IsEmpty() && m_Comm232)
	{
		char *OderNum;
		int	iOderNum = 0;
		int iErrorCount = m_Comm232->GetErrorCount();
		char *cTmp = m_pRecvQueue->GetFront();

		if(strlen(cTmp) >= 8) // Recv 데이터 최소 길이
		{
			OderNum = new char[strlen(cTmp)];
			memcpy(OderNum, cTmp+3, 5); OderNum[5] = '\0';
			iOderNum = atoi(OderNum);
			if(iOderNum == 5 && cTmp[8] == '9')
			{
				m_pRecvQueue->Pop();
				delete [] cTmp;

				OnBnClickedButton1();
			}
		}
	}

#ifdef _ADDSENDMODE
	if(m_pQueue->GetSize()!=0 && (m_pQueue->GetSize() > 9 || GetTickCount()-m_nSendTime > 500) && m_Comm232 && m_Comm232->GetSendMessage())
	{
		char *cTmp = NULL, *pData = NULL;
		int i, iAdd=0, iAdd2;

		m_Comm232->m_bSendMessage = FALSE;
		m_nSendTime = GetTickCount();
#ifdef B_TEST_LOG
		if(m_iTestCount == 0)
			m_iTestCount = m_nSendTime;
#endif
		if(m_pQueue->GetSize() > 9)	
			m_iSend232Count = 10;
		else						
			m_iSend232Count = m_pQueue->GetSize();

		iAdd2 = 0;
		for(i=0; i<m_iSend232Count; i++)
		{
			iAdd2 += (int)strlen(m_pQueue->m_packetQueue.c[i]);
			if(iAdd2 > 2048)
			{
				m_iSend232Count = i+1;
				break;
			}
		}
		cTmp = new char[iAdd2+sizeof(int)*11+100];

		iAdd = sizeof(int);
		memcpy(cTmp, &m_iSend232Count, iAdd);
		for(i=0; i<m_iSend232Count; i++)
		{
			iAdd2 = (int)strlen(m_pQueue->m_packetQueue.c[i]);
			memcpy(cTmp+iAdd, m_pQueue->m_packetQueue.c[i], iAdd2);
////////////////////////////////////////////// EDX 테스트 소스 /////////////////////////////////////////////////////////////////////////////
			char cht[6];
			memcpy(cht, cTmp+iAdd+3, 5); cht[5] = 0;
			if(atoi(cht) == 1)
			{
				char *ccTmp = new char[iAdd2+10];
				memset(ccTmp, 0, iAdd2+10);
				memcpy(ccTmp, cTmp+iAdd, iAdd2-2);
				sprintf(ccTmp, "%s/0001//", ccTmp);
				iAdd2 = (int)strlen(ccTmp);
				memcpy(cTmp+iAdd, &iAdd2, sizeof(int)); iAdd+=sizeof(int);
				memcpy(cTmp+iAdd, ccTmp, iAdd2);
				delete [] ccTmp;
			}
			else
			{
				memcpy(cTmp+iAdd, &iAdd2, sizeof(int)); iAdd+=sizeof(int);
				memcpy(cTmp+iAdd, m_pQueue->m_packetQueue.c[i], iAdd2);
////////////////////////////////////////////// EDX 테스트 소스 끝 /////////////////////////////////////////////////////////////////////////*/
			}
			iAdd += iAdd2;
		}
		m_Comm232->Send(cTmp, iAdd);

		delete [] cTmp;
	}
#else
	if(m_pQueue->GetSize()!=0 && m_Comm232 && m_Comm232->GetSendMessage()) // Send 큐가 있고 전에 Send한 데이터의 응답이 왔을때
	{
		m_Comm232->m_bSendMessage = FALSE;
#ifdef B_TEST_LOG
		m_nSendTime = GetTickCount();
		if(m_iTestCount == 0)
			m_iTestCount = m_nSendTime;
#endif
		char *cTmp = NULL;

		cTmp = m_pQueue->GetFront();
		
////////////////////////////////////////////// EDX 테스트 소스 /////////////////////////////////////////////////////////////////////////////
		char cht[6];
		memcpy(cht, cTmp+3, 5); cht[5] = 0;
		if(atoi(cht) == 1)
		{
			char *ccTmp = new char[(int)strlen(cTmp)+10];
			memset(ccTmp, 0, (int)strlen(cTmp)+10);
			memcpy(ccTmp, cTmp, (int)strlen(cTmp)-2);
			sprintf(ccTmp, "%s/0001//", ccTmp);
			m_Comm232->Send(ccTmp, (int)strlen(ccTmp));
			delete [] ccTmp;
		}
		else
			m_Comm232->Send(cTmp, (int)strlen(cTmp));
////////////////////////////////////////////// EDX 테스트 소스 끝 /////////////////////////////////////////////////////////////////////////*/
	}
#endif

	PrintQueueInfo();
	return 0;
}

void CCHToKNCCSDlg::Send232(int ilen)
{
	if(m_Comm232)
	{
		m_Comm232->Send(m_pQueue->GetFront(), ilen);
	}
}

LRESULT CCHToKNCCSDlg::OnReceive232(WPARAM length, LPARAM lpara)
{
	if(m_Comm232)
	{
		if(length > 7)
		{
			m_Comm232->ReceiveQueue((int)length, true);
			m_Comm232->m_iRecvDataLen = 0;
		}
	}

	return 0;
}
// leesg CHT 에서 메세지 보내면 이쪽으로 들어옴
LRESULT CCHToKNCCSDlg::OnCommunicate(WPARAM wParam, LPARAM lParam)
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	char *pData = (char*)lParam;
	CString strLog;

	if(strlen(pData) <= 3) return FALSE;

	if(!IsFillterOrder(pData))
	{
#ifdef DEF_CAsyncSocket
		if(m_Check_Router == FALSE)
			delete[] pData;
#else
		delete[] pData;
#endif
		return FALSE;
	}

	struct    tm *tblock;
	__time64_t long_time;
	_time64(&long_time);
	DWORD dwWritten;

	tblock = _localtime64(&long_time);

	strLog.Format("%02d:%02d:%02d %s\r\n", tblock->tm_hour, tblock->tm_min, tblock->tm_sec, pData);

	CPacket recvPack;
	recvPack.parsePacket(pData);

#ifdef DEF_CAsyncSocket
	if(m_Check_Router == FALSE)
		delete[] pData;
#else
	delete[] pData;
#endif

	switch(recvPack.getOrder())
	{
	case '2': // 모의엔진 처리결과(GT) 관련 코드 //
		if(recvPack.getOrderCode() != COrder::GT_ETA_CPA)
		{
			if(m_pParserTool->OnReceiveCommunicateMessage(&recvPack))
			{
				if(fpCHLog && m_Check_Log)
					WriteFile(fpCHLog, strLog, strLog.GetLength(), &dwWritten, NULL);
			}
			if(recvPack.getOrderCode() == COrder::GT_BROADCAST_RESULT || recvPack.getOrderCode() == COrder::GT_REMOVE_BROADCAST)
				WriteFile(fpCHLog, strLog, strLog.GetLength(), &dwWritten, NULL);
		}
		break;
	case '3': // 모의엔진 요약 보고서(RPT_???) 관련 코드 //
	case '4': // 모의엔진 오류 보고서(ERR_???) 관련 코드 //
	case '5': // 모의엔진 긴급 보고서(HOT_???) 관련 코드 //
	case '6': // 모의엔진 플래쉬 보고서(FSH_???) 관련 코드 //
		if(m_pParserTool->OnReceiveCommunicateMessage(&recvPack))
			if(fpCHLog && m_Check_Log)
				WriteFile(fpCHLog, strLog, strLog.GetLength(), &dwWritten, NULL);
		break;
//	case '1': // 모의엔진 명령(Order) 관련 코드 //
//		break;
	case '8': // 시스템 및 연동 관련 코드 //
		if(recvPack.getOrderCode() == COrder::CTL_SIMTIME) // COrder::CTL_RELTIME)// 
		{
			BOOL bSendTime = FALSE;
			CTime tmpTime = (int)recvPack.getValueAsDouble(COrder::SIMTIME);
			if(m_CurrentTime == 0) 
			{
				m_CurrentTime = tmpTime;
				bSendTime = TRUE;
			}
			else if(tmpTime.GetMinute() != m_CurrentTime.GetMinute())
			{
				m_CurrentTime = tmpTime;
				bSendTime = TRUE;
			}
			if(bSendTime)
			{
				CString strTime;
				strTime.Format("%s/%04d%02d%02d%02d%02d%02d/%2.2f//",M_CHA08920,m_CurrentTime.GetYear(),m_CurrentTime.GetMonth(),m_CurrentTime.GetDay(),m_CurrentTime.GetHour(),m_CurrentTime.GetMinute(),m_CurrentTime.GetSecond(),m_GameSpeed);
				m_pQueue->Push232((LPSTR)(LPCSTR)strTime, strTime.GetLength());

				if(fpCHLog && m_Check_Log)
					WriteFile(fpCHLog, strLog, strLog.GetLength(), &dwWritten, NULL);
			}
		}
		break;
	case '9': //NMS 및 Network 관련 명령코드 : 9100 ~ 9399
		switch(recvPack.getOrderCode())
		{
		case COrder::NMS_CON_RESULT:				// 인증에 대한 정보
			if(recvPack.getValueAsInt(COrder::NMS_CON_VALUE) == 0)// 인증 정보가 실패
			{
				AfxMessageBox("인증이 실패했습니다");
#ifdef DEF_CAsyncSocket
				if(m_Check_Router == TRUE)
					m_pOneSocket->Close();
				else
					m_pManager->StopManager();
#else
				m_pManager->StopManager();
#endif
				OnLogout();
			}
			else
			{
				m_pParserTool->SetWsIdNSide(this);
			}
			if(fpCHLog && m_Check_Log)
				WriteFile(fpCHLog, strLog, strLog.GetLength(), &dwWritten, NULL);
			break;
		case COrder::CTL_GAME_SPEED:				// 모의 배속
			{
				m_GameSpeed = recvPack.getValueAsDouble(COrder::CTL_RATIO);
				if(m_CurrentTime != 0)
				{
					CString strSpeed;

					strSpeed.Format("%s/%04d%02d%02d%02d%02d%02d/%2.2f//",M_CHA08920,m_CurrentTime.GetYear(),m_CurrentTime.GetMonth(),m_CurrentTime.GetDay(),m_CurrentTime.GetHour(),m_CurrentTime.GetMinute(),m_CurrentTime.GetSecond(),m_GameSpeed);
					m_pQueue->Push232((LPSTR)(LPCSTR)strSpeed, strSpeed.GetLength());

					if(fpCHLog && m_Check_Log)
						WriteFile(fpCHLog, strLog, strLog.GetLength(), &dwWritten, NULL);
				}
			}
			break;
		case COrder::CTL_INIT_EOF:
			if(m_pManager && m_pManager->GetPort() == m_nReNewPort && m_Check_Router == FALSE)
			{
				SendEofPck();
				m_pManager->StopManager();
				SettingNRunDistribute(TRUE);
				Sendpck();
				Sleep(1000);

				if(m_pManager->GetIsConnected() == FALSE)
				{
					AfxMessageBox("로그인 정보가 잘못되었습니다...!");
					OnLogout();
				}
				
				SetButtonSkin(BUTTON_TCP, STATE_ON);

				RECT rt;
				m_SkinButton_TCP.GetWindowRect(&rt);
				m_SkinButton_TCP.SendMessage(WM_MOUSEMOVE, 0, MAKELPARAM(LOWORD(rt.left+1),LOWORD(rt.top+1)));

				CMenu* pMenu = GetMenu();
				pMenu->EnableMenuItem(ID_APP_EXIT, MF_ENABLED);

				if(fpCHLog && m_Check_Log)
					WriteFile(fpCHLog, strLog, strLog.GetLength(), &dwWritten, NULL);
			}
			else if(m_Check_Router == TRUE)
			{
				SetButtonSkin(BUTTON_TCP, STATE_ON);

				RECT rt;
				m_SkinButton_TCP.GetWindowRect(&rt);
				m_SkinButton_TCP.SendMessage(WM_MOUSEMOVE, 0, MAKELPARAM(LOWORD(rt.left+1),LOWORD(rt.top+1)));

				CMenu* pMenu = GetMenu();
				pMenu->EnableMenuItem(ID_APP_EXIT, MF_ENABLED);

				if(fpCHLog && m_Check_Log)
					WriteFile(fpCHLog, strLog, strLog.GetLength(), &dwWritten, NULL);
			}
			break;
		}
		break;
	default:
		return 0;
	}

#ifdef DEF_CAsyncSocket
	if(m_pOneSocket)
		PrintQueueInfo();
#else
	CString srtTmp;
	if(m_pManager && m_pManager->GetSocket())
	{
		PrintQueueInfo();
	}
#endif
	return 0;
}

LRESULT CCHToKNCCSDlg::OnCommunicate232(WPARAM wParam, LPARAM lParam)
{
	return 0;
}

BOOL CCHToKNCCSDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if (pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
    {
		pMsg->wParam = NULL;
    }

	return CDialog::PreTranslateMessage(pMsg);
}

void CCHToKNCCSDlg::OnDestroy()
{
	CDialog::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
#ifdef B_TEST_LOG
	delete m_pSocket;
#endif

#ifdef TEST_SEND_DATA
	if(m_uTimer)
		KillTimer(m_uTimer);
#endif
}

void CCHToKNCCSDlg::OnBnClickedCheck1()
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
#ifdef DEF_CAsyncSocket
		if(m_Check_Router == TRUE)
			m_pOneSocket->Close();
		else
			m_pManager->StopManager();
#else
		m_pManager->StopManager();
#endif
		pMenu->EnableMenuItem(IDM_LOGIN, MF_ENABLED);
		pMenu->EnableMenuItem(IDM_LOGOUT, MF_GRAYED);
		pMenu->EnableMenuItem(ID_APP_EXIT, MF_ENABLED);

		FileClose();

		m_ctlClearList.EnableWindow(FALSE);
	}
}

void CCHToKNCCSDlg::OnBnClickedCheck2()
{
	if(m_SkinButton_232.GetCheck())
	{
		if(m_strPortNo.GetLength() < 1)
		{
			AfxMessageBox("포트 설정이 안되어 있습니다.\n설정 후 다시 접속하세요.", MB_ICONINFORMATION);
			m_SkinButton_232.SetCheck(BST_UNCHECKED);
			SetButtonSkin(BUTTON_232, STATE_OFF);
			return;
		}
		SetButtonSkin(BUTTON_232, STATE_CONN);
		Logon232OK();
	}
	else
	{
		SetButtonSkin(BUTTON_232, STATE_OFF);
		Logout232();
	}
}

void CCHToKNCCSDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(nType == 0)
	{
		m_iDlgX = cx;
		m_iDlgY = cy;
	}
}

void CCHToKNCCSDlg::OnProg()
{
	CString strTmp;
	CWinApp* pApp = AfxGetApp();
	
	if(m_dwIP == 0)
	{
		strTmp = pApp->GetProfileString(APP_SECTION, APP_SERVER);
		m_dwIP = (DWORD)atol(strTmp);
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

	m_Check_Router = pApp->GetProfileInt(APP_SECTION, APP_ROUTER, 0);
	m_Check_Log = pApp->GetProfileInt(APP_SECTION, APP_LOGFILE, 0);

	CCNetworkDlg dlg(this);

	dlg.m_dwIPAddress = m_dwIP;
	dlg.m_iPort = m_nPort;
	dlg.m_iReNewPort = m_nReNewPort;

	if(dlg.DoModal() == IDOK)
	{
		m_dwIP = dlg.m_dwIPAddress;
		m_nPort = dlg.m_iPort;
		m_nReNewPort = dlg.m_iReNewPort;

		//레지스트리에 값 저장
		CWinApp* pApp = AfxGetApp();

		CString strTmp;
		strTmp.Format("%d", m_dwIP);
		pApp->WriteProfileString(APP_SECTION, APP_SERVER, strTmp);
		pApp->WriteProfileInt(APP_SECTION, APP_PORT, m_nPort);
		pApp->WriteProfileInt(APP_SECTION, APP_RENEWPORT, m_nReNewPort);

		pApp->WriteProfileString(APP_SECTION, APP_PORTNO, m_strPortNo);
		pApp->WriteProfileString(APP_SECTION, APP_BAUDRATE, m_strBaudRate);
		pApp->WriteProfileString(APP_SECTION, APP_PARITY, m_strParity);
		pApp->WriteProfileString(APP_SECTION, APP_DATABIT, m_strDataBit);
		pApp->WriteProfileString(APP_SECTION, APP_STOPBIT, m_strStopBit);
		pApp->WriteProfileInt(APP_SECTION, APP_ROUTER, m_Check_Router);
		pApp->WriteProfileInt(APP_SECTION, APP_LOGFILE, m_Check_Log);
	}
}

//  초기화 값을 지우는 함수
void CCHToKNCCSDlg::deleteSocket(void)
{
#ifdef DEF_CAsyncSocket
	if(m_Check_Router == TRUE && m_pOneSocket)
	{
		m_pOneSocket->Close();
		delete m_pOneSocket;
	}
	else
		m_pManager->StopManager();
#else
	m_pManager->StopManager();
#endif
	Sleep(2000);
	if(m_pManager)
	{
		delete m_pManager;
		m_pManager = NULL;
	}
}

// 초기화 변수 세팅함수
void CCHToKNCCSDlg::InitSocket(void)
{
	if(!m_pManager)
		m_pManager = new CtmDistributeManager;
}

// 변수값 초기화
void CCHToKNCCSDlg::InitValues()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CString strTmp;
	CWinApp* pApp = AfxGetApp();
	
	strTmp = pApp->GetProfileString(APP_SECTION, APP_SERVER);
	m_dwIP = (DWORD)atol(strTmp);
	m_nPort = pApp->GetProfileInt(APP_SECTION, APP_PORT, 0);
	m_nReNewPort = pApp->GetProfileInt(APP_SECTION, APP_RENEWPORT, 0);

	m_strPortNo = pApp->GetProfileString(APP_SECTION, APP_PORTNO);
	m_strBaudRate = pApp->GetProfileString(APP_SECTION, APP_BAUDRATE);
	m_strParity = pApp->GetProfileString(APP_SECTION, APP_PARITY);
	m_strDataBit = pApp->GetProfileString(APP_SECTION, APP_DATABIT);
	m_strStopBit = pApp->GetProfileString(APP_SECTION, APP_STOPBIT);
	m_Check_Router = pApp->GetProfileInt(APP_SECTION, APP_ROUTER, 0);
	m_Check_Log = pApp->GetProfileInt(APP_SECTION, APP_LOGFILE, 0);

	m_nSendTime = GetTickCount();

	CBitmap cb;
	cb.LoadBitmap(IDB_TCPOFF);

	int ix = m_SkinButton_TCP.GetBitmapWidth(cb);
	int iy = m_SkinButton_TCP.GetBitmapHeight(cb);

	m_SkinButton_TCP.Create(NULL, WS_BORDER | WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX | BS_PUSHLIKE, CRect(7, 7, ix+7, iy+7), this, ID_CHECK_TCP);
	m_SkinButton_232.Create(NULL, WS_BORDER | WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX | BS_PUSHLIKE, CRect(m_iDlgX-ix-7, 7, m_iDlgX-7, iy+7), this, ID_CHECK_232);

	SetButtonSkin(BUTTON_TCP, STATE_OFF);
	SetButtonSkin(BUTTON_232, STATE_OFF);

	m_pParserTool = new CKNCCSParserTool();
	m_pParserTool->InitializeCmd();

	pCH232_1001 = new CCH232Data1001();
	pCH232_0005 = new CCH232Data0005();
	pCH232_0999 = new CCH232Data0999();

	SetDlgItemText(IDC_STATIC_QUEUE, "0");
	SetDlgItemText(IDC_STATIC_QUEUE232, "0");

	m_pQueue = NULL;
	m_pQueue = new CPacketQueue232(1);

	m_pRecvQueue = NULL;
	m_pRecvQueue = new CPacketQueue232;

#ifdef B_TEST_LOG
	m_pSocket = new CPacketQueue232(2);

	int ii = 0;
	FileOpen();
	while(!m_pSocket->IsEmpty())
	{
		char* pDat = m_pSocket->Pop();

		OnCommunicate((WPARAM)0, (LPARAM)pDat);
		ii++;
	}
	FileClose();
#endif

	PrintQueueInfo();

	int i, j;
	FILE *fpp = NULL;
	fpp = fopen(DEV_FILLTERPATH, "rt");
	if(fpp)
	{
		char chData[MAX_TAPCOUNT*MAX_RADIOCOUNT];
		fread(chData, 1, MAX_TAPCOUNT*MAX_RADIOCOUNT, fpp);
		for(i=0; i<MAX_TAPCOUNT; i++)
		{
			for(j=0; j<MAX_RADIOCOUNT; j++)
			{
				m_bRadio[i][j] = chData[i*MAX_RADIOCOUNT+j];
			}
		}
		fclose(fpp);
	}
	else
	{
		for(i=0; i<MAX_TAPCOUNT; i++)
		{
			for(j=0; j<MAX_RADIOCOUNT; j++)
			{
				m_bRadio[i][j] = TRUE;
			}
		}
	}

	int iTmpOrder[2][MAX_TAPCOUNT][MAX_ODER_NUM_COUNT] = {
		{{2100,2110,   0,},													// 기동 
		 {2310,2315,2321,2322,2323,5392,   0,},								// 교전 손상 평가 -> 전근지 때문에 추가되어야할 패킷 2397 인원손상 2398 손상에의한 물자 감소
		 {2400,2401,2402,2403,2405,2452,2459,   0,},						// 전투 근무 지원
		 {2514,2522,2521,2529,2515,2516,2517,2518,2519,2520,   0},			// 지휘 통제
		 {3625,3645,5601,5621,5622,5623,5625,5626,5682,5686,5687,5688}},	// 성분 및 임무형작전
		{{   0,   1,  -1,},
		 {   0,   1,   2,   3,   4,   5,  -1,},
		 {   0,   1,   2,   3,   4,   5,   6,  -1,},
		 {   0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  -1,},
		 {   0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11}}
	};

	for(i=0; i<MAX_TAPCOUNT; i++)
	{
		for(j=0; j<MAX_ODER_NUM_COUNT; j++)
		{
			m_iProgOrderCodeNum[0][i][j] = iTmpOrder[0][i][j];
			m_iProgOrderCodeNum[1][i][j] = iTmpOrder[1][i][j];
		}
	}

	m_ctlClearList.EnableWindow(FALSE);
}

void CCHToKNCCSDlg::PrintQueueInfo()
{
	CString srtTmp;
	if(m_pQueue)
	{
		if(m_Check_Router == TRUE && m_pQueue->iCount == 1)
			srtTmp.Format("0");
		else
			srtTmp.Format("%d", m_pQueue->iCount);
		SetDlgItemText(IDC_STATIC_QUEUE, srtTmp);
	}
	if(m_pRecvQueue)
	{
		if(m_Check_Router == TRUE && m_pRecvQueue->iCount == 1)
			srtTmp.Format("0");
		else
			srtTmp.Format("%d", m_pRecvQueue->iCount);
		SetDlgItemText(IDC_STATIC_QUEUE232, srtTmp);
	}
}

void CCHToKNCCSDlg::OnLogon()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	if(m_Check_Router == FALSE)
	{
		CtmLogInDlg dlg;
		////로그인다이얼로그에  wsid, sn 값 설정
		INT_PTR ipDoModal = dlg.DoModal();
		if( ipDoModal == IDOK )
		{
			if(dlg.m_strID.IsEmpty() || dlg.m_strSN.IsEmpty()) return;
			
			m_strWSId = dlg.m_strID;
			m_strSN	= dlg.m_strSN;
			m_nSide	= dlg.m_nSide;
			m_nType	= dlg.m_nType;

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

			m_ctlClearList.EnableWindow(TRUE);
		}
		else if(ipDoModal == IDCANCEL)
		{
			m_SkinButton_TCP.SetCheck(BST_UNCHECKED);
		}
	}
	else
	{
		m_nSide = CItemConst::BLUE;
		m_nType = CItemConst::BLUE;

		if(m_pParserTool)
			m_pParserTool->SetWsIdNSide(this);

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

		m_ctlClearList.EnableWindow(TRUE);
	}
	m_bMenuConnet = FALSE;
}

void CCHToKNCCSDlg::FileOpen()
{
	char tmp[256];
    struct    tm *tblock;
	__time64_t long_time;
	_time64(&long_time);

    tblock = _localtime64(&long_time);
	sprintf(tmp, ".\\log\\CHDataLog_%04d%02d%02d.log", tblock->tm_year+1900, tblock->tm_mon+1, tblock->tm_mday);
	fpCHLog = CreateFile(tmp, FILE_APPEND_DATA, FILE_SHARE_READ, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
}

void CCHToKNCCSDlg::FileClose()
{
	if(fpCHLog)
	{
		CloseHandle(fpCHLog);
		fpCHLog = NULL;
	}
}

void CCHToKNCCSDlg::LogonOK()
{
	if((m_dwIP == 0 || m_nPort == 0) && m_Check_Router == FALSE)
	{
		AfxMessageBox("IP설정이 안되어 있습니다.\n설정 후 다시 로그인하세요", MB_ICONINFORMATION); 
		return;
	}
#ifdef DEF_CAsyncSocket
	if(m_Check_Router == TRUE)
	{
		if(m_pOneSocket == NULL)
		{
			m_pOneSocket = new COneSocket(9, this->m_hWnd);
		}

		BYTE byIP[4];
		CString srtIP;
		byIP[0] = (BYTE)FIRST_IPADDRESS(m_dwIP);
		byIP[1] = (BYTE)SECOND_IPADDRESS(m_dwIP);
		byIP[2] = (BYTE)THIRD_IPADDRESS(m_dwIP);
		byIP[3] = (BYTE)FOURTH_IPADDRESS(m_dwIP);
		srtIP.Format("%d.%d.%d.%d", byIP[0], byIP[1], byIP[2], byIP[3]);

#ifdef DEF_TCPIP
		m_pOneSocket->Create();
		m_pOneSocket->Connect(srtIP, m_nPort);

		SOCKADDR_IN servAddr;
		servAddr.sin_family = AF_INET;
		servAddr.sin_addr.s_addr = htonl(m_dwIP);
		servAddr.sin_port = htons(m_nPort);
		m_pOneSocket->Bind((struct sockaddr *)&servAddr, sizeof(servAddr));
#else
		if(!m_pOneSocket->Create(m_nPort, SOCK_DGRAM, FD_READ)) //  | FD_WRITE | FD_CLOSE, srtIP
			TRACE("Not Create");
#endif
	}
	else
	{
		if(!SettingNRunDistribute())
		{
			AfxMessageBox("네트워크 연결에 실패하였습니다.");
			return;
		}
		Sendpck();
	}
#else
	if(!SettingNRunDistribute())
	{
		AfxMessageBox("네트워크 연결에 실패하였습니다.");
		return;
	}
	if(m_Check_Router == FALSE)
		Sendpck();
#endif
	m_nRunStatus = 0;

	CMenu* pMenu = GetMenu();
	
	pMenu->EnableMenuItem(IDM_LOGIN, MF_GRAYED);
	pMenu->EnableMenuItem(IDM_LOGOUT, MF_ENABLED);
}

void CCHToKNCCSDlg::Logon232OK()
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
			}
		}
	}
	else
		m_Comm232->Clear();
}

void CCHToKNCCSDlg::Logout232()
{
	if(m_Comm232 && m_Comm232->m_bIsOpenned)	//컴포트가 존재하면
	{
		m_Comm232->m_bSendMessage = TRUE;
		m_Comm232->m_bSendMessageProg = FALSE;

		m_Comm232->Close();
	}
	if(m_Comm232)
	{
		m_Comm232->m_bSendMessage = TRUE;
		m_Comm232->m_bSendMessageProg = FALSE;
	}
}

// 인증 패킷
BOOL CCHToKNCCSDlg::Sendpck(void)
{
	// Socket으로 전송.
	CNaviClient* pSock = m_pManager->GetSocket();
	
	CPacket v_pkt;
	v_pkt.setOrderCode(COrder::NMS_CONNET_REQ);
	v_pkt.setValue(COrder::NMS_SN, (LPSTR)(LPCTSTR)m_strSN);
	v_pkt.setValue(COrder::NMS_WSID, (LPSTR)(LPCTSTR)m_strWSId);
	sendPacket(&v_pkt);
	
	return 0;
}

void CCHToKNCCSDlg::SendEofPck(void)
{
	// Socket으로 전송.
	CNaviClient* pSock = m_pManager->GetSocket();

	//////////////              연결 후 연결된 클라이언트 정보를 보내준다...7월 20일 추가
	CPacket v_pkt;
	v_pkt.setBroadcast(CItemConst::GREEN, COrder::CTL_REFRESH_EOF, (double)0.0);

	char pData[10000];
	memset(pData,0,sizeof(pData));

	int nSize = (int) v_pkt.buildPacketWithLength(pData);

	if(pSock)
		pSock->Send(pData, nSize);		//성공일 경우..
}

//   패킷보내기
void CCHToKNCCSDlg::sendPacket(CPacket* cmdPacket)
{
	CNaviClient* pSock = m_pManager->GetSocket();
	char pData[10000];
	memset(pData,0,sizeof(pData));
	
	int nSize = (int) cmdPacket->buildPacketWithLength(pData);
	if(pSock &&  pSock->Send(pData,nSize))		//성공일 경우..
	{
		
	}
}

//  Network 환경설정
BOOL CCHToKNCCSDlg::SettingNRunDistribute(BOOL bSw)
{
	m_pManager->SetSubscriber(this);
	if(m_Check_Router)
	{
		m_pManager->SetNetworkConfig(m_dwIP, m_nPort);
	}
	else
	{
		if(bSw)
			m_pManager->SetNetworkConfig(m_dwIP, m_nPort);	
		else
			m_pManager->SetNetworkConfig(m_dwIP, m_nReNewPort);
	}
	BOOL bRet = m_pManager->ExecuteManager();

	PrintQueueInfo();
	return bRet;
}

// 버전정보 읽어 오기.
CString CCHToKNCCSDlg::GetVersionInfo(HMODULE hLib, CString csEntry)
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
                sprintf(fileEntry,_T("\\VarFileInfo\\Translation"));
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
                    sprintf(fileEntry, _T("\\StringFileInfo\\%02X%02X%02X%02X\\%s"),
                        (langD & 0xff00)>>8,langD & 0xff,(langD & 0xff000000)>>24,
                        (langD & 0xff0000)>>16, csEntry);
#endif
                }
                else
#ifdef _UNICODE
                    wsprintf(fileEntry, L"\\StringFileInfo\\%04X04B0\\%s", GetUserDefaultLangID(), csEntry);
#else
                sprintf(fileEntry, "\\StringFileInfo\\%04X04B0\\%s", GetUserDefaultLangID(), (LPCTSTR)csEntry);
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

CString CCHToKNCCSDlg::FormatVersion(CString cs)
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

void CCHToKNCCSDlg::OnLogout()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CMenu* pMenu = GetMenu();

	pMenu->EnableMenuItem(IDM_LOGIN, MF_ENABLED);
	pMenu->EnableMenuItem(IDM_LOGOUT, MF_GRAYED);
	pMenu->EnableMenuItem(ID_APP_EXIT, MF_ENABLED);

#ifdef DEF_CAsyncSocket
	if(m_Check_Router == TRUE)
		m_pOneSocket->Close();
	else
		m_pManager->StopManager();
#else
	m_pManager->StopManager();
#endif
	Logout232();

	m_SkinButton_TCP.SetCheck(BST_UNCHECKED);
	m_SkinButton_232.SetCheck(BST_UNCHECKED);

	SetButtonSkin(BUTTON_TCP, STATE_OFF);
	SetButtonSkin(BUTTON_232, STATE_OFF);

	FileClose();

	m_ctlClearList.EnableWindow(FALSE);
}

void CCHToKNCCSDlg::SetButtonSkin(int iKind, int iState)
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

void CCHToKNCCSDlg::OnFillter()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CFillterDlg dlg(this);

	if(dlg.DoModal() == IDOK )
	{
	}
}

void CCHToKNCCSDlg::SendNullList232(int bSw)
{
	if(m_Comm232 == NULL) return;

	char* p0005 = NULL;
	CBaseParser *cbp = NULL;

	cbp = new CBaseParser();

	if(cbp)
	{
		p0005 = cbp->Parser0005(bSw);

		if(p0005)
		{
			if(bSw)
			{
				m_pQueue->Push232(p0005, (int)strlen(p0005));
			}	
			else
				m_pQueue->Push232(p0005, (int)strlen(p0005));
		}

		delete cbp;
	}
}

BOOL CCHToKNCCSDlg::IsFillterOrder(char *pData)
{
	CPacket recvPack;
	UINT uiOCode;
	int i = -1, j;
	char chOder;

	// packet 전체를 파싱하지않고 header만 확인한 후 처리
	recvPack.parseHeader(pData);
	uiOCode = recvPack.getOrderCode();

	chOder = recvPack.getLarge();

	switch(chOder)
	{
	case '1':		// 기동 데이터
		i = 0;
		break;
	case '2':		// 탐지 데이터
		if(uiOCode == 2231 || uiOCode == 2241)
			return TRUE;
		break;
	case '3':		// 교전 데이터	// 피해 평가
		i = 1;
		break;
	case '4':		// 전근지
		i = 2;
		break;
	case '5':		// 지휘통제
		i = 3;
		break;
	case '6':		// 성분 및 임무형작전
		i = 4;
		break;
	}

	if(i > -1)
	{
		for(j=0; (j<MAX_ODER_NUM_COUNT) && (m_iProgOrderCodeNum[0][i][j]>0); j++)
		{
			if((m_iProgOrderCodeNum[0][i][j]==uiOCode) && (m_iProgOrderCodeNum[1][i][j]>-1) && (m_bRadio[i][m_iProgOrderCodeNum[1][i][j]] == TRUE))
				return TRUE;
		}
	}

	chOder = recvPack.getOrder();
	if(chOder == '8' || chOder == '9')	return TRUE;

	return FALSE;
}

void CCHToKNCCSDlg::OnBnClickedButton1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int i;

	SendNullList232(0);
	for(i=0; i<5; i++)
		SendNullList232(NULL_LIST);

	CMenu* pMenu = GetMenu();

	pMenu->EnableMenuItem(IDM_LOGIN, MF_ENABLED);
	pMenu->EnableMenuItem(IDM_LOGOUT, MF_GRAYED);
	pMenu->EnableMenuItem(ID_APP_EXIT, MF_ENABLED);

#ifdef DEF_CAsyncSocket
	if(m_Check_Router == TRUE)
		m_pOneSocket->Close();
	else
		m_pManager->StopManager();
#else
	m_pManager->StopManager();
#endif
	m_SkinButton_TCP.SetCheck(BST_UNCHECKED);

	SetButtonSkin(BUTTON_TCP, STATE_OFF);

	FileClose();

	m_ctlClearList.EnableWindow(FALSE);
}

// 상대방의 연결여부 이벤트 수신
LRESULT CCHToKNCCSDlg::OnPeSocketConnect(WPARAM wParam, LPARAM lParam)
{
	return 0;
}


// 상대방의 연결요청 이벤트수신
LRESULT CCHToKNCCSDlg::OnPeSocketAccept(WPARAM wParam, LPARAM lParam)
{
	return 0;
}


// 상대방의 종료요청 이벤트수신
LRESULT CCHToKNCCSDlg::OnPeSocketClose(WPARAM wParam, LPARAM lParam)
{
	return 0;
}

// 상대방의 수신요청 이벤트수신
LRESULT CCHToKNCCSDlg::OnPeSocketReceive(WPARAM wParam, LPARAM lParam)
{
	char sRecvTemp[181240] = ""; 

#ifdef DEF_TCPIP
	m_pOneSocket->Receive((LPSTR)sRecvTemp, sizeof(sRecvTemp)-1);
#else
	SOCKADDR_IN clientAddr;
	clientAddr.sin_family = AF_INET;
	clientAddr.sin_addr.s_addr = htonl(m_dwIP);
	clientAddr.sin_port = htons(m_nPort);

	int iClen = sizeof(clientAddr);
	int ir = m_pOneSocket->ReceiveFrom((LPSTR)sRecvTemp, sizeof(sRecvTemp)-1, (struct sockaddr *)&clientAddr, &iClen);

	if(ir == SOCKET_ERROR)
	{
		TRACE("ir = %d\n", WSAGetLastError());
	}

#endif
	return OnCommunicate(wParam, (LPARAM)sRecvTemp);
}
void CCHToKNCCSDlg::OnBnClickedButton2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
#ifdef TEST_SEND_DATA
	if(m_bSendTest)
	{
		SetDlgItemText(IDC_BUTTON2, "스트레스 테스트");
		m_bSendTest = FALSE;
	}
	else
	{
		SetDlgItemText(IDC_BUTTON2, "끄기");
		m_bSendTest = TRUE;
	}
#endif
}

#ifdef TEST_SEND_DATA
void CCHToKNCCSDlg::OnTimer(UINT_PTR nIDEvent)
{
	if(m_bSendTest)
	{
		int i;

		for(i=0; i<126; i++)
		{
			char *chTmp = new char[strlen(m_pTestPP[i])];
			memset(chTmp, 0, strlen(m_pTestPP[i]));
			memcpy(chTmp, m_pTestPP[i], strlen(m_pTestPP[i]));
			OnCommunicate((WPARAM)0,(LPARAM)chTmp);
		}
	}

	CDialog::OnTimer(nIDEvent);
}
#endif