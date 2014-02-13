#pragma once
// 
// 작성자		:	현진철
// 설  명			:	군수 GT 파싱 클래스
// 수정날짜		:	
// 수정내용		:	
//

#include ".\baseparser.h"

#define MAX_RADIO_MUNITION	9

// 군수 클래스
class CKNCCSMunitionParser : public CBaseParser
{
public:
	CKNCCSMunitionParser(void);							// 생성자
	~CKNCCSMunitionParser(void);						// 소멸자

	void	SetWsIdNSide(CString strId, UINT pSide,UINT nGameType);								// 로그인 정보 설정
	BOOL	SetParsingData(CPacket *pPacket);			// 파실할 데이터 설정
	void	SetCCHToKNCCSDlg(CCHToKNCCSDlg *pCCHToKNCCSDlg) { pCHToKNCCSDlg = pCCHToKNCCSDlg; }	// 메인 윈도우 설정

private:
	BOOL	Processing();			// 메세지에 따라 분기
	
	BOOL	Processing_G400();		//군수품 초기화
	BOOL	Processing_G401();		//인원공급
	BOOL	Processing_G402();		//인원수급
	BOOL	Processing_G403();		//생존자 객체삭제
	BOOL	Processing_G405();		//인원초기화
	BOOL	Processing_G452();		//공급플랫폼군수물자정보
	BOOL	Processing_G459();		//수급플랫폼군수물자정보

protected:
	CString							m_strWSId;						// 아이디
	UINT								m_nSide;					// PW
	UINT								m_uGameType;				// 청, 홍군
	UINT								m_nInitCount;				// 총 GT 개수를 저장하는 변수....

	// 물품 보급함수	
	void _SupplyGoods(
							UINT Platf_ID,		//플랫폼 아이디
							UINT GRP,			//그릅코드
							CString strId,		//이름
							UINT Type,			//타입
							UINT TakeCount,	//수급
							UINT GiveCount,	//공급
							UINT NowCount,	//현재량
							UINT MaxCount,	//최초수량
							UINT StorageNum,	//인가저장량
							UINT Pat_Type		//군수품 종류
							);
	//	인원 초기화
	void _SupplyPerson(
							UINT OrderID,
							UINT ID,					//플랫폼 아이디
							UINT BaseSector,		//기지구역번호
							UINT pstr,				//이름(종류)
							UINT nCount,			//현재량
							UINT nMaxCount,		//최초수량
							UINT Pat_Type			//군수품 종류
							);


	void GiveSupplyGoods(UINT Platf_ID, UINT GRP, char* strId, char*,char*,char*,UINT Pat_Type);		// 공급 플랫폼의 물품 보급 수량 체크 
	void TakeSupplyGoods(UINT ID, UINT GRP, CString strId,  int now,int take,int give,UINT Pat_Type); // 수급 플랫폼의 물품 보급 수량 체크 
public:
	// 총 GT 개수를 얻는 함수....
	UINT GetInitCount(void);				
	// 초기화 GT 카운트 값 초기화
	void SetInitCount(void);
private:
	void WriteErr_Log(CString Msg);				// 에러 내용 로그 파일에 저장

public:
	int G400;		//군수품초기화
	int G401;		//인원공급
	int G402;		//인원수급
	int G403;		//생존자객체삭제
	int G405;		//인원초기화
	int G452;		//공급플랫폼군수물자정보
	int G459;		//수급플랫폼군수물자정보
};

