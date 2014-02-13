// 
// 작성자		:	현진철
// 설  명			:	기동 GT 파싱 클래스
// 수정날짜		:	.09.15
// 수정내용		:	동일군은 View가 다르더라도 전시하도록 변경
//

#pragma once

#include ".\baseparser.h"

#define MAX_RADIO_MOVE	2

// 기동 클래스
class CKNCCSMoveParser : public CBaseParser
{
public:
	CKNCCSMoveParser(void);						// 생성자
	~CKNCCSMoveParser(void);					// 소멸자

	BOOL	SetParsingData(CPacket *pPacket);	// 파실할 데이터 설정
	void	SetWsIdNSide(CString strId, UINT pSide,UINT nGameType);								// 로그인 정보 설정
	void	SetCCHToKNCCSDlg(CCHToKNCCSDlg *pCCHToKNCCSDlg) { pCHToKNCCSDlg = pCCHToKNCCSDlg; }	// 메인 윈도우 설정

private:
	BOOL	Processing();						// 메세지에 따라 분기
	BOOL	Processing_G100();					//기동플랫폼 초기화
	BOOL	Processing_G110();					//귀환	또는 기동
	BOOL	Processing_3114();		//입항 완료 보고서
	BOOL	Processing_3115();		//착륙(복귀)완료 보고서

protected:
	CString							m_strWSId;		// 아이디
	UINT							m_nSide;		// PW
	UINT							m_uGameType;	// 청, 홍군

	// 플랫폼 초기화 GT 총 개수
	UINT m_nInitCount;

public:
	// 현재 기동 GT 패킷 양 에 대한 개수를 얻는다...
	UINT GetInitCount(void);
	// 초기화 GT 카운트 값 초기화
	void SetInitCount(void);
private:
	void WriteErr_Log(CString Msg);					// 에러 내용 로그 파일에 저장

public:
	int G100;	//기동플랫폼 초기화
	int G110;	//귀환	또는 기동
	int	C3114;		//입항 완료 보고서
	int	C3115;		//착륙(복귀)완료 보고서
};
