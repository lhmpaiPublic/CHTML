
// * 2009.2.11, 조경춘, 2009-02-11 11:24:01 이영수 책임 메일 반영
// * 2009.2.11, 조경춘, 20090210 17:31 이영수 책임 메일 반영
// * 2009.2.6, 조경춘, 초안

#pragma pack(push,1)

typedef struct stCHACOMMON {
    char	MessgegID		[8];
} stCHACOMMON;

struct stCHA00001 {			// 청해표적메시지				
	char	MessgegID		[8];	    // 메시지 ID	CHA00001		
	char	VALIDITY_TIME	[14];	    // 검출 시간	년월일시분초		
	int		PLAT_ID			;	        // 플랫폼 식별자 인덱스 번호(플랫폼별 유니큐한 식별자)	0~99999		
	char	PAT_NAME		[6];	    // 플랫폼 명	KDDH979	전술자료협의(char 6자리)	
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
								         
struct stCHA00999 {			// 표적삭제 메시지				
	char	MessgegID		[8];	        // 메시지 ID	CHA00999	
	char	VALIDITY_TIME	[14];			// 검출시간
	int		PLAT_ID			;	            // 대상 플랫폼 식별자 인덱스 번호	0~99999		
	char	PAT_NAME		[6];	        // 대상 플랫폼 명	KDDH979		
};			 					         
								        
struct stCHA00005 {			// 청해 연동 상태 메시지				
	char	MessgegID		[8];		    // 메시지 ID	CHA00005		
	char	CH_STATE		[1];		    // 청해연동 상태정보	"1 : 연동 정상, 0 : 연동 두절 상태"		
};	

#pragma pack(pop)