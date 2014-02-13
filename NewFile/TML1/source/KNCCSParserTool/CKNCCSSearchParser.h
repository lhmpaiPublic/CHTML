#pragma once
// 
// 작성자		:	현진철
// 설  명			:	탐지 GT 파싱 클래스
// 수정날짜		:	
// 수정내용		:	
//
#include <vector>
#include <string>
#include ".\baseparser.h"

using namespace std;

// 탐지 클래스
class CKNCCSSearchParser : public CBaseParser
{
public:
	CKNCCSSearchParser(void);								// 생성자
	~CKNCCSSearchParser(void);								// 소멸자

	void	SetWsIdNSide(CString strId, UINT pSide,UINT nGameType);								// 로그인 정보 설정
	BOOL	SetParsingData(CPacket *pPacket);				// 파실할 데이터 설정
	void	SetCCHToKNCCSDlg(CCHToKNCCSDlg *pCCHToKNCCSDlg) { pCHToKNCCSDlg = pCCHToKNCCSDlg; }	// 메인 윈도우 설정

private:
	BOOL	Processing();		// 메세지에 따라 분기

	BOOL	Processing_G231();	// 전파내용
	BOOL	Processing_G241();	// 전파 삭제 내용

protected:
	// 잠수함 게임어인 경우 이값에 따라 동일군 함정을 전시 비전시한다.(CItemConst::YES : 모두 잠함, NO : 한척이라도 부상시)
	int									m_nSubMode;			
	CString								m_strWSId;			// 아이디
	UINT								m_nSide;			// PW
	UINT								m_uGameType;		// 청, 홍군
	UINT								m_nInitCount;		// 총 GT에 대한 카운트 개수

public:
	// 초기화 GT 총 개수 얻기 함수
	UINT GetInitCount(void);
	// 초기화 GT 카운트 값 초기화
	void SetInitCount(void);
private:
	void WriteErr_Log(CString Msg);							// 에러 내용 로그 파일에 저장

public:
	int G231;	//전파내용
	int G241;	//전파삭제내용
};
