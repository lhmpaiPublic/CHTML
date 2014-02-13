// PacketQueue.h: interface for the CPacketQueue class.
//
//////////////////////////////////////////////////////////////////////

#pragma once

//#include <windows.h>
#include <queue>

class CtmDistributeThread;

// 큐 클래스
class CnmPacketQueue  
{
public:
	CnmPacketQueue();									// 생성자
	virtual ~CnmPacketQueue();							// 소멸자
	int		GetSize();									// 큐 사이즈 반환
	bool	IsEmpty();									// 큐가 비었는지
	void	Push(char* pSrc, int nSize);				// 큐에서 추출
	void	Push232(char* pSrc, int nSize);				// RS232형식으로 큐에서 추출
	char*	Pop();										// 큐에 삽입
	void	ClearQueue(void);							// 큐 클리어
	void	LoadFile(void);								// 파일을 읽어 큐에 삽입
														
	void	SetThread(CtmDistributeThread* pThread);	// 스레드 설정
														
	static void	Release(char *pData);					// 데이터 삭제
														
	int		iCount;										// 큐의 갯수 저장 변수
														
private:												
	CRITICAL_SECTION		m_cs;						// 중첩 실행 방지
	std::queue<char*> m_packetQueue;					// MFC 큐 std 변수
	CtmDistributeThread*	m_pThread;					// 스레드 컨트롤 포인터 변수
};
