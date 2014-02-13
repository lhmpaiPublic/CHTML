#pragma once

#include "cha_edx.h"

// 표적 생성 정보 구조체
struct stCHA10001
{
	char	MessgegID		[8];	    // 메시지 ID	CHA00001		
	char	VALIDITY_TIME	[14];	    // 검출 시간	년월일시분초		
	int		PLAT_ID			;	        // 플랫폼 식별자 인덱스 번호(플랫폼별 유니큐한 식별자)	0~99999		
	char	PAT_NAME		[128];	    // 플랫폼 명	KDDH979	전술자료협의(char 6자리)	
	// * 2009.2.11, 조경춘
    char	CLASS;   
    char	PLAT_TYPE;
    int	    PLAT_CLASS;
    int	    PLAT_CATE;
    int	    PLAT_STYL;
	//
	float	SPEED			;	        // 속력	34.557235	단위 m/s	
	float	COURSE			;	        // 침로(도)진북기준	316.399994		
	float	LONGITUDE	 	;	        // 기동 목표 좌표 (경도)	127.38282		
	float	LATITUDE	 	;	        // 기동 목표 좌표 (위도)	37.068008		
	int	    PLAT_BEHV	 	;	        // 플랫폼 태세		코드, 코드명 추가	
	int	    PLAT_PWR	  	;	        // 전투력(%)	0~100		
	int	    ENV_VALUE	 	;	        // MOPP 단계	0~4단계	코드, 코드명 추가	
	float	ALTITUDE	 	;	        // 심도(도)(feet) -> m(미터로 변환)	"함정:없음, 잠수함 :심도, 항공기 : 고도"	단뒤 m(미터)	
	int	    BAT_CHRG_RATE	;	        // 유류량(%)	"함정: 유류잔량(L), 잠수함 : 베터리 충전량(%), 항공기: 유류잔량(L)"		
	char	DDDS_Symbol		[15];	    // 군대부호 심볼
};

// 표적 삭제 정보 구조체
struct stCHA10999
{
	char	MessgegID		[8];	        // 메시지 ID	CHA00999	
	char	VALIDITY_TIME	[14];			// 검출시간
	int		PLAT_ID			;	            // 대상 플랫폼 식별자 인덱스 번호	0~99999		
	char	PAT_NAME		[128];	        // 대상 플랫폼 명	KDDH979		
};

// 통신 메세지 기본 클래스
class CDataBase
{
public:
	// 표적 리스트 저장용
	std::vector<std::string> m_stdStr;

public:
	// 생성자
	CDataBase(void);
	// 소멸자
	virtual ~CDataBase(void);

	// 표적 리스트 저장용 클리어
	void ClearVecStr(void);
	// 현재 시간을 문자열로 변환
	void InputDateTime(char *chTime);
	// 현재 시간을 문자열로 변환
	CString InputDateTime(void);

	// 특정문자를 기준으로 문자열을 나눔
	void split(std::string& text, std::string separators);
	void split(char* text, CString separators);
	// CString의 replace기능
	void replacetext(std::string& strSamiHtml, LPCSTR szsrc, LPCSTR szdest);
};

// 표적 생성 통신 메세지 클래스
class CCH232Data1001 : public CDataBase
{
public:
	stCHA10001	stC1001;

	// 생성자
	CCH232Data1001(void);
	// 소멸자
	virtual ~CCH232Data1001(void);

	// Not를 Meter로 변환
	float NotToMeter(float fNot);
	// Feet를 Meter로 변환
	float FeetToMeter(float fFeet);
};

// 표적 삭제 통신 메세지 클래스
class CCH232Data0999 : public CDataBase
{
public:
	stCHA10999	stC0999;		// 표적삭제 메시지

	// 생성자
	CCH232Data0999(void);
	// 소멸자
	virtual ~CCH232Data0999(void);
};

// 연동 상태 통신 메세지 클래스
class CCH232Data0005
{
public:
	stCHA00005	stC0005;		// 청해 연동 상태 메시지

	// 생성자
	CCH232Data0005(void);
	// 소멸자
	virtual ~CCH232Data0005(void);
};
