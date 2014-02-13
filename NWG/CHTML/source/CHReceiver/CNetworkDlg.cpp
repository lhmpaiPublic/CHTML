// CNetworkDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CHReceiver.h"
#include "CNetworkDlg.h"
#include ".\cnetworkdlg.h"

#include "CHReceiverDlg.h"


// CCNetworkDlg 대화 상자입니다.

IMPLEMENT_DYNCREATE(CCNetworkDlg, CDialog)

CCNetworkDlg::CCNetworkDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCNetworkDlg::IDD, pParent)
	, m_dwIPAddress(0)
	, m_iPort(0)
	, m_iReNewPort(0)
	, m_iServerPort(0)
	, m_dwServerIp(0)
	, m_iClientPort(0)
	, m_dwClientIp(0)
{
	pCwnd = (CCHReceiverDlg*)pParent;
}

CCNetworkDlg::~CCNetworkDlg()
{
}

void CCNetworkDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_IPAddress(pDX, IDC_IPADDRESS, m_dwIPAddress);
	DDX_IPAddress(pDX, IDC_IPADDRESS2, m_dwServerIp);
	DDX_Text(pDX, IDC_EDIT_PORT, m_iPort);
	DDX_Text(pDX, IDC_EDIT_PORT2, m_iReNewPort);
	DDX_Text(pDX, IDC_EDIT_PORT3, m_iServerPort);
	DDX_Text(pDX, IDC_EDIT_PORT4, m_iClientPort);
	DDX_IPAddress(pDX, IDC_IPADDRESS3, m_dwClientIp);
}

BOOL CCNetworkDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CEdit* pEdt = (CEdit*)GetDlgItem(IDC_IPADDRESS);
	pEdt->SetFocus();

	return FALSE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

BEGIN_MESSAGE_MAP(CCNetworkDlg, CDialog)
	ON_BN_CLICKED(IDOK, OnButtonOK)
	ON_BN_CLICKED(IDCANCEL, OnButtonCancel)
END_MESSAGE_MAP()

// CCNetworkDlg 메시지 처리기입니다.
void CCNetworkDlg::OnButtonOK()
{
	OnOK();
}

void CCNetworkDlg::OnButtonCancel()
{
	OnCancel();
}
