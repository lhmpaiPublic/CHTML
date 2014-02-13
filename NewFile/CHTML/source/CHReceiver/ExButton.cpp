#include "StdAfx.h"
#include ".\exbutton.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CExButton::CExButton(void)
{
	m_Checked = FALSE;
}

CExButton::~CExButton(void)
{
}

BEGIN_MESSAGE_MAP(CExButton, CButton)
	//{{AFX_MSG_MAP(CExButton)
	ON_WM_LBUTTONUP()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

void CExButton::OnLButtonUp(UINT nFlags, CPoint point)
{
	SetCheck(m_Checked = m_Checked ? 0 : 1);
	CButton::OnLButtonUp(nFlags, point);
}