#ifndef _CITEMCONST_H_
#define _CITEMCONST_H_

class CItemConst {

public :

		// 기동및 탑재 객체.
	enum TObjectType {

		// 기동 및 탑재 객체.
		SHIP=1,
		SUBMARINE=2,
		VEHICLE=3,
		AIRCRAFT=4,
		BASE=5,
		UNIT=6,        // 0517 이태경 추가

		MANEUVER=7,// 연동용 변수....
		SURVIVOR=8,		// 2004.09.22 
// 탐지장비. 2004.05.25 YSJ
        SONAR=14,
		SONOLAUNCHER=15,   // 2004.07.14 YSJ
        SONOBUOY=46,       // 2004.07.14 YSJ
        SONOZONE=47,       // 2004.07.14 YSJ
		SUS=48,			   // 2004.08.03 이성제
		WATERVOICE=49,	   // 2004.08.06 이성제
	    CHAFFLAUNCHER=50,  // 2004.10.12 YSJ
        DECOY=51,          // 2004.10.12 YSJ
        CHAFF=52,          // 2004.10.12 YSJ
        ES=18,
        RADAR=19,
        IFFQUESTION=45,
        IFFANSWER=44,
        MAD=29,
        ISAR=106,
        VISUAL=107,
        EA=34,
        EMCON=110,
        IRDS=111,    // 2004.05.10 YSJ
		DATUM=112,//데이텀 탐지 2004년 09월 22일

		// 무장장비. 이보영 2004.06.04 정리 수정
		MISSILE = 17,             // 미사일
		GUN = 20,               // 함포 포대
		TORPEDO = 26,             // 어뢰
		AIRGUN = 30,            // 기총 
		ROCKET = 31,            // 로켓 발사대
		BOMB = 32,              // 폭탄 발사대
		DEPTH = 33,             // 폭뢰 탄(기동) 
        CIWS = 35,              // 근접방어무기체계 발사대 
		MINE = 43,              // 기뢰 발사대
		MISSILELAUNCHER = 37,    // 미사일 발사대 
		TORPEDOLAUNCHER = 38,    // 어뢰 발사대
		DEPTHCHARGE = 39,       // 폭뢰 투하대
		SEAGUN = 40,            // 해안포 포대(현재 미사용. 함포와 동일하기때문)
		RIFLE = 41,             // 소병기(2단계 미사용)
        TNT = 42,               // 특수전팀 TNT
		MINELAUNCHER = 36,              // 기뢰원

		// 이용근 : 2004-05-10(월) : 군수품.
		MUNITIONS = 400,
		
		//통신장비 
		//2004.05.25 구창모추가
		HF = 500,
		VHF = 510,
		UHF = 520,
		VLF = 530,
		
		// 2004.10.15일 정재욱 추가.
		SUPPLY_AMMUNITION=701,		// 지원탄약
		SUPPLY_TORPEDO=702,			// 지원어뢰
		SUPPLY_DEPTHCHARGE=703,		// 지원폭뢰
		SUPPLY_OIL=704,				// 지원유류
		SUPPLY_CREWMAN=705,			// 인원
		SUPPLY_MOVEREPAIR=706,		// 기동수리부속
		SUPPLY_DETECTREPAIR=707,	// 탐지수리부속	
		SUPPLY_WEAPONREPAIR=708,	// 무장수리부속
		SUPPLY_COMMREPAIR=709,		// 통신수리부속
		SUPPLY_EQUIPMENT=710,		// 장비
		SUPPLY_MINE = 711,			// 지원기뢰
		SUPPLY_MISSILE = 712		// 지원유도탄	
	};


	// 항공기 소분류.
	// 이유선 2004년 5월 21일 추가.
	enum TAirCraftCat{

		AIRT_HELO = 1,
		AIRT_JET = 2,
		AIRT_PROP = 3

	};
		// 이유선 2004-07-09 추가.
	// 함정에 착륙가능한 항공기 타입.
	enum TAirLanding{
	
		LD_NONE = 1,
		LD_ROTARY = 2,
		LD_FIXED = 3,
		LD_ALL = 4
	};
 	// 진방위/상대방위 구분		2004-06-09 이유선 추가.
 	enum TCourseFlag{
 
 		JIN_COURSE = 1,
 		SANG_COURSE = 2
 	
 	};
// 항공기 타입(고정익, 회전익) 2004.05.01 YSJ
	//enum TAirCraftType { 
	//	

	//
	//};
	enum TWarningMessage {
		WM_FORSE = 1,
		WM_COLLISION =2, 
		WM_ROUTE=3, 
		WM_AREA=4, 
		WM_FORMATION=5,
		WM_TONS = 6// 예인 명령 수행 불가(톤수 초과)
	};
// 항공기 타입(고정익, 회전익) 2004.05.01 YSJ
	enum TAirCraftClass {	// PLAT_CATE
		
		FIXED_WING=1,		//고정익
		ROTARY_WING=2		//회전익.. 헬기..
	
	};
// 항공기 2004.06.01 이유선 변경.
	enum TAirCraftType {		// PLAT_STYLE
		AIR_AH = 1,			// 공격헬기.
		AIR_ATT = 2,		// 공격기.
		AIR_BOOM = 3,		// 폭격기.
		AIR_EA = 4,			// 전자전기.
		AIR_EWA = 5,		// 조기경보기.
		AIR_FIGHT = 6,		// 전투기.
		AIR_GH = 7,			// 일반헬기.
		AIR_HIFR = 8,		// 공중급유기.
		AIR_PA = 9,			// 해상초계기.
		AIR_RA = 10,		// 정찰기.
		AIR_SH = 11,		// 해상작전헬기.
		AIR_TA = 12,		// 수송기.
		AIR_TR = 13,		// 훈련기.
		AIR_UAV = 14,		// 무인항공기.
	};

	// 잠수함 분류.
	// 이유선 2004년 5월 31일 추가.
	enum TSubClass{			//PLAT_CATE
		DIESEL_SUBMARINE = 1,	// 디젤 잠수함.
		NUCLEAR_SUBMARINE = 2	// 핵 잠수함.

	};


	// 잠수함 유형.
	// 이유선 2004년 5월 21일 추가.
	enum TSubType{		//PLAT_STYL

		SUBT_SS = 1,
		SUBT_SSM = 2

	};


	// 함정 유형.
	// 이유선 2004년 10월 04일 추가.
	enum TShipType {		//PLAT_STYL		GetSubType()

		SHT_DDH = 1,
		SHT_FF = 2,
		SHT_FFL = 3,
		SHT_FISH = 4,
		SHT_LSF = 5,		
		SHT_LST = 6,//상륙함
		SHT_PB = 7,
		SHT_PCC = 8,
		SHT_PCF = 9,
		SHT_PCS = 10,
		SHT_PG = 11,
		SHT_PKM = 12,
		SHT_PT = 13,
		SHT_PTG = 14,
		SHT_AOE = 15,
		SHT_LCVP = 16,
		SHT_LCU = 17,
		SHT_LCM = 18,
		SHT_MHC = 19,//소해함
		SHT_MLS = 20,//소해함
		SHT_MERCH =21,		// 상선
		SHT_RIB = 22,
		SHT_LCUL = 23,//부설함
		SHT_FERY = 24,		// 여객선
		SHT_MPG = 25,
		SHT_ASCL =26,
		SHT_BOAT = 27,
		SHT_OILER = 28,
		SHT_ATS = 29,		// 수상함구조함
		SHT_ASR = 30,		// 잠수함구조함
		SHT_YUB = 31,		// 연안경비정
		SHT_DAEDONG = 32,	// 대잠보조정
		SHT_MPS = 33,		// 보조경비선
		SHT_MSS = 34,		// 보조대잠선
		SHT_MMS = 35,		// 보조소해선
		SHT_AGS = 36,		// 정보수집함
		SHT_LST2 = 37,
		SHT_ASL = 38	,
		SHT_HOSP = 39,		// 병원선
		SHT_PCFS = 40,
		SHT_PC = 41,
		SHT_LCP = 42,
		SHT_MSB = 43
	};


	// 함정 대분류.
	// 이유선 2004년 5월 31일 추가.

	enum TShipClass{	

		BATTLE_SHIP = 1,	// 전투함.
		SUPPLY_SHIP = 2,	// 지원함.
		OTHER_SHIP = 3		// 기타함정

	};
	

	// 함정 소분류.
	// 이유선 2004년 10월 04일 추가.
	enum TShipCat{//PLAT_CATE

		DESTROYER = 1,				// 구축함.
		ESCORT_SHIP = 2,			// 호위함.
		PATROL_SHIP = 3,			// 초계함.
		LANDING_SHIP = 4,			// 상륙함정.
		MINE_LAYER = 5,				// 기뢰전함.
		SPEED_BOAT = 6,				// 고속함정.
		SUPPORT_SHIP = 7,			// 군수지원함.
		LANDING_CRAFT_UTILITY = 8,	// 상륙지원정.
		RESCUE_SHIP = 9,			// 구조함.
		OCEAN_TUG = 10,				// 예인함.
		SMALL_SUBMARINE_TENDER = 11,// 잠수정모함.
		SURVEYING_SHIP = 12,		// 해양조사함.
		AIR_CRAFT_CARRIER = 13,		// 항공모함.
		BATTLE_CRUISER = 14,		// 순양함.
		SURFACE_RESCURE_SHIP = 15,	// 수상함구조함.
		SUB_RESCURE_SHIP = 16,		// 잠수함구조함.
		PATROL_BOAT = 17,			// 경비정.
		SUB_SUPPORT_SHIP = 18,		// 대잠보조정.
		SUPPORT_GUARD_SHIP = 19,	// 보조경비선.
		SUPPORT_SUB_SHIP = 20,		// 보조대잠선.
		SUPPORT_MINESWEEPER = 21,	// 보조소해선.
		INTELLIGENCE_VESSEL = 22,	// 정보수집함.
		REST_SHIP = 99	,			// 기타함정.
		EXTRA_SHIP = 100			// 임시생성객체
	};

	// 함정의 태세
	// 이유선 5월 29.
	//enum TAttitude{

	//	SH_MISS = 1,	// 작전.
	//	SH_READY = 2,	// 대기.
	//	SH_REPAIR = 3,	// 수리.
	//	SH_SUPPLY = 4,	// 보급.
	//	SH_LOGIS = 5,	// 기동군수.
	//	SH_HOLD = 6,	// 위치유지.
	//	SH_MOVE = 7,	// 이동.
	//	SH_FIRE = 8,	// 교전.
	//	SH_RETRUN = 9,	// 복귀.
	//	SH_FAULT = 10,	// 고장복귀.
	//	SH_SERVICE = 11,	// 정비.
	//	SH_MINEINSTALL = 12, // 기뢰부설
	//	SH_MINESWEEP = 13, //기뢰소해
	//	SH_MINESEARCH =14 //기뢰탐지


	//};

	// 작전 태세
	enum TOpAttitude {
		
		OAT_OPERAION = 1,	// 작전
		OAT_READY = 2,		// 대기
		OAT_REPAIR = 3,		// 수리
		OAT_SUPPLY = 4		// 보급
	
	};

	// 임무 태세
	enum TMisAttitude {
	
		MAT_COMBAT = 10,	// 전투
		MAT_INST_CANC = 11,	// 설치
		MAT_PROTECT = 12,	// 보호
		MAT_SEARCH = 13,	// 탐색
		MAT_MOVE = 14,	// 이동
		MAT_STOP = 15,	// 위치유지
		MAT_RETURN = 16,	// 복귀
		MAT_READY = 20,	// 대기
		MAT_REPAIR = 30,	// 수리
		MAT_SUPPLY = 40	// 보급

	};
	// 기지 유형.
	// 이유선 2004년 5월 21일 추가.
	enum TBaseType{		//PLAT_CATE

		BASE_RS = 1,	// 레이다 기지.
		BASE_MS = 2,	// 미사일 기지.
		BASE_AB = 3,	// 항공 기지.
		BASE_NB = 4,	// 해군 기지.
		BASE_GB = 5,		// 해안포 기지.
		BASE_ND = 6	// 유형을 알수 없는기지.

	};

	// 전술기동의 종전/일제회전.
	// 이유선 5월 21일 추가.
	enum TTactics{
		JONGJEON = 1,
		ILJEA = 2
	};

	// 진형함정 구분.
	// 2004-08-03 추가 이유선.
	enum TFormationPlatType {
		GUIDE_PLATFORM = 1,		// 향도함
		SUB_PLATFORM = 2,		// 예하함
		NORMAL_PLATFORM=3		// 기본 상태
	};
	//
	// 2004.05.13 YSJ
	// 소나 분류
	//
	enum TSonarClass {
		HULL_SONAR = 1,    // 선체 고정식 소나
		CABLE_SONAR = 2,   // 함정 예인 소나
		DIPPING_SONAR = 3  // 가변 수심 소나
	};

	// 소나 타입
	enum TSonarType {
		ACT = 1,           // 능동만 가능한 소나
		PASS = 2,          // 수동만 가능한 소나
		BOTH = 3           // 능/수동 모두 가능한 소나
	};
	// 2004.10.13 YSJ
    enum TSensorType {
		ST_RADAR,
        ST_SONAR,
        ST_MAD,
        ST_ES,
        ST_EA,
        ST_IFF,
        ST_IFFQUESTION,
        ST_IFFANSWER,
        ST_ISAR,
        ST_MINE,
        ST_SONOLAUNCHER,
        ST_SONOBUOY,
        ST_SUS,
        ST_WATER_VOICE,
        ST_VISUAL,
        ST_AIRSEEKER,  // 어뢰 Seeker 2004.10.04 lby
        ST_SUBSEEKER,  // 어뢰 Seeker 2004.10.04 lby
        ST_CHAFFLAUNCHER,  // 2004.10.13 YSJ  (17)
        ST_CHAFF,          // 2004.10.13 YSJ
        ST_DAGAIE          // 2004.10.13 YSJ
	};
	
	// 2004.05.04 YSJ
    enum TRadarType {
        SM = 4,
        AM = 1
    };
	//
	// 2004.05.12 YSJ
	//
	enum TDetectType {
		ACT_DETECT = 1,     // 능동탐지
		PASS_DETECT = 2     // 수동탐지
	};

	//2004.05.10 구창모 추가
	//기뢰부설소해/중지 구분
	enum TMineType {	
		MINE_INSTALL = 1, //기뢰부설/소해 중지
		MINE_SWEEP = 2,  //기뢰부설/소해
		MINE_INSTALL_STOP,
		MINE_SWEEP_STOP
	};

	//2004.05.10 구창모 추가
	//기뢰타입및 종류 구분
	enum TMineweaponType{
		MOORED_MINE = 1, //계류기뢰
		BOTTOM_MINE = 2 //해저기뢰
	};

	//2004.05.10 구창모 추가
	//기뢰원 좌표 
	enum TLocationType{
		LOCATION_LONGITUDE = 1, // 좌표(경도).
		LOCATION_LATITUDE = 2 //좌표(위도)
	};

	// 진형성 타입 이유선 10월 07일 수정
	enum TFormationType{
		FT_CROSS=1,		// 사열진
		FT_DOWNLENGTH=2,	// 종렬진	(진형1)
		FT_RIGHTWIDTH=3,	// 우횡렬진	(진형3)
		FT_LEFTWIDTH=4,	// 좌횡렬진	(진형4)
		FT_DOUBLE=5,		// 복렬진	(진형5)
		FT_DIAPER=6		// 능형진
	};

	enum TModelType {// 연동용 변수...

		MT_ChungHae = 1,
		MT_ChangJo21 = 2,
		MT_FEDCMD = 3,

		MT_CBS = 11,
		MT_RESA = 12,
		MT_AWSIM = 13

	};
	// 이유선 9월 17일 수정
	// 기동구분.
	enum TMoveType {				//GetMoveType();
		MT_STOP = 0,				// 기동중지.
		MT_SALLY = 1,				// 출항.
		MT_RETURN = 2,				// 귀환.
		MT_MOVE = 3,				// 기동.
		MT_ROUTE = 4,				// 경로기동.
		MT_AREA = 5,				// 구역기동.
		MT_ALIGN=6,					// 동조기동.
		MT_COLLISION = 7,			// 충돌기동.
		MT_TOW = 8,					// 예인기동.
		MT_FORMMOVE=9,				// 진형기동.
		MT_RECHARGE=10,				// 충전.
		MT_ORBIT=11,				// 선회기동.
		MT_FORM=12,					// 진형성.
		MT_SINK=13,					// 침몰중.
		MT_SINKED=14,				// 침몰.
		MT_FORMADD=15,				// 진형성 추가.
		MT_TOW_AFTER = 16,			// 예인기동(예인완료후).
		MT_FORMDEL=17,				// 진형플랫폼삭제.
		MT_ALONGSIDE=18,			// 접안.
		MT_MAGIC=19,				// 매직.
		MT_SUPPLY=20,				// 보급.
		MT_RECOVER=21,				// 복구.
		MT_BREAKAWAY=22,			// 이안.
		MT_SEIZURE=23,				// 나포.
		MT_RELIEF=24,				// 인명구조.
		MT_BLOCK=25,				// 차단기동.
		MT_AIRENGAGE=26,         		   // 항공기 직접교전.
		MT_CAPTUREDSHIP=27,			// 나포선박기동.
		MT_SEARCH=28,				// 검색기동.					
		MT_SEIZUREFREE=29,		// 나포해제.
		MT_MINEINSTALL=30,			// 기뢰부설기동.
		MT_MINESWEEP=31,			// 기뢰소해기동.
		MT_MINESTOP=32,				// 기뢰부설/소해중지.
		MT_SONOINSTALL=33,			// 소노브이 설치기동.
		MT_MINESEARCH=34,			// 기뢰탐지기동
		MT_ENGAGE=35,				// 지정교전 동조기동.
		MT_RECALL = 36,			//회수
		MT_FOR_RETURN =37,		// 복귀 중/입항 중
		MT_CONTROL=38,	// 통제권 변경시 기동.
		MT_DEMAND=39,				// 수급.
		MT_TOWCANCEL=40,		// 예인해제
		MT_ASSAULT = 41,			// 항공강습.
		MT_SPCOPER = 42,			//특수작전기동
		MT_LANDOPER = 43,			//상륙작전기동
		MT_SPCOPER_STOP= 44,        //특수작전기동종료
		MT_LANDOPER_STOP = 45,      //상륙작전기동종료
		MT_ASSAULT_ATTACK = 46,		//항공강습 결과에 따른 기동
		MT_TOWRETURN=47,			// 예인복귀.
		MT_TOWRETURN_COMPLETED = 48,	// 예인복귀완료
		MT_AUTO_RETURN=49,			// 자동복귀
		MT_HOVERING=50,				// 호버
	};

	// 이유선 5월 6일 추가
	// 속력구분.
 	enum TSpeedType {
 		
 		ST_MAX = 1,			// 최대 속력.
 		ST_MIN = 2,			// 최소 속력.

 		ST_TACT = 3,		// 작전 속력.
 		ST_ECONO = 4,		// 경제 속력.
 
 		ST_OSS = 5,			// 최적 음탐 속력.
 		ST_MSS = 6,			// 최대 음탐 속력.
 
 		ST_SUB_MAX = 7,		// 수상 최대 속력.
 		ST_SUB_MIN = 8,		// 수상 최소 속력.
 		ST_SUB_ECONO = 9	// 수상 경제 속력.
 
 	};


	// 이유선 5월 6일 추가.
	// 심도구분. ( 부상심도, 잠망경 심도, 최저 심도 )
//	enum TDepthType { DT_BUSANG = 6, DT_JAMMANG = 7, DT_MIN = 8 };

	// 이유선 5월 6일 추가.
	// 고도 구분. ( 최대 고도, 작전 고도, 순항 고도 )
//	enum THeightType { HT_MAX = 5, HT_TACT = 6, HT_SUNHANG = 7 };
 	// 이유선 2004-06-10 수정.
 	// 고/심도구분. ( , 잠망경 심도, 최저 심도 )
 	enum TElevationType {
 		ET_BUSANG = 1,		// 부상 심도. 
 		ET_JAMMANG = 2,		// 잠망경 심도.
 		ET_MIN = 3,			// 최저 심도.
 		ET_MAX = 4,			// 최대 고도.
 		ET_MNALT = 5,
 		ET_ACRU = 6		// 순항 고도.
 	};

	// 세력구분.
	enum TSide { WHITE=0, BLUE=1, RED=2, BLACK=3 };// 중립군, 아군,적군,미식별

	// 장비 ON/OFF  2004년 8월 27일 CanCel 추가 이태경
	enum TOnOff { ON=1, OFF=0 , CANCEL=2};		

	// 교전방법. 2004.04.30 이보영 수정 05.21일 이보영 좌표사격 추가
	enum TEngageMethod { EM_FIRE_STOP=0, EM_WEAPON_FREE=1, EM_TAKE=2, EM_COMMENCE_FIRE=3, EM_WARNING_FIRE=4, EM_POINTER_FIRE=5, EM_ASSAULT = 6 };
	// 발사모드
	enum TEngageMode {EM_HIGH=0, EM_MEDIUM=1, EM_LOW=2};
	// 함포유형 2004.05.06 
	enum TGunType {MM127=0, MM90, MM76, MM40, MM30, MM20, MM20VAL, MM130, MM122, MM100, MM85, MM82, MM57, MM37, MM25, MM14};
	// 폭뢰유형 2004.05.11 
	enum TDepthChargeSubType { MK9=1, MK9S, RBU1200 };
	// EngageAtomic에서 사용하는 값 2004.05.13
	enum TEngageState { READY = 0, ENGAGE, STOP, RECHARGE, REPAIR, DESTRUCTION };
	// 기총 유형 2004.05.17일 추가 2004.05.31일 수정
	enum TAirGunType { M19GL=1, M16=2, M60=3 };
	// 미사일 유형 2004.05.18일 추가
	enum TMissileType { HRPON1C = 1,HRPON1G, STYX, SAMLET, CSKUA, MSTRL, SEASP, NKASM, SILKWORM, EXECET };
	
// 폭탄 타입 2004.05.31일 추가
	enum TBombType { MK81=1, MK82=2, MK83, MK84, XAPAM, XBOMB, XFAE, BETAB, BL109, CBU15, CBU52, CBU58, CBU71, CBU89, CBU97,
		            CSWAY, CSWAY_2, DMY, FB250, FB500, GBU15, GBU24, GBU27, GBU28, HOW, JDAM1, JP233, KG250, KG500, LEAFL, LVT };
// 로켓 타입 2004.05.31일 추가
	enum TRocketType { RK57M=1, RK275=2 };
	// Atomic종류.
	// 이용근 : 2004-05-03 (월) : 정비(AT_RECOVERY), 기동군수(AT_MOVESUPPLY) 추가.
	enum TAtomicType { AT_DETECT=1, AT_ENGAGE=2, AT_DAMAGE=3, AT_RECOVERY=4, AT_MOVESUPPLY=5, AT_MOVE=6 };
	// ## 사유코드 : 가능=1, 완료=2, 손상율 과다=3, 수리부속 부족=4
	enum TRecoveryType { ENABLE=1, DISABLED=2, EXCESS=3, INSUFFICIENCY=4, BLUE_ONLY=5, PLATFORM=6 , HULL = 7};
	//
	// 이용근 : 2004-05-04 (화) : 군수 품목 유형.
	//
	// 탄약, 어뢰, 폭뢰, 유류, 인원, 수리부속(기동, 탐지, 무장, 통신), 물자.
//	enum TSupplyType { SUPPLY_AMMUNITION=701, SUPPLY_TORPEDO=702, SUPPLY_DEPTHCHARGE=703, SUPPLY_OIL=704, SUPPLY_CREWMAN=705,
//		SUPPLY_MOVEREPAIR=706, SUPPLY_DETECTREPAIR=707, SUPPLY_WEAPONREPAIR=708, SUPPLY_COMMREPAIR=709, SUPPLY_GOODS=710 };

	//2004년 10월 15일 아래  추가 정재욱
	// CIWS, 기총, 소병기, 20mm함포탄, 30mm함포탄, 40mm함포탄, 76mm함포탄, 127mm 함포탄.
	enum TAmmunitionType { AMMU_GIWS=1, AMMU_AIRGUN=2, AMMU_RIFLE=3, AMMU_GUN20=4, AMMU_GUN30=5, AMMU_GUN40=6, AMMU_GUN76=7, AMMU_GUN127=8,
	AMMU_GUN14=9, AMMU_GUN85=10, AMMU_GUN100=11, AMMU_GUN122=12, AMMU_GUN130=13, AMMU_GUN155=14, AMMU_GUN170=15, AMMU_GUN240=16, AMMU_GUN76_2=17,
	AMMU_GUN90, AMMU_GUN20VAL, AMMU_GUN82, AMMU_GUN57, AMMU_GUN37, AMMU_GUN25};

	// 군수품 구분 (자함용, 지원용)	
	enum TMunitionType { MUNI_SELF = 1, MUNI_SUPPLY = 2};
	//기동체계 수리부속
	enum TMoveRepair { CLAMP = 1, CLAMP_HOSE, CONVERTER_M, COPPER_PROFILE, FO_FILTER, FILLING_BOTTLE, GE_PUMP_IMPELIER, HOSE, IMPELLER, INJ_ASSY,
			          INJECTOR, LSMP, NOSSLE_ASSY, OIL_FILTER_ELEMENT, PAPER_INSERT, RUBBER_HOSE, SCREW, SPARK_PULUG, STRAINER, THROW_AWAY_FILTER };
	//탐지체계 수리부속
	enum TDetectRepair { CRYSTAL_D = 1, CONNECTOR_PCB_D, CONVERTER_D, DATA_STORAGE_PCB_D, FUSE_D, GUNN_OSC_D, INTER_FRENCE_REJECT_D, INVERTER_D,
				LAMP_D, LOG_VIDED_AMP_D, MAGNETRON_D, POWER_CONTRCAL_D, POWER_SUPPLY_D, PRF_GEN_PCB_D, SWEEP_GEN_D, TIMING_CONTROL_D, 
				TR_LIMITER_D, TUBE_D, TUBE_TIIYRATRON_D, VRM_PCB_D };
	//무장체계 수리부속
    enum TWeaponRepair { ARMING_CONNECTOR = 1, BATTERY, BLOCK, BOLT, CHUT_ASSY, CIRCUIT_CARD, CRANK, EXTRACTOR, EXTRACTOR_SET, FEEDER_ASSY, 
			               LEVER, LEVER_ASSY, LINK_CHUTE_ASSY, LOCK_BREECH, PIN, PIN_FIRING, SEAR, SOLENDID_ASSY, SPRING, SPRING_DRIVING };
	//통신체계 수리부속
	enum TCommRepair { CRYSTAL_C = 1, CONNECTOR_PCB_C, CONVERTER_C, DATA_STORAGE_PCB_C, FUSE_C, GUNN_OSC_C, INTER_FRENCE_REJECT_C, INVERTER_C,
				LAMP_C, LOG_VIDED_AMP_C, MAGNETRON_C, POWER_CONTRCAL_C, POWER_SUPPLY_C, PRF_GEN_PCB_C, SWEEP_GEN_C, TIMING_CONTROL_C, 
			  	TR_LIMITER_C, TUBE_C, TUBE_TIIYRATRON_C, VRM_PCB_C };


	// 직주어뢰, 음향어뢰, 선유도어뢰.
	enum TTorpedoType { TORP_STRAIGHT=1, TORP_SONAR=2, TORP_LINE=3 }; // 04.05.20 교전 이보영 사용

	// 일반폭뢰, 소형폭뢰.
	enum TDepthChargeType { DC_GENERAL=1, DC_SMALL=2, DC_RBU=3 }; // 04.05.13 이보영 추가

	// 경유(디젤), 가솔린.항공유
	enum TOilType { OIL_DIESEL=1, OIL_GASOLINE=2, OIL_AIROIL=3  };

	// 인원 : 장교, 부사관, 병사.
	enum TCrewmanType { CREW_OFFICER=1, CREW_PETTY=2, CREW_RANKS=3 };

	// 수리부속 : 기동체계, 탐지체계, 무장체계, 통신체계.
	// enum TRepairType { REPAIR_MOVE=1, REPAIR_DETECT=2, REPAIR_WEAPON=3, REPAIR_COMM=4 };

	// 물자 : 청수, 주식, 부식, 잡화.
	enum TGoodsType { GOODS_WATER=1, GOODS_STAPLE=2, GOODS_SIDEDISH=3, GOODS_MISC=4 };

	//
	// ---> 이용근 : 2004-05-04 (화).

	// 이용근 : 2004-05-10 (월) 보고서 타입.
	// 공수급 보고서, 군수현황 보고서.
	enum TReportType { RPT_ROUTE=100, RPT_AREA=101, RPT_FORMATION=102,RPT_SINKING=103,RPT_SINK=104,
		RPT_SUPPLY=400, RPT_STATE=401 };
	

	// 손상 부위. (기동체계, 탐지체계, 무장체계, 통신체계, 선체, 부두, 활주로, 탄약저장시설, 유류저장시설, 보급품저장시설) 2004.05.13 정재욱 수정

	enum TDamagePart { DP_CRAFT=1, DP_SENSOR=2, DP_WEAPON=3, DP_COMM=4, DP_HULL=5, DP_PIER=6, DP_RUNWAY=7, DP_AMMUNITION=8, DP_FUEL=9, DP_SUPPLY=10 };


	// 인원 손상. (사망, 부상, 실종/포로) 2004. 05. 11 정재욱
	enum TLossManType { LMT_DEATH=1, LMT_WOUND=2, LMT_MISSING=3 };

	enum TEquipType { ET_CIWSCONTROL = 1, ET_COMM = 2, ET_DE = 3, ET_FIRECONTROL = 4, ET_GT = 5, ET_GENERATOR = 6, ET_KNTDS = 7, ET_LAUNCHER = 8, ET_SENSOR = 9, ET_SWITCHBOARD = 10, ET_TORPCONTROL = 11};

	enum TEquipFunction 
	{
		EF_COMM = 1,			//통신
		EF_ELECTRIC = 2,		//전기
		EF_ENGINE = 3,			//기관
		EF_KNDTS = 4,			//지휘통제
		EF_SENSOR = 5,			//탐지
		EF_WEAPON = 6			//무장
	};

	enum TMissileSubType { MT_HARPOON=1, MT_ANTIAIR, MT_ETC};


	// 미사일 유형 2004.05.18일 추가
	// HARPOON 유도탄 발사 모드. 2004.05.21 윤인모 추가
	enum THarpoonMode		{ BOL=1, RBL=2 };
	// RBL 모드 탐색 패턴. 2004.05.21 윤인모 추가
	enum TRBLPattern		{ LARGE=1, MEDIUM=2, SMALL=3 };

	//부대형태(성분작전,해상전투,항공,잠수함,연안방어,해상군수지원,조기경보,구조전,기지,특수전)  이태경 추가 0521 // PLAT_CATE
	enum TUnitType { OPER=1, SEABATTLE = 2, AVIATION =3, SUBMARINE_UT= 4,DEFENSE=5,SUPPLY=6,ALERT=7, RESCUE=8,  BASE_UT=9, SFS=10,CREWMAN=12};

	//2004.06.05 이태경 추가(특수전팀 침투방법)
    enum TInfiltType {CRRC=1,SDV=2,RIB=3,SWIM=4,AIRDIRECT=5,SSM_S=6};

	//2004.06.09 이태경 추가(육상차량)
   	enum TVehicleType {AAV=1,TANK=8};	//PLAT_CATE

	// 출/입항 구분.
	// 이유선 2004-07-14 추가.
	enum TWaterCourseMode{
		OUTCOURSE=1,	// 출항 전용 협수로.
		INCOURSE=2,		// 입항 전용 협수로.
		ALLCOURSE=3		// 출/입항 모두 허용.
	};
	
	// 진형 설정 변경.
	// 2004-08-05 추가 이유선.
	enum TFormationSetChange{
		FM_ADD=1,		// 플랫폼 추가.
		FM_DEL=2,		// 플랫폼 삭제.
		FM_SP_CHANGE=3	// 진형 속도변경.
	};
	// 이유선 2004-10-06 추가.
	// 검색방법
	enum TSaerchType 
	{

		SHT_VISUAL = 1,		// 시각 검색.
		SHT_DETAIL = 2		// 정밀 검색.
	};
	// 이유선 2004-10-08
	// 국적
	enum TCountryType {
	
		CT_KOREA = 1,		// 한국
		CT_PANAMA = 2,		// 파나마
		CT_NORTH_KOREA = 3, // 북한
		CT_CHINA = 4,		// 중국
		CT_CUBA = 5			// 쿠바
	};

	//이태경 2004-10-08 추가..
	// 인사 : 부상자후송, 부상자 이송, 부상자 회복
	enum TPerSonType 
	{
		PERSON_EVACUAT =1,
		PERSON_TRANSFER =2,
		PERSON_REVIVE =3 ,
		PERSON_EMBAR =4  
	};
	//이태경 2004-10-08 추가..
	/* 부상인원, 사망인원,실종인원, 후송인원, 편승(수용)인원,증가인원,감소인원 ,예비인원, 회복인원 */	
	enum TPeopleType
	{
		PEOPLE_INJURY	= 731,
		PEOPLE_DEATH	= 732,
		PEOPLE_LOSS		= 733,
		PEOPLE_EVACUAT	= 734,
		PEOPLE_EMBAR	= 735,
		PEOPLE_INCREASE = 736,
		PEOPLE_DECREASE	= 737,
		PEOPLE_RESERVE	= 738,
		PEOPLE_REVIVE	= 739
	};	
	//2004년 10월 12일 구창모 추가.
	// 전장환경 타입
	enum TEnvType { SEA = 1, AIR = 2, LAND = 3 };
	
	// CIWS 타입		2004년 10월 14일 이보영 추가
	enum TCiwsType { GK30 = 30};
	// DECOY 타입
	enum TDecoyType { DECOY_1 = 1};

	// 예/배속 구분.
	enum TBelongType{
	BT_SUBORDINATION = 1,	// 예속
	BT_ATTACHMENT = 2		// 배속
	};
	//경로및 구역설정 구분자..2004.10.25
	enum TEditing{
		ET_ADD = 1,		// 추가.
		ET_EDIT = 2,	// 편집.
		ET_DELETE = 3	// 삭제.
	};
};

#endif
