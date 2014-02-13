// CtmLogInDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "KNCCSToCH.h"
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
//	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()

void CtmLogInDlg::TestFunction()
{
//	CFile file;
//	file.Open(m_strFile,CFile::modeCreate|CFile::modeWrite);
//	CArchive ar(&file,CArchive::store);
//
//	ar << 13;
//	CString strID, strPass,strSN;
//	strSN = "0000000";
//	strID = "000001";// 통제관 모드...
//	strPass = "test";
//	ar << strSN << strID << strPass << TRACK_CONTROLMANAGER << CItemConst::GREEN;
//
//	strSN = "0100000";
//	strID = "010001";// 통제관 모드...
//	strPass = "test";
//	ar << strSN << strID << strPass << TRACK_CONTROLMANAGER << CItemConst::GREEN;
//
//	strSN = "0200000";
//	strID = "020001";// 통제관 모드...
//	strPass = "test";
//	ar << strSN << strID << strPass << TRACK_CONTROLMANAGER << CItemConst::GREEN;
//
//	strSN = "6000001";
//	strID = "600001";// 통제관 모드...
//	ar << strSN << strID << strPass << TRACK_CONTROLMANAGER << CItemConst::GREEN;
//
//	strSN = "1100000";
//	strID = "110001";// 수상함#1
//	ar << strSN << strID << strPass << TRACK_SHIP << CItemConst::BLUE;
//
//	strSN = "1110301";
//	strID = "110301";// 수상함#2
//	ar << strSN << strID << strPass << TRACK_SHIP << CItemConst::BLUE;
//
//	strSN = "1200000";
//	strID = "120001";// 잠수함
//	ar << strSN << strID << strPass << TRACK_SUBMARINE << CItemConst::BLUE;
//
//	strSN = "1210201";
//	strID = "120201";// 항공기
//	ar << strSN << strID << strPass << TRACK_AIRCRAFT << CItemConst::BLUE;
//
//	strSN = "1210301";
//	strID = "120301";// 기지
//	ar << strSN << strID << strPass << TRACK_SHOREBASE << CItemConst::BLUE;
//
//	strSN = "2100001";
//	strID = "210001";// 수상함
//	ar << strSN << strID << strPass << TRACK_SHIP << CItemConst::RED;
//
//	strSN = "2100101";
//	strID = "210101";// 수상함
//	ar << strSN << strID << strPass << TRACK_SHIP << CItemConst::RED;
//
//	strSN = "2110201";
//	strID = "210201";// 항공기
//	ar << strSN << strID << strPass << TRACK_AIRCRAFT << CItemConst::RED;
//
//	strSN = "2110202";
//	strID = "210202";// 잠수함
//	ar << strSN << strID << strPass << TRACK_SUBMARINE << CItemConst::RED;
//
//	strSN = "2110301";
//	strID = "210301";// 육상기지
//	ar << strSN << strID << strPass << TRACK_SHOREBASE << CItemConst::RED;
//
////
////
////	strID = "WS002";
////	ar << strID << strPass << TRACK_SHIP << CItemConst::RED;
////
////	strID = "WS003";
////	ar << strID << strPass << TRACK_SUBMARINE << CItemConst::BLUE;
////	strID = "WS004";
////	ar << strID << strPass << TRACK_SUBMARINE << CItemConst::RED;
////	strID = "WS005";
////	ar << strID << strPass << TRACK_AIRCRAFT << CItemConst::BLUE;
////	strID = "WS006";
////	ar << strID << strPass << TRACK_AIRCRAFT << CItemConst::RED;
////	strID = "WS007";
////	ar << strID << strPass << TRACK_SHOREBASE << CItemConst::BLUE;
////	strID = "WS008";
////	ar << strID << strPass << TRACK_SHOREBASE << CItemConst::RED;
////
//////*/
////	strID = "WS009";
////	ar << strID << strPass << TRACK_CONTROLMANAGER << CItemConst::GREEN;
//
//	ar.Close();
//	file.Close();
}
/**/

// CtmLogInDlg 메시지 처리기입니다.
BOOL CtmLogInDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CEdit* pEdt = (CEdit*)GetDlgItem(IDC_MAIN_SN);
	pEdt->SetFocus();
	//TestFunction();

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
