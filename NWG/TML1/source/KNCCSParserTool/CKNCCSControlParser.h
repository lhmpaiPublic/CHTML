// 
// 작성자		:	현진철, 정광호
// 설  명		:	통제 GT 파싱 클래스
// 수정날짜		:	.09.15
// 수정내용		:	동일군은 View가 다르더라도 전시하도록 변경
//

#pragma once

#include ".\baseparser.h"

#define MAX_RADIO_CONTROL	6

class CBaseParser;

// 통제 클래스
class CKNCCSControlParser : public CBaseParser
{
public:
	CKNCCSControlParser(void);					// 생성자
	~CKNCCSControlParser(void);					// 소멸자

	BOOL	SetParsingData(CPacket *pPacket);	// 파실할 데이터 설정
	void	SetWsIdNSide(CString strId, UINT pSide,UINT nGameType);								// 로그인 정보 설정
	void	SetCCHToKNCCSDlg(CCHToKNCCSDlg *pCCHToKNCCSDlg) { pCHToKNCCSDlg = pCCHToKNCCSDlg; }	// 메인 윈도우 설정

private:
	BOOL	Processing();		// 메세지에 따라 분기

	BOOL	Processing_G514();//통제기동
	BOOL	Processing_G515();//통제보급
	BOOL	Processing_G516();//전장환경 초기화
	BOOL	Processing_G517();//전장환경 편집 
	BOOL	Processing_G518();//장애물 초기화
	BOOL	Processing_G519();//장애물 편집
	BOOL	Processing_G520();//구역좌표
	BOOL	Processing_G521();//기동 객체 삭제 .10.15
	BOOL	Processing_G522();//재생성
	BOOL	Processing_G529();// 통제손상및복구명령	.4.7

	void TakeSupplyGoods(UINT ID, UINT GRP,char*, char*,UINT Pat_Type);	// 수급 플랫폼의 물품 보급 수량 체크 

protected:
	CString					m_strWSId;	// 아이디
	UINT					m_nSide;	// PW
	UINT					m_uGameType;// 청, 홍군

private:
	void WriteErr_Log(CString Msg);		// 에러 내용 로그 파일에 저장

public:
	// 빌드 #1 기동, 삭재, 재생성
	int G514;//통제기동
	int G515;//통제보급
	int G516;//전장환경초기화
	int G517;//전장환경편집 
	int G518;//장애물초기화
	int G519;//장애물편집
	int G520;//구역좌표
	int G521;//기동객체삭제
	int G522;//재생성
	int G529;// 통제손상및복구명령

	// 카운트 초기화함수
	void SetInitCount(void);
};
