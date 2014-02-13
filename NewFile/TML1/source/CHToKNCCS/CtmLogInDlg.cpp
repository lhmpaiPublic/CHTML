// CtmLogInDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CHToKNCCS.h"
#include "CtmLogInDlg.h"
#include ".\ctmlogindlg.h"

// CtmLogInDlg 대화 상자입니다.
IMPLEMENT_DYNAMIC(CtmLogInDlg, CDialog)
CtmLogInDlg::CtmLogInDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CtmLogInDlg::IDD, pParent)
	, m_strID(_T(""))
	, m_strPassWord(_T("test"))
	, m_strSN(_T(""))
{
	m_bLinkLogin = FALSE;
}

CtmLogInDlg::~CtmLogInDlg()
{
}

BOOL CtmLogInDlg::CheckLogIn()
{
	BOOL bRet = FALSE;
	char chTmp = ((LPSTR)(LPCTSTR)m_strID)[0];

	if(::atoi(&chTmp) == CItemConst::BLUE)
	{	
		m_nSide = CItemConst::BLUE;
		m_nType = CItemConst::BLUE;

		bRet = TRUE;
	}
	else if(::atoi(&chTmp) == CItemConst::GREEN)
	{
		m_nSide = CItemConst::GREEN;
		m_nType = CItemConst::GREEN;

		bRet = TRUE;
	}
	else if(::atoi(&chTmp) == CItemConst::RED)
	{
		m_nSide = CItemConst::RED;
		m_nType = CItemConst::RED;

		bRet = TRUE;
	}

	return bRet;
}

void CtmLogInDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_MAIN_SN, m_strSN);
	DDX_Text(pDX, IDC_MAIN_ID, m_strID);
	DDX_Text(pDX, IDC_MAIN_PASSWORD, m_strPassWord);
}

BEGIN_MESSAGE_MAP(CtmLogInDlg, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, OnBnClickedCancel)
END_MESSAGE_MAP()

void CtmLogInDlg::TestFunction()
{
}
/**/

// CtmLogInDlg 메시지 처리기입니다.
BOOL CtmLogInDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CEdit* pEdt = (CEdit*)GetDlgItem(IDC_MAIN_SN);
	pEdt->SetFocus();

	return FALSE;  
}

void CtmLogInDlg::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);

	if(m_strSN.IsEmpty())
	{
		AfxMessageBox("SN을 입력하십시요!", MB_ICONINFORMATION);
		GetDlgItem(IDC_MAIN_SN)->SetFocus();
		UpdateData(FALSE);
		return;
	}
	if(m_strID.IsEmpty())
	{
		AfxMessageBox("W/S. NO를 입력하십시요!", MB_ICONINFORMATION);
		GetDlgItem(IDC_MAIN_ID)->SetFocus();
		UpdateData(FALSE);
		return;
	}

	if(!CheckLogIn())
	{
		AfxMessageBox("ID나 PASSWORD가 잘못 입력되었습니다.");
		UpdateData(FALSE);
		return;
	}

	UpdateData(FALSE);

	OnOK();
}

void CtmLogInDlg::OnBnClickedCancel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	OnCancel();
}
