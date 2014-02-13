#pragma once
// 
// 작성자		:	현진철, 정광호
// 설  명		:	교전 GT 파싱 클래스
// 수정날짜		:	
// 수정내용		:	
//
#include <vector>
#include <string>
#include ".\baseparser.h"

#define MAX_RADIO_COMBAT	4

using namespace std;

// 교전 클래스
class CKNCCSCombatParser : public CBaseParser
{
public:
	CKNCCSCombatParser(void);					// 생성자
	~CKNCCSCombatParser(void);					// 소멸자

	BOOL	SetParsingData(CPacket *pPacket);	// 파실할 데이터 설정
	void	SetWsIdNSide(CString strId, UINT pSide,UINT nGameType);								// 로그인 정보 설정
	void	SetCCHToKNCCSDlg(CCHToKNCCSDlg *pCCHToKNCCSDlg) { pCHToKNCCSDlg = pCCHToKNCCSDlg; }	// 메인 윈도우 설정

private:
	BOOL	Processing();						// 메세지에 따라 분기
	BOOL	Processing_G310(UINT nSide);		//무장발사
	BOOL	Processing_G315();					//재장전
	BOOL	Processing_G321();					//객체생성
	BOOL	Processing_G322();					//객체이동
	BOOL	Processing_G323();					//객체삭제
	BOOL	Processing_5392();					//손상평가 보고서						

	BOOL Processing_CommonInfo();
	void TakeSupplyGoods(UINT ID, UINT GRP,char*, char*,UINT Pat_Type);	// 수급 플랫폼의 물품 보급 수량 체크 
protected:
	CString							m_strWSId;	// 아이디
	UINT							m_nSide;	// PW
	UINT							m_uGameType;// 청, 홍군
	// 초기화 파일이 총 몇개가 되어졌는지에 대한 카운트 숫자.
	UINT m_nInitCount;

public:
	// 현재 초기화 GT가 온 총 개수를 얻어오는 함수...
	UINT GeInitCount(void);
	// 초기화 GT 카운트 값 초기화
	void SetInitCount(void);
private:
	void WriteErr_Log(CString Msg);				// 에러 내용 로그 파일에 저장
public:
	int G310;//무장발사
	int G315;//재장전
	int G321;//객체생성
	int G322;//객체이동
	int G323;//객체삭제
	int	C5392;	//손상평가 보고서						
};
