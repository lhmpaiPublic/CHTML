// CHReceiverDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "CHReceiver.h"
#include "CHReceiverDlg.h"
#include ".\CHReceiverdlg.h"
#include ".\ch232data.h"

#include ".\..\CHWarComm\CtmDistributeManager.h"
#include ".\..\CHWarComm\NAVI_IOCPClient.h"
#include ".\..\CHWarComm\CnmPacketQueue.h"
#include ".\..\CHWarGamePacket\Order.h"
#include "CtmLogInDlg.h"		// 로그인
#include "CNetworkDlg.h"		// 네트워크 환경

#include "CSocketServer.h"

const CString APP_SECTION  = "CHReceiverTool";

const CString APP_SERVER = "SERVER";
const CString APP_PORT = "PORT";
const CString APP_RENEWPORT = "RENEWPORT";
const CString APP_SERVERIP = "SERVERIP";
const CString APP_SERVERPORT = "SERVERPORT";
const CString APP_CLIENTIP = "CLIENTIP";
const CString APP_CLIENTPORT = "CLIENTPORT";

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CCHReceiverDlg 대화 상자
CCHReceiverDlg::CCHReceiverDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCHReceiverDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

CCHReceiverDlg::~CCHReceiverDlg()
{
	deleteSocket();
	if(m_pTerminalQueue) 
	{
		m_pTerminalQueue->ClearQueue();
		delete m_pTerminalQueue;
		m_pTerminalQueue = NULL;
	}
	if(m_pSocketServer) 
	{
#ifdef DEF_CSocketServer
		m_pSocketServer->m_bIsRun = FALSE;
		if(::WaitForSingleObject(m_pSocketServer->m_pCWinThread, INFINITE) == WAIT_OBJECT_0) // 스레드가 리턴될 때까지 기다린다...
			CloseHandle(m_pSocketServer->m_pCWinThread);
#endif
		delete m_pSocketServer;
		m_pSocketServer = NULL;
	}
#ifdef TEST_SEND_DATA
	int ii;
	for(ii=0; ii<126; ii++)
	{
		if(m_pTestPP[ii])
			delete [] m_pTestPP[ii];
	}
#endif
}

void CCHReceiverDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CCHReceiverDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP

	ON_MESSAGE(ID_COMMUNICATE, OnCommunicate)
	ON_MESSAGE(ID_COMMUNICATENUMBER, OnCommunicateNumber)
	ON_MESSAGE(ID_SENDQUEUE, OnSendQueue)
	ON_COMMAND(IDM_LOGIN, OnLogin)
	ON_COMMAND(IDM_PROGSETUP, OnProgsetup)
	ON_BN_CLICKED(ID_CHECK_TCP, OnBnClickedCheck1)
	ON_BN_CLICKED(ID_CHECK_232, OnBnClickedCheck2)
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_COMMAND(IDM_LOGOUT, OnLogout)
	ON_BN_CLICKED(IDC_BUTTON1, OnBnClickedButton1)
END_MESSAGE_MAP()


// CCHReceiverDlg 메시지 처리기
BOOL CCHReceiverDlg::OnInitDialog()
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
	m_iServerPort = 0;

	m_bLogin = FALSE;
	m_nResultCount = 0;
	m_nOrderCount = 0;

	m_nDelayStatus = 0;
    m_nRunStatus = 0;
	m_nInit = 0;

	m_iTestCount = 0;
	m_nSendTime = 0;
	m_CurrentTime = 0;
	m_GameSpeed = 0.0;

	m_bMenuConnet = FALSE;

	fpCHLog = NULL;
	m_pManager = NULL;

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
	{
		m_pTestPP[ii] = NULL;
	}

	ii=0;
	if(fp)
	{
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

		CWnd *tt = GetDlgItem(IDC_BUTTON1);
		tt->ShowWindow(TRUE);
		tt->EnableWindow(TRUE);

		m_uTimer = (UINT)SetTimer(ID_TIMER, 3000, NULL);
		m_bSendTest = FALSE;
	}
#endif
	char* temp;

//	TestCommunicate();
	return TRUE;  // 컨트롤에 대한 포커스를 설정하지 않을 경우 TRUE를 반환합니다.
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면 
// 아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
// 프레임워크에서 이 작업을 자동으로 수행합니다.
void CCHReceiverDlg::OnPaint() 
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
HCURSOR CCHReceiverDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CCHReceiverDlg::OnLogin()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	m_bMenuConnet = TRUE;
	m_SkinButton_TCP.SetCheck(BST_CHECKED);
	SendMessage(WM_COMMAND, MAKEWPARAM(ID_CHECK_TCP, BN_CLICKED));
}

void CCHReceiverDlg::OnProgsetup()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	OnProg();
}

LRESULT CCHReceiverDlg::OnSendQueue(WPARAM wParam, LPARAM lParam)
{
	char *pBuff = m_pTerminalQueue->GetFront();
	SOCKET ss = (SOCKET)wParam;
	int ir = send(ss, pBuff, (int)strlen(pBuff), 0);
	if(ir != SOCKET_ERROR)
	{
		m_pTerminalQueue->Pop();
		delete pBuff;
	}
	else
	{
		TRACE("ir0 = %d", WSAGetLastError());
	}

	return 0;
}

LRESULT CCHReceiverDlg::OnCommunicateNumber(WPARAM wParam, LPARAM lParam)
{
	CString srtTmp;
	srtTmp.Format("%d", (int)wParam);
	SetDlgItemText(IDC_STATIC_QUEUE, srtTmp);

	return 0;
}

LRESULT CCHReceiverDlg::OnCommunicate(WPARAM wParam, LPARAM lParam)
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	char *pData = (char*)lParam;

	if(strlen(pData) <= 3) return FALSE;

	struct    tm *tblock;
	__time64_t long_time;
	_time64(&long_time);

	tblock = _localtime64(&long_time);

	CPacket recvPack;
	recvPack.parseHeader(pData);

	m_pTerminalQueue->Push232(pData, (int)strlen(pData));

	delete[] pData;

	switch(recvPack.getOrder())
	{
	case '2': // 모의엔진 처리결과(GT) 관련 코드 //
		break;
	case '3': // 모의엔진 요약 보고서(RPT_???) 관련 코드 //
	case '4': // 모의엔진 오류 보고서(ERR_???) 관련 코드 //
	case '5': // 모의엔진 긴급 보고서(HOT_???) 관련 코드 //
	case '6': // 모의엔진 플래쉬 보고서(FSH_???) 관련 코드 //
		break;
//	case '1': // 모의엔진 명령(Order) 관련 코드 //
//		break;
	case '8': // 시스템 및 연동 관련 코드 //
		break;
	case '9': //NMS 및 Network 관련 명령코드 : 9100 ~ 9399
		switch(recvPack.getOrderCode())
		{
		case COrder::CTL_INIT_EOF:
			if(m_pManager->GetPort() == m_nReNewPort)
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
			}
			break;
		}
		break;
	default:
		return 0;
	}

	PrintQueueInfo();

	return 0;
}
///////////////////////////////////////////////////////
////////////leesg Data 수신 테스트////////////////////
//////////////////////////////////////////////////////
void CCHReceiverDlg::TestCommunicate(char* lParam)
{
	//파일에서 읽어서 for문 돌려서 메세지 삽입
	char *pData = lParam;

	if(strlen(pData) <= 3) return;

	struct    tm *tblock;
	__time64_t long_time;
	_time64(&long_time);

	tblock = _localtime64(&long_time);

	CPacket recvPack;
	recvPack.parseHeader(pData);

	m_pTerminalQueue->Push232(pData, (int)strlen(pData));

	delete[] pData;

	switch(recvPack.getOrder())
	{
	case '2': // 모의엔진 처리결과(GT) 관련 코드 //
		break;
	case '3': // 모의엔진 요약 보고서(RPT_???) 관련 코드 //
	case '4': // 모의엔진 오류 보고서(ERR_???) 관련 코드 //
	case '5': // 모의엔진 긴급 보고서(HOT_???) 관련 코드 //
	case '6': // 모의엔진 플래쉬 보고서(FSH_???) 관련 코드 //
		break;
//	case '1': // 모의엔진 명령(Order) 관련 코드 //
//		break;
	case '8': // 시스템 및 연동 관련 코드 //
		break;
	case '9': //NMS 및 Network 관련 명령코드 : 9100 ~ 9399
		switch(recvPack.getOrderCode())
		{
		case COrder::CTL_INIT_EOF:
			if(m_pManager->GetPort() == m_nReNewPort)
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
			}
			break;
		}
		break;
	default:
		return ;
	}

	PrintQueueInfo();

	return ;
}

BOOL CCHReceiverDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if (pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
    {
		pMsg->wParam = NULL;
    }

	return CDialog::PreTranslateMessage(pMsg);
}

void CCHReceiverDlg::OnDestroy()
{
	CDialog::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
#ifdef TEST_SEND_DATA
	if(m_uTimer)
		KillTimer(m_uTimer);
#endif
}

void CCHReceiverDlg::OnBnClickedCheck1()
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
		m_pManager->StopManager();

		pMenu->EnableMenuItem(IDM_LOGIN, MF_ENABLED);
		pMenu->EnableMenuItem(IDM_LOGOUT, MF_GRAYED);
		pMenu->EnableMenuItem(ID_APP_EXIT, MF_ENABLED);
	}
}

void CCHReceiverDlg::OnBnClickedCheck2()
{
	if(m_SkinButton_232.GetCheck())
	{
#ifdef DEF_CSocketServer
		if(m_pSocketServer->m_bIsRun == FALSE)
		{
			if(m_pSocketServer->SetServer())
			{
				LONG ibs = GetWindowLong(m_SkinButton_232.m_hWnd, GWL_STYLE) | WS_DISABLED; // m_SkinButton_232.GetButtonStyle() | WS_DISABLED;
				SetWindowLong(m_SkinButton_232.m_hWnd, GWL_STYLE, ibs);

				m_pSocketServer->m_pCWinThread = AfxBeginThread((AFX_THREADPROC)CommThread, (LPVOID)this);
			}
			else
				m_SkinButton_232.SetCheck(BST_UNCHECKED);
		}
#endif
	}
}

void CCHReceiverDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(nType == 0)
	{
		m_iDlgX = cx;
		m_iDlgY = cy;
	}
}

void CCHReceiverDlg::OnProg()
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
	if(m_dwServerIp == 0)
	{
		strTmp = pApp->GetProfileString(APP_SECTION, APP_SERVERIP, 0);
		m_dwServerIp = (DWORD)atol(strTmp);
	}
	if(m_iServerPort == 0)
		m_iServerPort = pApp->GetProfileInt(APP_SECTION, APP_SERVERPORT, 0);
	if(m_dwClientIp == 0)
	{
		strTmp = pApp->GetProfileString(APP_SECTION, APP_CLIENTIP, 0);
		m_dwClientIp = (DWORD)atol(strTmp);
	}
	if(m_iClientPort == 0)
		m_iClientPort = pApp->GetProfileInt(APP_SECTION, APP_CLIENTPORT, 0);

#ifdef DEF_CSocketServer
	m_pSocketServer->SetPort(m_dwServerIp, m_iServerPort);
#endif
	CCNetworkDlg dlg(this);

	dlg.m_dwIPAddress = m_dwIP;
	dlg.m_iPort = m_nPort;
	dlg.m_iReNewPort = m_nReNewPort;
	dlg.m_dwServerIp = m_dwServerIp;
	dlg.m_iServerPort = m_iServerPort;
	dlg.m_dwClientIp = m_dwClientIp;
	dlg.m_iClientPort = m_iClientPort;

	if(dlg.DoModal() == IDOK)
	{
		m_dwIP = dlg.m_dwIPAddress;
		m_nPort = dlg.m_iPort;
		m_nReNewPort = dlg.m_iReNewPort;
		m_dwServerIp = dlg.m_dwServerIp;
		m_iServerPort = dlg.m_iServerPort;
		m_dwClientIp = dlg.m_dwClientIp;
		m_iClientPort = dlg.m_iClientPort;

#ifdef DEF_CSocketServer
		m_pSocketServer->SetPort(m_dwServerIp, m_iServerPort);
#endif
		//레지스트리에 값 저장
		CWinApp* pApp = AfxGetApp();

		CString strTmp;
		strTmp.Format("%d", m_dwIP);
		pApp->WriteProfileString(APP_SECTION, APP_SERVER, strTmp);
		pApp->WriteProfileInt(APP_SECTION, APP_PORT, m_nPort);
		pApp->WriteProfileInt(APP_SECTION, APP_RENEWPORT, m_nReNewPort);
		strTmp.Format("%d", m_dwServerIp);
		pApp->WriteProfileString(APP_SECTION, APP_SERVERIP, strTmp);
		pApp->WriteProfileInt(APP_SECTION, APP_SERVERPORT, m_iServerPort);
		strTmp.Format("%d", m_dwClientIp);
		pApp->WriteProfileString(APP_SECTION, APP_CLIENTIP, strTmp);
		pApp->WriteProfileInt(APP_SECTION, APP_CLIENTPORT, m_iServerPort);

#ifndef DEF_CSocketServer
		if(!SettingNRunDistributeSever())
		{
			AfxMessageBox("서버 생성에 실패하였습니다.");
			return;
		}
#endif
	}
}

//  초기화 값을 지우는 함수
void CCHReceiverDlg::deleteSocket(void)
{
#ifndef DEF_CSocketServer
	m_pManager->StopManager();
	m_pSocketServer->StopManager();
	Sleep(2000);
	if(m_pManager)
	{
		delete m_pManager;
		m_pManager = NULL;
	}
	if(m_pSocketServer)
	{
		delete m_pSocketServer;
		m_pSocketServer = NULL;
	}
#else
	m_pManager->StopManager();
	Sleep(2000);
	if(m_pManager)
	{
		delete m_pManager;
		m_pManager = NULL;
	}
#endif
}

// 초기화 변수 세팅함수
void CCHReceiverDlg::InitSocket(void)
{
	if(!m_pManager)
		m_pManager = new CtmDistributeManager;
#ifndef DEF_CSocketServer
	if(!m_pSocketServer)
		m_pSocketServer = new CtmDistributeManager;
#endif
}

// 변수값 초기화
void CCHReceiverDlg::InitValues()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CString strTmp;
	CWinApp* pApp = AfxGetApp();
	
	strTmp = pApp->GetProfileString(APP_SECTION, APP_SERVER);
	m_dwIP = (DWORD)atol(strTmp);
	m_nPort = pApp->GetProfileInt(APP_SECTION, APP_PORT, 0);
	m_nReNewPort = pApp->GetProfileInt(APP_SECTION, APP_RENEWPORT, 0);
	strTmp = pApp->GetProfileString(APP_SECTION, APP_SERVERIP, 0);
	m_dwServerIp = (DWORD)atol(strTmp);
	m_iServerPort = pApp->GetProfileInt(APP_SECTION, APP_SERVERPORT, 0);
	strTmp = pApp->GetProfileString(APP_SECTION, APP_CLIENTIP, 0);
	m_dwClientIp = (DWORD)atol(strTmp);
	m_iClientPort = pApp->GetProfileInt(APP_SECTION, APP_CLIENTPORT, 0);

	m_nSendTime = GetTickCount();

	CBitmap cb;
	cb.LoadBitmap(IDB_TCPOFF);

	int ix = m_SkinButton_TCP.GetBitmapWidth(cb);
	int iy = m_SkinButton_TCP.GetBitmapHeight(cb);

	m_SkinButton_TCP.Create(NULL, WS_BORDER | WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX | BS_PUSHLIKE, CRect(7, 7, ix+7, iy+7), this, ID_CHECK_TCP);
	m_SkinButton_232.Create(NULL, WS_BORDER | WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX | BS_PUSHLIKE, CRect(m_iDlgX-ix-7, 7, m_iDlgX-7, iy+7), this, ID_CHECK_232); //  | WS_DISABLED

	SetButtonSkin(BUTTON_TCP, STATE_OFF);
	SetButtonSkin(BUTTON_232, STATE_OFF);

	SetDlgItemText(IDC_STATIC_QUEUE, "0");
	SetDlgItemText(IDC_STATIC_QUEUE232, "0");

	m_pTerminalQueue = new CPacketQueue232(1);
#ifdef DEF_CSocketServer
	m_pSocketServer = new CSocketServer(this);
	m_pSocketServer->SetPort(m_dwServerIp, m_iServerPort);
#endif

	PrintQueueInfo();
}

void CCHReceiverDlg::PrintQueueInfo()
{
	CString srtTmp;
	if(m_pTerminalQueue)
	{
		srtTmp.Format("%d", m_pTerminalQueue->iCount);
		SetDlgItemText(IDC_STATIC_QUEUE232, srtTmp);
	}
}

void CCHReceiverDlg::OnLogon()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CtmLogInDlg dlg;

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
	}
	else if(ipDoModal == IDCANCEL)
	{
		m_SkinButton_TCP.SetCheck(BST_UNCHECKED);
	}
	m_bMenuConnet = FALSE;
}

void CCHReceiverDlg::LogonOK()
{
	if(m_dwIP == 0 || m_nPort == 0)
	{
		AfxMessageBox("IP설정이 안되어 있습니다.\n설정 후 다시 로그인하세요", MB_ICONINFORMATION); 
		return;
	}

	if(!SettingNRunDistribute())
	{
		AfxMessageBox("네트워크 연결에 실패하였습니다.");
//		return;
	}
	Sendpck();
	m_nRunStatus = 0;

	CMenu* pMenu = GetMenu();
	
	pMenu->EnableMenuItem(IDM_LOGIN, MF_GRAYED);
	pMenu->EnableMenuItem(IDM_LOGOUT, MF_ENABLED);
}

// 인증 패킷
BOOL CCHReceiverDlg::Sendpck(void)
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

void CCHReceiverDlg::SendEofPck(void)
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
void CCHReceiverDlg::sendPacket(CPacket* cmdPacket)
{
	CNaviClient* pSock = m_pManager->GetSocket();
	char pData[10000];
	memset(pData,0,sizeof(pData));
	
	int nSize = (int) cmdPacket->buildPacketWithLength(pData);
	if(pSock &&  pSock->Send(pData,nSize))
	{
	}
}

//  Network 환경설정
BOOL CCHReceiverDlg::SettingNRunDistribute(BOOL bSw)
{
	m_pManager->SetSubscriber(this);
	if(bSw)
		m_pManager->SetNetworkConfig(m_dwIP, m_nPort);	
	else
		m_pManager->SetNetworkConfig(m_dwIP, m_nReNewPort);

	BOOL bRet = m_pManager->ExecuteManager();

	PrintQueueInfo();
	return bRet;
}

#ifndef DEF_CSocketServer
//  Network 환경설정
BOOL CCHReceiverDlg::SettingNRunDistributeSever()
{
	m_pSocketServer->SetSubscriber(this);
	m_pSocketServer->SetNetworkConfig(m_dwServerIp, m_iServerPort, TRUE);

	BOOL bRet = m_pSocketServer->ExecuteManager();

	PrintQueueInfo();
	return bRet;
}
#endif

void CCHReceiverDlg::OnLogout()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CMenu* pMenu = GetMenu();

	pMenu->EnableMenuItem(IDM_LOGIN, MF_ENABLED);
	pMenu->EnableMenuItem(IDM_LOGOUT, MF_GRAYED);
	pMenu->EnableMenuItem(ID_APP_EXIT, MF_ENABLED);

	m_pManager->StopManager();

	m_SkinButton_TCP.SetCheck(BST_UNCHECKED);

	SetButtonSkin(BUTTON_TCP, STATE_OFF);
}

void CCHReceiverDlg::SetButtonSkin(int iKind, int iState)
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
			m_SkinButton_232.SetSkin(IDB_TCPOFF, IDB_TCPOFF);
			m_SkinButton_232.SetToolTipText("로그인이 필요합니다.");
			break;
		case STATE_CONN: // 연결중
			m_SkinButton_232.SetSkin(IDB_TCPCON, IDB_TCPCON);
			m_SkinButton_232.SetToolTipText("연결중...");
			break;
		case STATE_ON: // 온라인
			m_SkinButton_232.SetSkin(IDB_TCPON, IDB_TCPON);
			m_SkinButton_232.SetToolTipText("온라인");
			break;
		}
		break;
	}
}

void CCHReceiverDlg::OnBnClickedButton1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
#ifdef TEST_SEND_DATA
	if(m_bSendTest)
	{
		SetDlgItemText(IDC_BUTTON1, "스트레스 테스트");
		m_bSendTest = FALSE;
	}
	else
	{
		SetDlgItemText(IDC_BUTTON1, "끄기");
		m_bSendTest = TRUE;
	}
#endif
}

#ifdef TEST_SEND_DATA
void CCHReceiverDlg::OnTimer(UINT_PTR nIDEvent)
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