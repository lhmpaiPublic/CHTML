#pragma once

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// 확장 콤보박스 클래스
class CExButton : public CButton
{
public:
	CExButton(void);				// 생성자
	virtual ~CExButton(void);		// 소멸자

	BOOL	m_Checked;				// 체크 여부 저장
protected:
	//{{AFX_MSG(CExButton)
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);	// 마우스 버튼 메세지 함수
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()			// 메세지 멥
};
//{{AFX_INSERT_LOCATION}}