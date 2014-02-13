// Fillt	erDlg.cpp : 구현 파일입니다.
//
#include "stdafx.h"
#include "CHReceiver.h"
#include "FillterDlg.h"
#include ".\fillterdlg.h"
#include ".\CHReceiverdlg.h"
//#include "xSkinButton.h"
#include ".\exbutton.h"
#include ".\..\KNCCSParserTool\knccsparsertool.h"
#include ".\..\KNCCSParserTool\CKNCCSMoveParser.h"
#include ".\..\KNCCSParserTool\CKNCCSSearchParser.h"
#include ".\..\KNCCSParserTool\CKNCCSCombatParser.h"
#include ".\..\KNCCSParserTool\CKNCCSControlParser.h"
#include ".\..\KNCCSParserTool\CKNCCSMunitionParser.h"
#include ".\..\KNCCSParserTool\CKNCCSoperationsParser.h"


// CFillterDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CFillterDlg, CDialog)
CFillterDlg::CFillterDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CFillterDlg::IDD, pParent)
{
	m_pCHReceiverDlg = (CCHReceiverDlg*)pParent;
	m_pParserTool = ((CCHReceiverDlg*)pParent)->GetParserTool();
}

CFillterDlg::~CFillterDlg()
{
	for(int i=0, j; i<MAX_TAPCOUNT; i++)
	{
		for(j=0; j<MAX_RADIOCOUNT; j++)
		{
			if(m_pctrRadio[i][j]) delete m_pctrRadio[i][j];
		}
	}
}

void CFillterDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_FILLTER_TAB, m_tabCtrl);
}


BEGIN_MESSAGE_MAP(CFillterDlg, CDialog)
//	ON_NOTIFY(TCN_SELCHANGING, IDC_FILLTER_TAB, OnTcnSelchangingFillterTab)
	ON_WM_SIZE()
	ON_NOTIFY(TCN_SELCHANGE, IDC_FILLTER_TAB, OnTcnSelchangeFillterTab)
	ON_WM_LBUTTONUP()
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()


void CFillterDlg::SetCheck(void)
{
	int i, j;
	for(i=0; i<MAX_TAPCOUNT; i++)
	{
		for(j=0; j<MAX_RADIOCOUNT; j++)
			if(m_pctrRadio[i][j])
				m_pCHReceiverDlg->m_bRadio[i][j] = m_pctrRadio[i][j]->m_Checked;
		//switch(i)
		//{
		//case 0:
		//	for(j=0; j<MAX_RADIOCOUNT; j++)
		//	{
		//		if(m_pctrRadio[i][j])
		//		{
		//			m_pParserTool->m_pMoveParser->m_bRadio[j] = m_pctrRadio[i][j]->m_Checked;
		//		}
		//	}
		//	break;
		//case 1:
		//	for(j=0; j<MAX_RADIOCOUNT; j++)
		//	{
		//		if(m_pctrRadio[i][j])
		//		{
		//			m_pParserTool->m_pCombatParser->m_bRadio[j] = m_pctrRadio[i][j]->m_Checked;
		//		}
		//	}
		//	break;
		//case 2:
		//	for(j=0; j<MAX_RADIOCOUNT; j++)
		//	{
		//		if(m_pctrRadio[i][j])
		//		{
		//			m_pParserTool->m_pControlPaser->m_bRadio[j] = m_pctrRadio[i][j]->m_Checked;
		//		}
		//	}
		//	break;
		//}
	}
}

// CFillterDlg 메시지 처리기입니다.
BOOL CFillterDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	int i=0, j;

//	DWORD dwFlags = 0;
//	dwFlags |= ETC_COLOR;

	i = 0;
	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	m_tabCtrl.InsertItem(i++, _T("기동  "));
//	m_tabCtrl.InsertItem(i++, _T("탐지 식별  "));
	m_tabCtrl.InsertItem(i++, _T("교전 손상 평가"));
	m_tabCtrl.InsertItem(i++, _T("전투 근무 지원"));
	m_tabCtrl.InsertItem(i++, _T("지휘 통제  "));
	m_tabCtrl.InsertItem(i++, _T("성분 임무형 작전"));
//	m_tabCtrl.InsertItem(i++, _T("시스템"));

//	m_tabCtrl.SetBkgndColor(m_bBackColor ? m_color : ::GetSysColor(COLOR_3DFACE));
//	m_tabCtrl.EnableDraw(m_bFlat ? BTC_ALL : dwFlags ? BTC_TABS : BTC_NONE); 
//	CEnTabCtrl::EnableCustomLook(dwFlags, dwFlags);
	m_tabCtrl.Invalidate();

//	OnTcnSelchangingFillterTab(NULL, NULL);

	int iID = RADIO_ID;
	CRect rt;
	for(i=0; i<MAX_TAPCOUNT; i++)
	{
		for(j=0; j<MAX_RADIOCOUNT; j++)
		{
			m_pctrRadio[i][j] = NULL;
		}

		iID = RADIO_ID + i*MAX_RADIOCOUNT;
//		switch(i)
//		{
//		case 0:
//			m_pctrRadio[i][0] = new CExButton(); m_pctrRadio[i][0]->Create("플랫폼 초기화", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
//			m_pctrRadio[i][1] = new CExButton(); m_pctrRadio[i][1]->Create("기동", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
//			break;
//		case 1:
//			m_pctrRadio[i][0] = new CExButton(); m_pctrRadio[i][0]->Create("기동무장 생성", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
//			m_pctrRadio[i][1] = new CExButton(); m_pctrRadio[i][1]->Create("기동무장 이동", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
//			m_pctrRadio[i][2] = new CExButton(); m_pctrRadio[i][2]->Create("기동무장 삭제", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
//			break;
//		case 2:
////			m_pctrRadio[i][0] = new CExButton(); m_pctrRadio[i][0]->Create("통제기동", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
//			m_pctrRadio[i][0] = new CExButton(); m_pctrRadio[i][0]->Create("플랫폼 삭제", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
//			m_pctrRadio[i][1] = new CExButton(); m_pctrRadio[i][1]->Create("플랫폼 재생성", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
//			break;
//		}

		switch(i) // 빌드 2 번호 순으로 나열할것!!! 필히!!! 아래소스는 참고용
		{
		case 0:
			m_pctrRadio[i][0] = new CExButton(); if(m_pctrRadio[i][0]) m_pctrRadio[i][0]->Create("플랫폼 초기화", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][1] = new CExButton(); if(m_pctrRadio[i][1]) m_pctrRadio[i][1]->Create("기동", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);

			//m_pctrRadio[i][0] = new CButton(); m_pctrRadio[i][0]->Create("플랫폼 초기화", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][1] = new CButton(); m_pctrRadio[i][1]->Create("진형 초기화", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][2] = new CButton(); m_pctrRadio[i][2]->Create("진형 추가", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][3] = new CButton(); m_pctrRadio[i][3]->Create("진형 삭제", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][4] = new CButton(); m_pctrRadio[i][4]->Create("편대 초기화", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][5] = new CButton(); m_pctrRadio[i][5]->Create("편대 추가", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][6] = new CButton(); m_pctrRadio[i][6]->Create("편대 삭제", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][7] = new CButton(); m_pctrRadio[i][7]->Create("기동", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][8] = new CButton(); m_pctrRadio[i][8]->Create("경로 설정", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][9] = new CButton(); m_pctrRadio[i][9]->Create("피납포함 설정/변경 GT", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][10] = new CButton(); m_pctrRadio[i][10]->Create("차단선 도시 GT", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][11] = new CButton(); m_pctrRadio[i][11]->Create("무인항공기 이동경로 GT", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][12] = new CButton(); m_pctrRadio[i][12]->Create("작전구역 도시 GT", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][13] = new CButton(); m_pctrRadio[i][13]->Create("기지현황GT", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][14] = new CButton(); m_pctrRadio[i][14]->Create("출항경로 설정", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][15] = new CButton(); m_pctrRadio[i][15]->Create("무인항공기 운용계획 설정", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][16] = new CButton(); m_pctrRadio[i][16]->Create("ETA, CPA 산출", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][17] = new CButton(); m_pctrRadio[i][17]->Create("바지선 철거/설치", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			break;
		case 1:
			m_pctrRadio[i][0] = new CExButton(); if(m_pctrRadio[i][0]) m_pctrRadio[i][0]->Create("기동무장 생성", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][1] = new CExButton(); if(m_pctrRadio[i][1]) m_pctrRadio[i][1]->Create("기동무장 기동", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][2] = new CExButton(); if(m_pctrRadio[i][2]) m_pctrRadio[i][2]->Create("기동무장 삭제", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][3] = new CExButton(); if(m_pctrRadio[i][3]) m_pctrRadio[i][3]->Create("손상평가 보고서", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);

			//m_pctrRadio[i][0] = new CButton(); m_pctrRadio[i][0]->Create("무장 초기화", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][1] = new CButton(); m_pctrRadio[i][1]->Create("무장 발사", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][2] = new CButton(); m_pctrRadio[i][2]->Create("재장전 GT", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][3] = new CButton(); m_pctrRadio[i][3]->Create("무장 은폐 설정", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][4] = new CButton(); m_pctrRadio[i][4]->Create("무장 교전 상태", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][5] = new CButton(); m_pctrRadio[i][5]->Create("기동무장 생성", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][6] = new CButton(); m_pctrRadio[i][6]->Create("기동무장 기동", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][7] = new CButton(); m_pctrRadio[i][7]->Create("기동무장 삭제", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][8] = new CButton(); m_pctrRadio[i][8]->Create("손상정보", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][9] = new CButton(); m_pctrRadio[i][9]->Create("저장시설 손상", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][10] = new CButton(); m_pctrRadio[i][10]->Create("인원 손상", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][11] = new CButton(); m_pctrRadio[i][11]->Create("플랫폼 색상 변경", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][12] = new CButton(); m_pctrRadio[i][12]->Create("임무별 무장 탑재", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			break;
		case 2:
			// 2400,2401,2402,2403,2405,2452,2459
			m_pctrRadio[i][0] = new CExButton(); if(m_pctrRadio[i][0]) m_pctrRadio[i][0]->Create("군수품초기화", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][1] = new CExButton(); if(m_pctrRadio[i][1]) m_pctrRadio[i][1]->Create("인원공급", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][2] = new CExButton(); if(m_pctrRadio[i][2]) m_pctrRadio[i][2]->Create("인원수급", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][3] = new CExButton(); if(m_pctrRadio[i][3]) m_pctrRadio[i][3]->Create("인원삭제", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][4] = new CExButton(); if(m_pctrRadio[i][4]) m_pctrRadio[i][4]->Create("인원초기화", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][5] = new CExButton(); if(m_pctrRadio[i][5]) m_pctrRadio[i][5]->Create("군수품공급", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][6] = new CExButton(); if(m_pctrRadio[i][6]) m_pctrRadio[i][6]->Create("군수품수급", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);

			//m_pctrRadio[i][0] = new CButton(); m_pctrRadio[i][0]->Create("군수지원 초기화", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][1] = new CButton(); m_pctrRadio[i][1]->Create("공급플랫폼", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][2] = new CButton(); m_pctrRadio[i][2]->Create("수급플랫폼", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][3] = new CButton(); m_pctrRadio[i][3]->Create("군수지원 시작", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][4] = new CButton(); m_pctrRadio[i][4]->Create("공급 군수물자 정보", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][5] = new CButton(); m_pctrRadio[i][5]->Create("군수지원 완료", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][6] = new CButton(); m_pctrRadio[i][6]->Create("입고정비시작", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][7] = new CButton(); m_pctrRadio[i][7]->Create("입고정비완료", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][8] = new CButton(); m_pctrRadio[i][8]->Create("정비", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][9] = new CButton(); m_pctrRadio[i][9]->Create("육상수송 정보", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][10] = new CButton(); m_pctrRadio[i][10]->Create("육상수송 완료", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][11] = new CButton(); m_pctrRadio[i][11]->Create("수급 군수물자 정보", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][12] = new CButton(); m_pctrRadio[i][12]->Create("무장 보급/적재 GT", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][13] = new CButton(); m_pctrRadio[i][13]->Create("배치장비 초기화", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			break;
		case 3:
			m_pctrRadio[i][0] = new CExButton(); if(m_pctrRadio[i][0]) m_pctrRadio[i][0]->Create("통제기동", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][1] = new CExButton(); if(m_pctrRadio[i][1]) m_pctrRadio[i][1]->Create("통제재생성", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][2] = new CExButton(); if(m_pctrRadio[i][2]) m_pctrRadio[i][2]->Create("통제삭제", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][3] = new CExButton(); if(m_pctrRadio[i][3]) m_pctrRadio[i][3]->Create("통제 손상 및 복구", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][4] = new CExButton(); if(m_pctrRadio[i][4]) m_pctrRadio[i][4]->Create("통제보급", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][5] = new CExButton(); if(m_pctrRadio[i][5]) m_pctrRadio[i][5]->Create("전장환경 초기화", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][6] = new CExButton(); if(m_pctrRadio[i][6]) m_pctrRadio[i][6]->Create("전장환경 편집", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][7] = new CExButton(); if(m_pctrRadio[i][7]) m_pctrRadio[i][7]->Create("장애물 초기화", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][8] = new CExButton(); if(m_pctrRadio[i][8]) m_pctrRadio[i][8]->Create("장애물 편집", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][9] = new CExButton(); if(m_pctrRadio[i][9]) m_pctrRadio[i][9]->Create("전장환경 좌표 초기화", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);

			//m_pctrRadio[i][0] = new CButton(); m_pctrRadio[i][0]->Create("기동편성", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][1] = new CButton(); m_pctrRadio[i][1]->Create("예속/배속부대 변경", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][2] = new CButton(); m_pctrRadio[i][2]->Create("통제권 변경", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][3] = new CButton(); m_pctrRadio[i][3]->Create("통제기동", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][4] = new CButton(); m_pctrRadio[i][4]->Create("통제물자변경", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][5] = new CButton(); m_pctrRadio[i][5]->Create("플랫폼 삭제", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][6] = new CButton(); m_pctrRadio[i][6]->Create("전장환경 초기화", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][7] = new CButton(); m_pctrRadio[i][7]->Create("전장환경 편집", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][8] = new CButton(); m_pctrRadio[i][8]->Create("장애물 초기화", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][9] = new CButton(); m_pctrRadio[i][9]->Create("장애물 편집", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][10] = new CButton(); m_pctrRadio[i][10]->Create("전장환경 좌표 초기화", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][11] = new CButton(); m_pctrRadio[i][11]->Create("플랫폼 재생성", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][12] = new CButton(); m_pctrRadio[i][12]->Create("통제관 기뢰부설", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][13] = new CButton(); m_pctrRadio[i][13]->Create("Side 변경", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][14] = new CButton(); m_pctrRadio[i][14]->Create("인공위성 정보 공유", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][15] = new CButton(); m_pctrRadio[i][15]->Create("통제 손상/복구", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			break;
		case 4:
			m_pctrRadio[i][0] = new CExButton(); if(m_pctrRadio[i][0]) m_pctrRadio[i][0]->Create("특수부대 침투 완료", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][1] = new CExButton(); if(m_pctrRadio[i][1]) m_pctrRadio[i][1]->Create("상륙작전 돌격 완료", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][2] = new CExButton(); if(m_pctrRadio[i][2]) m_pctrRadio[i][2]->Create("항공강습 완료", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][3] = new CExButton(); if(m_pctrRadio[i][3]) m_pctrRadio[i][3]->Create("특수부대 정찰 결과", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][4] = new CExButton(); if(m_pctrRadio[i][4]) m_pctrRadio[i][4]->Create("특수부대 장애물접촉", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][5] = new CExButton(); if(m_pctrRadio[i][5]) m_pctrRadio[i][5]->Create("특수부대 장애물 제거", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][6] = new CExButton(); if(m_pctrRadio[i][6]) m_pctrRadio[i][6]->Create("특수부대 수상표적 정찰", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][7] = new CExButton(); if(m_pctrRadio[i][7]) m_pctrRadio[i][7]->Create("특수부대 임무 실패", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][8] = new CExButton(); if(m_pctrRadio[i][8]) m_pctrRadio[i][8]->Create("기뢰부설 완료", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][9] = new CExButton(); if(m_pctrRadio[i][9]) m_pctrRadio[i][9]->Create("기뢰 발견", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][10] = new CExButton(); if(m_pctrRadio[i][10]) m_pctrRadio[i][10]->Create("기뢰원 탐색기동 완료", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][11] = new CExButton(); if(m_pctrRadio[i][11]) m_pctrRadio[i][11]->Create("기뢰 소해 완료", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);

			//m_pctrRadio[i][0] = new CButton(); m_pctrRadio[i][0]->Create("임무형작전 초기화", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][1] = new CButton(); m_pctrRadio[i][1]->Create("항공강습 계획", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][2] = new CButton(); m_pctrRadio[i][2]->Create("항공강습 계획 실시/중지", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][3] = new CButton(); m_pctrRadio[i][3]->Create("특수전 계획수립", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][4] = new CButton(); m_pctrRadio[i][4]->Create("특수전 계획취소", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][5] = new CButton(); m_pctrRadio[i][5]->Create("특수전 침투", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][6] = new CButton(); m_pctrRadio[i][6]->Create("특수전 탑재", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][7] = new CButton(); m_pctrRadio[i][7]->Create("특수전 장애물제거", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][8] = new CButton(); m_pctrRadio[i][8]->Create("특수전 계획수정", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][9] = new CButton(); m_pctrRadio[i][9]->Create("특수전 침투완료", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][10] = new CButton(); m_pctrRadio[i][10]->Create("특수부대정찰정보", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][11] = new CButton(); m_pctrRadio[i][11]->Create("상륙전 계획수립", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][12] = new CButton(); m_pctrRadio[i][12]->Create("상륙전 계획취소", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][13] = new CButton(); m_pctrRadio[i][13]->Create("상륙 돌격", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][14] = new CButton(); m_pctrRadio[i][14]->Create("상륙 탑재", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][15] = new CButton(); m_pctrRadio[i][15]->Create("상륙전 계획수정", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][16] = new CButton(); m_pctrRadio[i][16]->Create("상륙전 전투력설정", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][17] = new CButton(); m_pctrRadio[i][17]->Create("상륙전 돌격 완료", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][18] = new CButton(); m_pctrRadio[i][18]->Create("상륙연습돌격", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][19] = new CButton(); m_pctrRadio[i][19]->Create("기뢰소해", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][20] = new CButton(); m_pctrRadio[i][20]->Create("기뢰부설", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][21] = new CButton(); m_pctrRadio[i][21]->Create("기뢰탐색", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			//m_pctrRadio[i][22] = new CButton(); m_pctrRadio[i][22]->Create("기뢰구역정보", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			break;
		//case 5:
		//	m_pctrRadio[i][0] = new CButton(); m_pctrRadio[i][0]->Create("모의엔진 응답", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
		//	m_pctrRadio[i][1] = new CButton(); m_pctrRadio[i][1]->Create("세력초기화 EOF", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
		//	m_pctrRadio[i][2] = new CButton(); m_pctrRadio[i][2]->Create("저장 EOF", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
		//	m_pctrRadio[i][3] = new CButton(); m_pctrRadio[i][3]->Create("복구 EOF", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
		//	break;
		}

//		for(j=0; j<MAX_RADIOCOUNT; j++)
//		{
//			if(m_pctrRadio[i][j])
//			{
//				m_pctrRadio[i][j]->GetWindowRect(rt);
//				ScreenToClient(rt);
//				if(j < 12)
//				{
//					rt.left = rt.left + 10;
//					rt.top = rt.top + j * 20 + 30;
//				}
//				else
//				{
//					rt.top = rt.top + (j-11) * 20 + 30;
//					rt.left = rt.left + 240;
//				}
//				rt.right = rt.left + 200;
//				rt.bottom = rt.top + 14;
//
//				m_pctrRadio[i][j]->MoveWindow(rt);
////				m_pctrRadio[i][j]->EnableWindow(FALSE);
//				if(i == 0)
//					m_pctrRadio[i][j]->ShowWindow(SW_SHOW);
//				else
//					m_pctrRadio[i][j]->ShowWindow(SW_HIDE);
//			}
//		}

		for(j=0; j<MAX_RADIOCOUNT; j++)
		{
			if(m_pctrRadio[i][j] && m_pCHReceiverDlg->m_bRadio[i][j])
			{
				((CButton*)m_pctrRadio[i][j])->SetCheck(BST_CHECKED);
				m_pctrRadio[i][j]->m_Checked = TRUE;
			}
		}

		//switch(i)
		//{
		//case 0:
		//	for(j=0; j<MAX_RADIOCOUNT; j++)
		//		if(m_pctrRadio[i][j] && m_pParserTool->m_pMoveParser->m_bRadio[j])
		//		{
		//			((CButton*)m_pctrRadio[i][j])->SetCheck(BST_CHECKED);
		//			m_pctrRadio[i][j]->m_Checked = TRUE;
		//		}
		//	break;
		//case 1:
		//	for(j=0; j<MAX_RADIOCOUNT; j++)
		//		if(m_pctrRadio[i][j] && m_pParserTool->m_pCombatParser->m_bRadio[j])
		//		{
		//			((CButton*)m_pctrRadio[i][j])->SetCheck(BST_CHECKED);
		//			m_pctrRadio[i][j]->m_Checked = TRUE;
		//		}
		//	break;
		//case 2:
		//	for(j=0; j<MAX_RADIOCOUNT; j++)
		//		if(m_pctrRadio[i][j] && m_pParserTool->m_pControlPaser->m_bRadio[j])
		//		{
		//			((CButton*)m_pctrRadio[i][j])->SetCheck(BST_CHECKED);
		//			m_pctrRadio[i][j]->m_Checked = TRUE;
		//		}
		//	break;
		//}
	}

	OnTcnSelchangeFillterTab(NULL, NULL);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CFillterDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(nType == 0)
	{
		m_iDlgX = cx;
		m_iDlgY = cy;
	}
}

void CFillterDlg::OnTcnSelchangeFillterTab(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);

	int i, j, iSelTap;
	CRect rt;

	iSelTap = m_tabCtrl.GetCurSel();

	for(i=0; i<MAX_TAPCOUNT; i++)
	{
		for(j=0; j<MAX_RADIOCOUNT; j++)
		{
			if(m_pctrRadio[i][j])
			{
				if(i == iSelTap)
				{
//					m_pctrRadio[i][j]->GetWindowRect(rt);
//					ScreenToClient(rt);

					rt.left = rt.top = rt.right = rt.bottom = 10;
					rt.top = 20;
					if(j < 11)
					{
						rt.left = rt.left + 10;
						rt.top = rt.top + j * 20 + 30;
					}
					else
					{
						rt.top = rt.top + (j-11) * 20 + 30;
						rt.left = rt.left + 240;
					}
					rt.right = rt.left + 200;
					rt.bottom = rt.top + 14;

					m_pctrRadio[i][j]->MoveWindow(rt);
					m_pctrRadio[i][j]->ShowWindow(SW_SHOW);
				}
				else
				{
					rt.bottom = rt.top = rt.left = rt.right = 0;
					m_pctrRadio[i][j]->MoveWindow(rt);
					m_pctrRadio[i][j]->ShowWindow(SW_HIDE);
				}
			}
		}
	}

	//switch (iSelTap)
	//{
	//case 0:		// 기동
	//	break;
	//case 1:		// 탐지 식별
	//	break;
	//case 2:		// 교전 손상 평가
	//	break;
	//case 3:		// 전투 근무 지원
	//	break;
	//case 4:		// 지휘 통제
	//	break;
	//case 5:		// 성분 임무형 작전
	//	break;
	//case 6:		// 시스템
	//	break;
	//}
	if(pResult)
		*pResult = 0;
}

void CFillterDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	//int i, j;
	//RECT p1;
	//POINT p2 = point;
	//ClientToScreen(&p2);

	//CWnd *pcw = WindowFromPoint(p2);
	//for(i=0; i<MAX_TAPCOUNT; i++)
	//{
	//	for(j=0; j<MAX_RADIOCOUNT; j++)
	//	{
	//		if(m_pctrRadio[i][j])// && m_pctrRadio[i][j] == pcw)
	//		{
	//			m_pctrRadio[i][j]->GetWindowRect(&p1);
	//			ClientToScreen(&p1);
	//			TRACE("i=%d, j=%d\n",p1.left,p1.top);
	//			Invalidate();
	//		}
	//	}
	//}

	CDialog::OnLButtonUp(nFlags, point);
}

void CFillterDlg::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCheck();

	int i, j;
	FILE *fpp = NULL;
	fpp = fopen(DEV_FILLTERPATH, "wt+");
	if(fpp)
	{
		for(i=0; i<MAX_TAPCOUNT; i++)
		{
			for(j=0; j<MAX_RADIOCOUNT; j++)
			{
				putc(m_pCHReceiverDlg->m_bRadio[i][j], fpp);
			}
		}
		fclose(fpp);
	}

	OnOK();
}
