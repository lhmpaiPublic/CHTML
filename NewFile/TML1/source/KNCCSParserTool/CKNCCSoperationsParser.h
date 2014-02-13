#pragma once
// 
// 작성자		:	현진철
// 설  명			:	성분작전 GT 파싱 클래스
// 수정날짜		:	
// 수정내용		:	
//
#include <vector>
#include <string>
#include ".\baseparser.h"

#define MAX_RADIO_OPERATIONS	12

using namespace std;

// 성분작전 클래스
class CKNCCSoperationsParser : public CBaseParser
{
public:
	CKNCCSoperationsParser(void);							// 생성자
	~CKNCCSoperationsParser(void);							// 소멸자

	BOOL	SetParsingData(CPacket *pPacket);				// 파실할 데이터 설정
	void	SetWsIdNSide(CString strId, UINT pSide,UINT nGameType);								// 로그인 정보 설정
	void	SetCCHToKNCCSDlg(CCHToKNCCSDlg *pCCHToKNCCSDlg) { pCHToKNCCSDlg = pCCHToKNCCSDlg; }	// 메인 윈도우 설정

private:
	BOOL	Processing();		// 메세지에 따라 분기
	
	BOOL	Processing_3625();	//특수부대침투완료보고서	
	CString	ConversionString(CString value);	// 문자열에서 "_" 제거 함수

	BOOL	Processing_3645();	//상륙작전 돌격완료 보고서		
	BOOL	Processing_5601();	//항공강습완료보고서			
	BOOL	Processing_5621();	//특수부대정찰결과보고서			
	BOOL	Processing_5622();	//특수부대장애물접촉보고서			
	BOOL	Processing_5623();	//특수부대장애물제거완료보고서			
	BOOL	Processing_5625();	//특수부대 수상표적 정찰보고서	
	BOOL	Processing_5626();	//특수부대 임무실패보고서

	BOOL	Processing_5682();	//기뢰부설완료보고
	BOOL	Processing_5686();	//기뢰발견보고	
	BOOL	Processing_5687();	//기뢰탐색완료보고
	BOOL	Processing_5688();	//소해완료보고

	BOOL	Processing_CommonInfo();	//기뢰 공통 입력사항

protected:
	CString							m_strWSId;				// 아이디
	UINT							m_nSide;				// PW
	UINT							m_uGameType;			// 청, 홍군


private:
	void WriteErr_Log(CString Msg);							// 에러 내용 로그 파일에 저장

public:
	int	C3625;	//특수부대침투완료보고서	
	int	C3645;	//상륙작전 돌격완료 보고서		
	int	C5601;	//항공강습완료보고서			
	int	C5621;	//특수부대정찰결과보고서			
	int	C5622;	//특수부대장애물접촉보고서			
	int	C5623;	//특수부대장애물제거완료보고서			
	int	C5625;	//특수부대 수상표적 정찰보고서	
	int	C5626;	//특수부대 임무실패보고서
	int	C5682;	//기뢰부설완료보고서		
	int	C5686;	//기뢰탐색보고서		
	int	C5687;	//기뢰원탐색기동완료	
	int	C5688;	//기뢰소해완료

	// 카운트 초기화 함수
	void SetInitCount(void);
};
