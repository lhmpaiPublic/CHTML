// CNetworkDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "KNCCSToCH.h"
#include "CNetworkDlg.h"
#include ".\cnetworkdlg.h"

#include "KNCCSToCHDlg.h"


// CCNetworkDlg 대화 상자입니다.

IMPLEMENT_DYNCREATE(CCNetworkDlg, CDialog)

CCNetworkDlg::CCNetworkDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCNetworkDlg::IDD, pParent)
	, m_dwIPAddress(0)
	, m_iPort(0)
	, m_iReNewPort(0)
{
	pCwnd = (CKNCCSToCHDlg*)pParent;
}

CCNetworkDlg::~CCNetworkDlg()
{
}

void CCNetworkDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO1, m_ctrPortNo);
	DDX_Control(pDX, IDC_COMBO2, m_ctrBaudRate);
	DDX_Control(pDX, IDC_COMBO3, m_ctrParity);
	DDX_Control(pDX, IDC_COMBO4, m_ctrDataBit);
	DDX_Control(pDX, IDC_COMBO5, m_ctrStopBit);
	DDX_IPAddress(pDX, IDC_IPADDRESS, m_dwIPAddress);
	DDX_Text(pDX, IDC_EDIT_PORT, m_iPort);
	DDX_Text(pDX, IDC_EDIT_PORT2, m_iReNewPort);
	DDX_Control(pDX, IDC_IPADDRESS, ctrIPAddress);
	DDX_Control(pDX, IDC_CHECK_LOG, m_ctrLog);
	DDX_Control(pDX, IDC_CHECK_LIST, m_ctrList);
}

BOOL CCNetworkDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CComboBox* combo[5];

	combo[0] = &m_ctrPortNo;
	combo[1] = &m_ctrBaudRate;
	combo[2] = &m_ctrParity;
	combo[3] = &m_ctrDataBit;
	combo[4] = &m_ctrStopBit;

	SearchPort();

	if(pCwnd->m_strPortNo.IsEmpty())
	{
		combo[0]->GetLBText(0, m_strPortNo);
		pCwnd->m_strPortNo = m_strPortNo;
	}
	else
		m_strPortNo = pCwnd->m_strPortNo;
	combo[0]->SelectString(0, m_strPortNo);

	if(pCwnd->m_strBaudRate.IsEmpty())
	{
		m_strBaudRate = "115200";
		pCwnd->m_strBaudRate = m_strBaudRate;
	}
	else
		m_strBaudRate = pCwnd->m_strBaudRate;
	combo[1]->SelectString(0, m_strBaudRate);
		
	if(pCwnd->m_strParity.IsEmpty())
	{
		m_strParity = "None";
		pCwnd->m_strParity = m_strParity;
	}
	else
		m_strParity = pCwnd->m_strParity;
	combo[2]->SelectString(0, m_strParity);
		
	if(pCwnd->m_strDataBit.IsEmpty())
	{
		m_strDataBit = "8 Bit";
		pCwnd->m_strDataBit = m_strDataBit;
	}
	else
		m_strDataBit = pCwnd->m_strDataBit;
	combo[3]->SelectString(0, m_strDataBit);
		
	if(pCwnd->m_strStopBit.IsEmpty())
	{
		m_strStopBit = "1 Bit";
		pCwnd->m_strStopBit = m_strStopBit;
	}
	else
		m_strStopBit = pCwnd->m_strStopBit;
	combo[4]->SelectString(0, m_strStopBit);

	CRect rt[5];
	for(int i=0; i<5; i++) 
	{
		combo[i]->GetWindowRect(rt[i]);
		ScreenToClient(rt[i]);
		rt[i].bottom = rt[i].bottom + (rt[i].bottom - rt[i].top) * combo[i]->GetCount();
		combo[i]->MoveWindow(rt[i]);
		combo[i]->SetFocus();
	}
	m_Check_Log = pCwnd->m_Check_Log;
	m_ctrLog.SetCheck(m_Check_Log);

	m_Check_List = pCwnd->m_Check_List;
	m_ctrList.SetCheck(m_Check_List);

	CEdit* pEdt = (CEdit*)GetDlgItem(IDC_IPADDRESS);
	pEdt->SetFocus();

	return FALSE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

BEGIN_MESSAGE_MAP(CCNetworkDlg, CDialog)
	ON_CBN_SELCHANGE(IDC_COMBO1, OnCbnSelchangeCombo1)
	ON_CBN_SELCHANGE(IDC_COMBO2, OnCbnSelchangeCombo2)
	ON_CBN_SELCHANGE(IDC_COMBO3, OnCbnSelchangeCombo3)
	ON_CBN_SELCHANGE(IDC_COMBO4, OnCbnSelchangeCombo4)
	ON_CBN_SELCHANGE(IDC_COMBO5, OnCbnSelchangeCombo5)

	ON_BN_CLICKED(IDOK, OnButtonOK)
	ON_BN_CLICKED(IDCANCEL, OnButtonCancel)
	ON_BN_CLICKED(IDC_CHECK_LOG, &CCNetworkDlg::OnBnClickedCheckLog)
	ON_BN_CLICKED(IDC_CHECK_LIST, &CCNetworkDlg::OnBnClickedCheckList)
END_MESSAGE_MAP()

// 현재 시스템의 시리얼포트(Com port) 조회하기
void CCNetworkDlg::SearchPort(void)
{
	HKEY h_CommKey;
	LONG Reg_Ret;
	DWORD Size = MAX_PATH;
	char i_str[MAX_PATH];

	Reg_Ret = RegOpenKeyEx(HKEY_LOCAL_MACHINE,"HARDWARE\\DEVICEMAP\\SERIALCOMM", 0, KEY_READ | KEY_QUERY_VALUE, &h_CommKey);
	//레지스트리..

	if(Reg_Ret == ERROR_SUCCESS)
	{
		char szBuffer[256];
		DWORD dwType, dwSize = MAX_PATH;
		for(int i = 0; Reg_Ret == ERROR_SUCCESS; i++)
		{
			Reg_Ret = RegEnumValue(h_CommKey, i, i_str, &Size, NULL, NULL, NULL, NULL);
			if(Reg_Ret == ERROR_SUCCESS)
			{
				RegQueryValueEx(h_CommKey, i_str, 0, &dwType, (LPBYTE)szBuffer, &dwSize);
				m_ctrPortNo.AddString(szBuffer);  // 콤보 박스에 레지스트리 내용 추가(여기서는 COM PORT)
				//하위 레지스트리 값을 얻을 수 있음. 
			}
			Size = MAX_PATH;
		}
	}
	RegCloseKey(h_CommKey);
}

// CCNetworkDlg 메시지 처리기입니다.
void CCNetworkDlg::OnButtonOK()
{
	pCwnd->m_strPortNo = m_strPortNo;
	pCwnd->m_strBaudRate = m_strBaudRate;
	pCwnd->m_strParity = m_strParity;
	pCwnd->m_strDataBit = m_strDataBit;
	pCwnd->m_strStopBit = m_strStopBit;
	pCwnd->m_Check_Log = m_Check_Log;
	pCwnd->m_Check_List = m_Check_List;

	OnOK();
}

void CCNetworkDlg::OnButtonCancel()
{
	OnCancel();
}

void CCNetworkDlg::OnCbnSelchangeCombo1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_ctrPortNo.GetLBText(m_ctrPortNo.GetCurSel(), m_strPortNo);
}

void CCNetworkDlg::OnCbnSelchangeCombo2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_ctrBaudRate.GetLBText(m_ctrBaudRate.GetCurSel(), m_strBaudRate);
}
void CCNetworkDlg::OnCbnSelchangeCombo3()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_ctrParity.GetLBText(m_ctrParity.GetCurSel(), m_strParity);
}
void CCNetworkDlg::OnCbnSelchangeCombo4()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_ctrDataBit.GetLBText(m_ctrDataBit.GetCurSel(), m_strDataBit);
}
void CCNetworkDlg::OnCbnSelchangeCombo5()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_ctrStopBit.GetLBText(m_ctrStopBit.GetCurSel(), m_strStopBit);
}
void CCNetworkDlg::OnBnClickedCheckLog()
{
	// TODO: Add your control notification handler code here
	m_Check_Log = m_ctrLog.GetCheck();
}

void CCNetworkDlg::OnBnClickedCheckList()
{
	// TODO: Add your control notification handler code here
	m_Check_List = m_ctrList.GetCheck();
}
