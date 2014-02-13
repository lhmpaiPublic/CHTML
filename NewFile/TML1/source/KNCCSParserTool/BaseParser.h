#pragma once

// 표적
#define M_CHA00001 "CHA00001"	// 표적생성
#define M_CHA00005 "CHA00005"	// 연동상태
#define M_CHA00999 "CHA00999"	// 표적삭제
// 작전
#define M_CHA03625	"CHA03625"	// 특수전침투완료
#define M_CHA03645	"CHA03645"	// 상륙전돌격완료
#define M_CHA05601	"CHA05601"	// 항공강습완료보고서
#define M_CHA05621	"CHA05621"	// 특수부대정찰결과보고서
#define M_CHA05622	"CHA05622"	// 특수부대장애물접촉보고서
#define M_CHA05623	"CHA05623"	// 특수부대장애물제거보고서
#define M_CHA05625	"CHA05625"	// 특수부대정찰보고서
#define M_CHA05626	"CHA05626"	// 특수부대암무실패보고서
#define M_CHA05682	"CHA05682"	// 기뢰부설완료보고
#define M_CHA05686	"CHA05686"	// 기뢰발견보고
#define M_CHA05687	"CHA05687"	// 기뢰탐색완료보고
#define M_CHA05688	"CHA05688"	// 소해완료보고
#define M_CHA05392	"CHA05392"	// 손상평가보고서
// 정보
#define M_CHA15392	"CHA15392"	// 적 생성
#define M_CHA25392	"CHA25392"	// 손상평가보고서
#define M_CHA35392	"CHA35392"	// 적 침몰
// 군수지원
#define M_CHCSS010	"CHCSS010"	// 무기현황
#define M_CHCSS011	"CHCSS011"	// 무기현황(공,수급)
#define M_CHCSS012	"CHCSS012"	// 무기현황(소비)
#define M_CHCSS020	"CHCSS020"	// 유류현황
#define M_CHCSS021	"CHCSS021"	// 유류현황(공,수급)
#define M_CHCSS022	"CHCSS022"	// 유류현황(소비)
#define M_CHCSS030	"CHCSS030"	// 인원현황 총
#define M_CHCSS040	"CHCSS040"	// 환자현황
// 탐지
#define M_CHA02231	"CHA02231"	// 전파내용
#define M_CHA02241	"CHA02241"	// 전파내용 삭제

#define M_CHCSS03S	"CHCSS03"	// 인원현황
#define M_CHCSS03A	"CHCSS03A"	// 인원 삭제

#define M_CHA02400	"CHA02400"	// 군수지원품목초기화
#define M_CHA02401	"CHA02401"	// 공급플랫폼(전근지_인사)
#define M_CHA02402	"CHA02402"	// 수급플랫폼(전근지_인사)
#define M_CHA02403	"CHA02403"	// 인원객체삭제
#define M_CHA02404	"CHA02404"	// 공급플랫폼(전근지_인사)
#define M_CHA02405	"CHA02405"	// 군수지원품목초기화
#define M_CHA02452	"CHA02452"	// 공급플랫폼군수물자(유류,탄약,수리부속)정보
#define M_CHA02455	"CHA02455"	// 입고정비완료
#define M_CHA02459	"CHA02459"	// 수급플랫폼군수물자(유류,탄약,수리부속)정보

#define M_CHA02516	"CHA02516"	// 전장환경 초기화 
#define M_CHA02518	"CHA02518"	// 장애물 초기화
#define M_CHA12518	"CHA12518"	// 장애물 삭제

#define M_CHA08920	"CHA08920"	// 시뮬타임

#define NEWLINECHAR	"\\n" //"\r\n"
#define USED_UNIT	1
#define UNUSED_UNIT	3
#define DELETE_UNIT 4

//총 일반 정보 출력하고 Content 갯수 0부터 시작	
#define	MaxLine 1
//일반정보를 출력하지 않은 최대 Content 갯수..
//0부터 시작
#define	MaxLineOne 1
//일반정보를 Content 8개 출력하고 난뒤(기동 공통사항 8 개)..		0부터 시작	
#define	MaxLineTwo 1

class CCHToKNCCSDlg;
class CDataBaseManager;
class CPacket;

class CCH232Data1001;
class CCH232Data0005;
class CCH232Data0999;

// 파싱 기본 클래스
class CBaseParser
{
public:
	CBaseParser(void);					// 생성자
	virtual ~CBaseParser(void);			// 소멸자

	double NotToMeter(double fNot);
	double FeetToMeter(double fFeet);

	// 표적 생성
	char* Parser1001(		   int pid,				//int		PLAT_ID			;	        // 플랫폼 식별자 인덱스 번호(플랫폼별 유니큐한 식별자)	0~99999		
							   int cl,				//   char	CLASS;   
							   int pt,				//   char	PLAT_TYPE;
							   int pc,				//   int	    PLAT_CLASS;
							   int pca,				//   int	    PLAT_CATE;
							   int ps,				//   int	    PLAT_STYL;
							   double sp,			//float	SPEED			;	        // 속력	34.557235	단위 m/s	
							   double co,			//float	COURSE			;	        // 침로(도)진북기준	316.399994		
							   double lo,			//float	LONGITUDE	 	;	        // 기동 목표 좌표 (경도)	127.38282		
							   double la,			//float	LATITUDE	 	;	        // 기동 목표 좌표 (위도)	37.068008		
							   int pb,				//int	    PLAT_BEHV	 	;	        // 플랫폼 태세		코드, 코드명 추가	
							   int pp,				//int	    PLAT_PWR	  	;	        // 전투력(%)	0~100		
							   int ev,				//int	    ENV_VALUE	 	;	        // MOPP 단계	0~4단계	코드, 코드명 추가	
							   double al,			//float	ALTITUDE	 	;	        // 심도(도)(feet) -> m(미터로 변환)	"함정:없음, 잠수함 :심도, 항공기 : 고도"	단뒤 m(미터)	
							   int bcr,				//int	    BAT_CHRG_RATE	;	        // 유류량(%)	"함정: 유류잔량(L), 잠수함 : 베터리 충전량(%), 항공기: 유류잔량(L)"		
							   char ds[15],			//char	DDDS_Symbol		[15];	    // 군대부호 심볼		
							   int nl,				//int	iNameLen;
							   char* pa);			//char *PAT_NAME;

	// 표적 삭제
	char* Parser0999(int pid, char* pa);

	// 연동 상태
	char* Parser0005(char cs);
public:
	CString strLog;					// 로그 출력용 변수
	CString strParser;				// 파싱 저장용 변수

	CCHToKNCCSDlg *pCHToKNCCSDlg;				// 메인 윈도우
	CDataBaseManager*		m_DbManager;
	CPacket*				m_pPacket;			// 파싱할 데이터

protected:
	/////////XML 관련/////////////
	CTime	m_strTime;
	CString	strParsing;
	
	void InitXml(char* m_nIdx);

	void AddReportBr();							//	줄바꿈 문자 추가
	void AddReportHr();							//	선 추가
	void AddReportHead();						//	"ConFidenCial" 추가
	void AddReportDate(CString value);		//	시간 추가
	void AddReportTitle(CString value);		//	보고서 제목 추가
	void AddContentTitle(CString value);		//	중간 제목 추가..
	void AddContent(CString value);			//  보고서 내용 추가
	void AddSubContent(CString value);			//  보고서 내용 추가

	void CloseXmL();
	
	void	WriteXml(CString value);		//	입력받은 문자를 파일에 쓴다.
	////////////////////////////////////*/

	CString GetTime(void);
	CString FindBaseName(const char *value);			// 영문명으로 받은 이름을 한글/영문 으로 반환한다.
	CString CalcDegree(double dLat_dLon, int iao = 3);
	/////////에러 로그 파일 작성
	void WriteErr_Log(CString Msg);
};
