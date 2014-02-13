#pragma once

class CKNCCSToCHDlg;

class CnmPacketQueue;

// CtmDistributeThread

// TCP/IP 통신 스레드 클래스
class CtmDistributeThread : public CWinThread
{
	DECLARE_DYNCREATE(CtmDistributeThread)

public:
	CtmDistributeThread();								// 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CtmDistributeThread();						// 소멸자
														
public:													
	virtual BOOL InitInstance();						// 초기 설정
	virtual int ExitInstance();							// 소멸전 클리어

///////////////////// public Interface User Function
public:
	// 분배해야할 Subscriber 설정
	void	SetSubscriber(CKNCCSToCHDlg* pMainView);

	void	SetQueue(CnmPacketQueue*	pQueue);		// 큐 설정
	BOOL	IsRun();									// 스레드가 살아있나 여부를 반환
														
private:												
	CKNCCSToCHDlg*		m_pMainView;					// 메인 윈도우
	CnmPacketQueue*		m_pQueue;						// 큐
														
	BOOL				m_bRun;							// 스레드가 살아 있나?
														
public:													
	BOOL				m_bStop;						// 스레드가 뭠췄나?
protected:												
	DECLARE_MESSAGE_MAP()								// 메세지 멥
public:													
	virtual int Run();									// 스레드 함수
};


