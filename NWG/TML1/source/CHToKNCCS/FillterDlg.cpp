// Fillt	erDlg.cpp : 구현 파일입니다.
//
#include "stdafx.h"
#include "CHToKNCCS.h"
#include "FillterDlg.h"
#include ".\fillterdlg.h"
#include ".\chtoknccsdlg.h"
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
	m_pCHToKNCCSDlg = (CCHToKNCCSDlg*)pParent;
	m_pParserTool = ((CCHToKNCCSDlg*)pParent)->GetParserTool();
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
				m_pCHToKNCCSDlg->m_bRadio[i][j] = m_pctrRadio[i][j]->m_Checked;
	}
}

// CFillterDlg 메시지 처리기입니다.
BOOL CFillterDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	int i=0, j;

	i = 0;
	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	m_tabCtrl.InsertItem(i++, _T("기동  "));
	m_tabCtrl.InsertItem(i++, _T("교전 손상 평가"));
	m_tabCtrl.InsertItem(i++, _T("전투 근무 지원"));
	m_tabCtrl.InsertItem(i++, _T("지휘 통제  "));
	m_tabCtrl.InsertItem(i++, _T("성분 임무형 작전"));
	m_tabCtrl.Invalidate();

	int iID = RADIO_ID;
	CRect rt;
	for(i=0; i<MAX_TAPCOUNT; i++)
	{
		for(j=0; j<MAX_RADIOCOUNT; j++)
		{
			m_pctrRadio[i][j] = NULL;
		}

		iID = RADIO_ID + i*MAX_RADIOCOUNT;

		switch(i) // 빌드 2 번호 순으로 나열할것!!! 필히!!! 아래소스는 참고용
		{
		case 0:
			m_pctrRadio[i][0] = new CExButton(); if(m_pctrRadio[i][0]) m_pctrRadio[i][0]->Create("플랫폼 초기화", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][1] = new CExButton(); if(m_pctrRadio[i][1]) m_pctrRadio[i][1]->Create("기동", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			break;
		case 1:
			m_pctrRadio[i][0] = new CExButton(); if(m_pctrRadio[i][0]) m_pctrRadio[i][0]->Create("무장 발사", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][1] = new CExButton(); if(m_pctrRadio[i][1]) m_pctrRadio[i][1]->Create("재장전", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][2] = new CExButton(); if(m_pctrRadio[i][2]) m_pctrRadio[i][2]->Create("기동무장 생성", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][3] = new CExButton(); if(m_pctrRadio[i][3]) m_pctrRadio[i][3]->Create("기동무장 기동", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][4] = new CExButton(); if(m_pctrRadio[i][4]) m_pctrRadio[i][4]->Create("기동무장 삭제", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
			m_pctrRadio[i][5] = new CExButton(); if(m_pctrRadio[i][5]) m_pctrRadio[i][5]->Create("손상평가 보고서", WS_CHILD|WS_VISIBLE|BS_CHECKBOX, CRect(10,10,10,10), this, iID++);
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
			break;
		}

		for(j=0; j<MAX_RADIOCOUNT; j++)
		{
			if(m_pctrRadio[i][j] && m_pCHToKNCCSDlg->m_bRadio[i][j])
			{
				((CButton*)m_pctrRadio[i][j])->SetCheck(BST_CHECKED);
				m_pctrRadio[i][j]->m_Checked = TRUE;
			}
		}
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

	if(pResult)
		*pResult = 0;
}

void CFillterDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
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
				putc(m_pCHToKNCCSDlg->m_bRadio[i][j], fpp);
			}
		}
		fclose(fpp);
	}

	OnOK();
}
