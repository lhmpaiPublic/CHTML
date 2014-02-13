#ifndef _CITEMCONST_H_
#define _CITEMCONST_H_

// 구분 및 값 정의를 위한 클래스
class CItemConst {

public :
	// \277\254\265\277\270\360\265\250\301\276\267\371.
	enum TModelType {
		MT_ChungHae = 1,
		MT_ChangJo21 = 2,
		MT_FEDCMD = 3,

		MT_CBS = 11,
		MT_RESA = 12,
		MT_AWSIM = 13
	};

	// Craft Type
	enum TCraftType { CT_PLATFORM, CT_WEAPON };

	// 기동 및 탑재 객체.
	enum TObjectType {

		// 기동 및 탑재 객체.
		SHIP		= 1,
		SUBMARINE	= 2,
		AIRCRAFT	= 3,
		BASE		= 4,
		UNIT		= 5,
		VEHICLE	= 6,

		///////////////
		MANEUVER=7,		// 연동객체
		//////////////
		SURVIVOR=8,	
		FORMATION=9,
		SONAR=14,
		SONOLAUNCHER=15, 
		MISSILE = 17,             // 미사일
		ES=18,
		RADAR=19,
		GUN = 20,               // 함포 포대

		TORPEDO = 26,             // 어뢰
		MAD=29,
		AIRGUN = 30,            // 기총 발사대
		ROCKET = 31,            // 로켓 발사대
		BOMB = 32,              // 폭탄 발사대
		DEPTH = 33,             // 폭뢰 탄(기동) 
		EA=34,
		CIWS = 35,              // 근접방어무기체계 발사대 
		MINELAUNCHER = 36,      // 기뢰발사대
		MISSILELAUNCHER = 37,    // 미사일 발사대 
		TORPEDOLAUNCHER = 38,    // 어뢰 발사대
		DEPTHCHARGE = 39,       // 폭뢰 투하대
		SEAGUN = 40,            // 해안포 포대(현재 미사용. 함포와 동일하기때문)
		//RIFLE = 41,             // 소병기(2단계 미사용)
		TNT = 42,               // 특수전팀 TNT
		MINE = 43,              // 기뢰원
		IFFANSWER=44,
		IFFQUESTION=45,
        SONOBUOY=46,  
		SONOZONE=47,   
		SUS=48,    
		WATERVOICE=49,     
		CHAFFLAUNCHER=50, 
		DECOY=51,     
		CHAFF=52,      
		IMINT=53,          // 2005.03.17 YSJ
		WATERDETECTSYSTEM=54,
		CAPTORMINE = 56,// 자항식음향기뢰
		POLLUTION = 61, //화생방 오염구역 기동객체
		SLMMMOVE = 62,		// 자항기동객체
		SLMMMINE = 63,			// 자항식기뢰

		ISAR=106,
		VISUAL=107,
		EMCON=110,
		IRDS=111,    
		DATUM=112,   
		AIRSEEKER=115, 
		SUBSEEKER=116, 
 
		SUPPLY_AMMUNITION			= 701,		// 지원탄약
		SUPPLY_TORPEDO				= 702,		// 지원어뢰
		SUPPLY_DEPTHCHARGE		= 703,		// 지원폭뢰
		SUPPLY_OIL						= 704,		// 지원유류
		SUPPLY_CREWMAN				= 705,		// 인원
		SUPPLY_MOVEREPAIR			= 706,		// 기동수리부속
		SUPPLY_DETECTREPAIR		= 707,		// 탐지수리부속	
		SUPPLY_WEAPONREPAIR		= 708,		// 무장수리부속
		SUPPLY_COMMREPAIR		= 709,		// 통신수리부속
		SUPPLY_EQUIPMENT			= 710,		// 장비
		SUPPLY_MINE						= 711,		// 지원기뢰
		SUPPLY_MISSILE					= 712,		// 지원유도탄	
		SUPPLY_BOMB					= 713,		// 지원폭탄
		SUPPLY_ROCKET				= 714,		// 지원로켓
		SUPPLY_SONOBUOY			= 715,		// 지원소노부이
		SUPPLY_SUS						= 716,		// 지원SUS
		SUPPLY_CHAFF					= 717,		// 지원CHAFF
		SUPPLY_DECOY					= 718,		// 지원Decoy
		SUPPLY_CIWS					= 719,		// 지원CIWS


		PEOPLE_DEATH					= 731,	//사망자
		PEOPLE_INJURY					= 732,	//부상자
		PEOPLE_LOSS					= 733,  //실종자
		PEOPLE_EVACUAT				= 734,	//후송자
		PEOPLE_EMBAR					= 735,	//입원자
		PEOPLE_REVIVE					= 736,	//회복자
		PEOPLE_SUMMONS			= 737,	//동원자
		PEOPLE_PRISONER				= 738,	//포로
		MOVE_REPCAP					= 740,	//이동정비반  2005.09.28 이태경 추가

		PEOPLE_BASE_SECTOR = 800,  //기지구역인원(승무)
		DEATH_BASE_SECTOR = 801,  //기지구역인원(사망)
		INJURY_BASE_SECTOR = 802,  //기지구역인원(부상)
		LOSS_BASE_SECTOR = 803,  //기지구역인원(실종)
		EVACUAT_BASE_SECTOR = 804,  //기지구역인원(후송)

		HF = 500,
		VHF = 510,
		UHF = 520,
		VLF = 530,

		EQUIPMENT = 900,
		ETC = 999

	};

	/////////////////////////////
	// 플랫폼 유형에 따른 분류 //
	/////////////////////////////
		
	// 수상함 유형(대분류 : Class)
	enum TShipClass{
		BATTLE_SHIP                 = 11,  	// 전투함
		AUXILIARY_SHIP              = 12,  	// 지원함
		AMPHIBIOUS_SHIP             = 13,  	// 상륙함
		OTHERS_SHIP                 = 19   	// 기타 함정
		/*
		BATTLE_SHIP = 1,	// 전투함.
		SUPPLY_SHIP = 2,	// 지원함.
		OTHER_SHIP = 3		// 기타함정
		*/
	};

	// 수상함 유형(중분류 : CAT)
	enum TShipCat{
		AIRCRAFT_CARRIER            = 110, 	// 항공모함
		CRUISER                     = 111, 	// 순양함
		DESTROYER                   = 112, 	// 구축함
		FRIGATE                     = 113, 	// 호위함
		PATROL_SHIP                 = 114, 	// 초계함(정)
		COMMAND_SHIP                = 115, 	// 지휘함
		MINE_WARFARE_SHIP           = 116, 	// 기뢰전함(정)
		FAST_ATTACK_CRAFT           = 117, 	// 고속함정
		COSTAL_PATROL_CRAFT         = 119, 	// 연안 경비정
		SALVAGE_SHIP                = 121, 	// 구조함(정)
		COMBAT_SUPPORT_SHIP         = 122, 	// 군수지원함(정)
		RESEARCH_SHIP               = 123, 	// 정보수집함
		SMALL_SUBMARINE_TENDER      = 124, 	// 잠수정모함
		AMPHIOUS_COMMAND_SHIP       = 131, 	// 상륙지휘함
		AMPHIOUS_ASSAULT_SHIP       = 132, 	// 상륙돌격함
		AMPHIOUS_TRANSPORT_SHIP     = 133, 	// 상륙수송함
		LANDING_CRAFT               = 134, 	// 상륙보조정
		LANDING_CRAFT_AIR_CUSHION   = 135, 	// 공기부양정
		MARITIME_POLICE             = 191, 	// 해경함정
		MOBILIZATION_CRAFT          = 192, 	// 보조선박
		UTILITY_CRAFT               = 193, 	// 동원선박
		REST_SHIP                   = 199  	// 기타함정
		
		/*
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
		REST_SHIP = 99,				// 기타함정.
		EXTRA_SHIP = 100			// 임시생성객체
		*/

	};

	// 수상함 유형(소분류 : Type)
	enum TShipType { 
		/////////  대분류  전투함	 ////////////
		//중분류 : 항공모함
		CV                          = 1100,		// 항공모함
		//중분류 : 순양함
		CG                          = 1110,	// 순양함
		//중분류 : 구축함
		DDH                         = 1120,	// 구축함
		FFL                         = 1121,		// 경구축함
		//중분류 : 호위함
		FF                          = 1130,		// 호위함
		PCC                         = 1140,	// 초계함
		PG                          = 1141,	// 호위초계함
		PCS                         = 1142,	// 구잠함
		PC                          = 1143,	// 연안초계정
		//중분류  : 지휘함
		AGF                         = 1150,	// 지휘함
		//중분류  : 기뢰전함(정)
		MLS                         = 1160,	// 기뢰부설함
		MHC                         = 1161,	// 기뢰탐색함
		MCM                         = 1162,	// 소해함
		MSB                         = 1163,	// 소해정
		LCUL                        = 1164,	// 다목적상륙주정
		MSH						   = 1165,	// 기뢰소해함		
		//중분류  : 고속함정	
		PGM                         = 1170,	// 유도탄고속함
		PKMM                        = 1171,	// 유도탄고속정
		PKM                         = 1172,	// 고속정
		PCF                         = 1173,	// 초계고속정
		PCFS                        = 1174,	// 화력지원정
		PTG                         = 1175,	// 유도탄정
		PT                          = 1176,		// 어뢰정
		//중분류  : 연안 경비정
		YUB                         = 1190,	// 연안경비정(청)
		PB                          = 1191,	// 연안경비정(홍)
		HPB							= 1192,	// 연안경비정
		/////////  대분류  지원함	 ////////////
		//중분류  :  연안 경비정
		ARS                         = 1210,	// 수상함구조함
		ASR                         = 1211,	// 잠수함구조함
		ATS                         = 1212,	// 예인함
		//중분류  : 군수지원함(정)
		AOE                         = 1220,	// 군수지원함
		AOG                         = 1221,	// 유조함
		YPK						   = 1222,	// 해상바지
		//중분류  : 정보수집함
		AGS                         = 1230,	// 해양정보수집함
		//중분류  : 잠수정모함
		ASL                         = 1240,	// 잠수정모함
		ASCL                        = 1241,	// 반잠수정모함
		
		/////////  대분류  상륙함	 ////////////
	
		//중분류  : 상륙지휘함
		LCC                         = 1310,	// 상륙지휘함
		//중분류  : 상륙돌격함
		LPX                         = 1320,	// 대형상륙함
		LST                         = 1321,	// 대형상륙함
		LSTX                        = 1322,	// 대형상륙함(신형)
		LHA                         = 1323,	// 상륙돌격함
		LHD                         = 1324,	// 상륙돌격함
		//중분류  : 상륙수송함
		LPD                         = 1330,	// 상륙수송함
		LSD                         = 1331,	// 상륙선거함
		//중분류  : 상륙보조정
		LCU                         = 1340,	// 상륙주정
		LCP                         = 1341,	// 고속상륙정
		LCM                         = 1342,	// 상륙보조정
		//중분류  : 공기부양정
		LCAC                        = 1350,	// 공기부양정
		LSF						   = 1351,	// 공기부양정
		LCPA                        = 1352,	// 공기부양정
		
		/////////  대분류  기타 함정	 ////////////
		//중분류  : 해경함정
		MPG                         = 1910,	// 해경정
		//중분류  : 보조선박
		YTL                         = 1920,		// 예인정
		DAEDONG                = 1921,	// 대잠보조정
		//중분류  : 동원선박
		MPS                         = 1930,	// 보조경비선
		MSS                         = 1931,	// 보조대잠선
		MMS                         = 1932,	// 보조소해선
		//중분류  : 기타함정
		AH                          = 1990,		// 병원선
		FISH                        = 1991,	// 어선
		MERCH                    = 1992,	// 상선
		FERY                       = 1993, 	// 여객선
		RIBS						  = 1994,	// 고속단정
		BOAT						  = 1995,	// 소형선박
		SSC						  = 1996		// 반잠수정
		/*
		SHT_DDH = 1,		// 구축함
		SHT_FF = 2,			// 호위함
		SHT_FFL = 3,		
		SHT_FISH = 4,		// 어선
		SHT_LSF = 5,
		SHT_LST = 6,		// 상륙함
		SHT_PB = 7,
		SHT_PCC = 8,		// 초계함
		SHT_PCF = 9,
		SHT_PCS = 10,
		SHT_PG = 11,
		SHT_PKM = 12,		// 고속정
		SHT_PT = 13,		// 어뢰정
		SHT_PTG = 14,		// 유도탄정
		SHT_AOE = 15,		// 군수지원함
		SHT_LCVP = 16,
		SHT_LCU = 17,
		SHT_LCM = 18,
		SHT_MHC = 19,
		SHT_MLS = 20,
		SHT_MERCH =21,		// 상선
		SHT_RIB = 22,
		SHT_LCUL = 23,
		SHT_FERY = 24,		// 여객선
		SHT_MPG = 25,
		SHT_ASCL =26,
		SHT_BOAT = 27,		
		SHT_OILER = 28,		// 유조선
		SHT_ATS = 29,		// 수상함구조함
		SHT_ASR = 30,		// 잠수함구조함
		SHT_YUB = 31,		// 연안경비정
		SHT_DAEDONG = 32,	// 대잠보조정
		SHT_MPS = 33,		// 보조경비선
		SHT_MSS = 34,		// 보조대잠선
		SHT_MMS = 35,		// 보조소해선
		SHT_AGS = 36,		// 정보수집함
		SHT_LST2 = 37,		// 상륙함 LST 2차선
		SHT_ASL = 38,		// 잠수정모함
		SHT_HOSP = 39,		// 병원선
		SHT_PCFS = 40,
		SHT_PC = 41,
		SHT_LCP = 42,
		SHT_MSB = 43
		*/
	};
	//--------------------------------------------------------
	// 잠수함 유형(대분류 : Class)
	enum TSubClass{
		DIESEL_SUBMARIN             = 21,  	// 디젤잠수함
		NUCLEAR_SUBMARIN            = 22   	// 핵잠수함
	};

	// 잠수함 유형(중분류 : CAT)
	enum TSubCat{
		DIESEL_SUB             		= 211, 	// 디젤잠수함
		AIP_SUB               		= 212, 	// AIP 잠수함
		SSN_SUB                		= 221  	// 핵추진 잠수함
	};

	// 잠수함 유형(소분류 : Type)
	enum TSubType{
		SS209                       = 2110,		// 209급 잠수함
		DOLGORAE                    = 2111,	// 돌고래급 잠수정
		ROMEO                       = 2112,	// 로미오급 잠수함
		WHISKY                      = 2113,		// 위스키급 잠수함
		SANGA                       = 2114,		// 상어급 잠수함
		YUGO                        = 2115,		// 유고급 잠수정
		SS214                       = 2120,		// 214급 잠수함
		SSN                         = 2210 		// 핵추진탄도탄잠수함
		/*
		SUBT_SS = 1,
		SUBT_SSM = 2
		*/
	};

	//--------------------------------------------------------
	//--------------------------------------------------------
	// 항공기 유형(대분류 : Class)
	enum TAirCraftClass {
		FIXED_WING                  = 31,  	// 고정익
		ROTARY_WING                 = 32  	// 회전익
	};

	// 항공기 유형(중분류 : CAT)
	enum TAirCraftCat{
		FIGHT                       = 310, 				// 전투기
		ATTACKER                    = 311,				// 공격기
		BOMB_AIR                  	= 312, 			// 폭격기
		TACTICAL_SUPPORT_AIR        = 313, 	// 전술지원기
		TRANSPORTER                 = 314, 			// 수송기
		TRAINING_AIR                = 315, 				// 훈련기
		UAV_AIR                     = 316,				// 무인항공기
		ETC_AIR                     = 319,				// 기타 항공기
		ATTACK_HEL                  = 320, 			// 공격헬기
		SUBMARINE_HEL               = 321, 			// 대잠헬기
		TRANSPORT_HEL               = 322, 		// 수송헬기
		MINE_WARFARE_AIR            = 323, 		// 기뢰전헬기
		MULTIPURPOSE_HEL            = 324, 		// 다목적헬기
		OBSERVE_HEL                 = 325, 			// 관측헬기
		ETC_HEL                     = 329  				// 기타 헬기

		/*
		AIRT_HELO = 1,
		AIRT_JET = 2,
		AIRT_PROP = 3
		*/
	};
	// 항공기 유형(소분류 : Type)
	enum TAirCraftType { 
		//////////// 대분류 : 고정익////////////////
		//중분류  : 전투기	
		FIGHTER                     = 3100,		// 전투기
		STEALTH                     = 3101,		// 스텔스기
		MIG                         = 3102,		// 미그기
		SU                          = 3103,		// 수호이기
		YAK                         = 3110,		// 야크기
		//중분류  : 공격기
		ATTCK                    	= 3111,		// 공격기
		AV                          = 3112,			// 수직이착륙기
		//중분류  : 폭격기
		BOMBER                      = 3120,	// 폭격기
		STEALTHBOM                  = 3121,	// 스텔스폭격기
		IL28                        = 3122,			// IL-28폭격기
		//중분류  : 전술지원기
		P3C                        	= 3130,		// 초계기
		EA_AIR                      = 3131,		// 전자전기
		EWA                         = 3132,		// 조기경보기
		FAC                         = 3133,		// 항공통제기
		RA                          = 3134,			// 정찰기
		ASW                         = 3135,		// 대잠전기
		SR                          = 3136,		// 전략정찰기
		HIFR                        = 3137,		// 공중급유기
		//중분류  : 수송기
		CARRIER                     = 3140,		// 수송기
		AN                          = 3141,			// 수송기
		IL                          = 3142,			// 수송기
		TU                          = 3143,			// 수송기
		//중분류  : 훈련기
		AIR_TRAIN                   = 3150,		// 훈련기
		YAK_TRAIN                   = 3151,		// 야크훈련기
		//중분류  : 무인항공기
		UAV                         = 3160,		// 무인항공기
		//중분류  : 기타 항공기
		AIRBUS                      = 3190,		// 여객기
		///////////	// 대분류 회전익 ///////////
		// 중분류 :공격헬기
		APACHI                      = 3200,		// 아파치
		COBRA                       = 3201,		// 코브라헬기
		MD500                       = 3202,		// 500MD
		//중분류 :대잠헬기
		LYNX                        = 3210,		// LYNX
		AL_IIII                     = 3211,			// AL-IIII
		SH                          = 3212,		// 대잠헬기
		//중분류 :수송헬기
		CH                          = 3220,		// 수송헬기
		MI                          = 3221,			// 수송헬기
		KA                          = 3222,			// 수송헬기
		//중분류 :기뢰전 헬기
		MH                          = 3230,		// 소해헬기		
		//중분류 :다목적헬기
		UH                          = 3240,		// 다목적헬기
		//중분류 : 관측헬기
		OH                          = 3250,		// 관측헬기
		//중분류 :기타 헬기
		GH                          = 3290			// 일반헬기

		/*
		AIR_AH = 1,			// 공격헬기.
		AIR_ATT = 2,			// 공격기.
		AIR_BOOM = 3,		// 폭격기.
		AIR_EA = 4,				// 전자전기.
		AIR_EWA = 5,			// 조기경보기.
		AIR_FIGHT = 6,		// 전투기.
		AIR_GH = 7,			// 일반헬기.
		AIR_HIFR = 8,			// 공중급유기.

		AIR_PA = 9,			// 해상초계기.		==> P3C
		AIR_RA = 10,			// 정찰기.			==>
		
		AIR_SH = 11,			// 해상작전헬기.
		AIR_TA = 12,			// 수송기.			==>AN
		AIR_TR = 13,			// 훈련기.			==>AIR_TRAIN
		AIR_UAV = 14			// 무인항공기.		==>UAV
		*/
	};



	//--------------------------------------------------------
	// 기지 유형(대분류 : Class)
	enum TBaseClass {
		STRATEGIC_BASE              = 41,  	// 전략기지
		OPERATION_BASE              = 42,  	// 작전기지
		ADVANCE_BASE                = 43   	// 전진기지
	};

	// 기지 유형(중분류 : CAT)
	enum TBaseCat {
		ST_BASE              		= 410, 	// 전략기지
		SHIP_BASE                   = 420, 	// 함정작전기지
		AIR_BASE                    = 421, 	// 항공작전기지
		RADAR_SITE                  = 422, 	// 전탐기지
		GUN_BASE                    = 423, 	// 해안포기지
		SEA_OUTPOST                 = 431, 	// 해상전진기지
		GROUND_OUTPOST              = 432  	// 육상전진기지
	};

	// 기지 유형(소분류 : Type)
	enum TBaseType
	{
		SB                          = 4100,	// 전략기지
		NB                          = 4200,		// 함정작전기지
		MB                          = 4201,	// 대체항
		GP                          = 4202,	// 일반항구
		AB                          = 4210	,	// 항공작전기지
		RS                          = 4220,	// 레이다기지
		GB                          = 4230,	// 해안포기지
		SFB                         = 4310,	// 함정전진기지
		IFB                         = 4320,		// 종합전진기지
		AFB                         = 4321,	// 항공전진기지
		MFB                         = 4322, 	// 유도탄기지
		MFB_G						= 4323	// 육상전진기기
		/*
		BASE_RS = 1,	// 레이다 기지.	==>	RS
		BASE_MS = 2,	// 미사일 기지.	==>	MFB
		BASE_AB = 3,	// 항공 기지.		==>	AB
		BASE_NB = 4,	// 해군 기지.		==>	NB
		BASE_GB = 5,	// 해안포 기지.	==>	GB
		BASE_MB = 6		// 대체 항구.	==>	MB
		*/
	};
	//--------------------------------------------------------
	// 육상차량 유형(대분류 : Class)
	enum TVehicleClass {
		BATTLE_VEHICLE              = 61,  	// 전투차량
		SUPPORT_VEHICLE             = 62   	// 전투지원차량
	};

	// 육상차량 유형(중분류 : CAT)
	enum TVehicleCat {
		COMBAT_VEHICLE              = 610, 	// 육상전투차량
		AMPHIBIOUS_VEHICLE          = 611, 	// 수륙양육전투차량
		OPERATION_VEHICLE           = 620, 	// 작전지원차량
		COMBAT_SUPPORT_VEHICLE      = 621, 	// 군수지원차량
		OTHER_VEHICLE               = 622  	// 기타 차량
	};

	// 육상차량 유형(소분류 : Type)
	enum TVehicleType {
		TEL                       = 6100,	// TEL
		TANK						= 6101,	// 탱크
		AAV						= 6110,	// AAV
		ACV						= 6111,	// ACV
		ARTY						= 6112, // ARTY
		LVT						= 6113, // LVT
		RD_VEHICLE           = 6200,	// R/D차량
		COMM_VEHICLE		= 6201,	// 통신차량
		SUPPLY_VEHICLE	= 6210,	// 물자수송차량
		OILTANKER				= 6211,	// 유조차량
		REINFORCEMENT		= 6212,	// 인원수송차량
		ETC_VEHICLE			= 6220 	// 기타 차량
	};
	//--------------------------------------------------------
	
	// 진방위/상대방위 구분		2004-06-09 이유선 추가.
	enum TCourseFlag{

		JIN_COURSE = 1,			// 진방위.
		SANG_COURSE = 2		// 상대방위.

	};
	// 이유선 2004-07-09 추가.
	// 함정에 착륙가능한 항공기 타입.
	enum TAirLanding{
		LD_NONE		= 1,	// 항공기 착륙불가 플랫폼
		LD_ROTARY	= 2,	// 회전익 항공기만 착륙가능 플랫폼
		LD_FIXED	= 3,		// 고정익 항공기만 착륙가능 플랫폼
		LD_ALL		= 4		// 고정익/회전익 항공기 모두 착륙가능 플랫폼

	};

	// 함정의 태세
	enum TAttitude{

		SH_MISS = 1,	// 작전.
		SH_READY = 2,	// 대기.
		SH_REPAIR = 3,	// 수리.
		SH_SUPPLY = 4,	// 보급.
		SH_LOGIS = 5,	// 기동군수.
		SH_HOLD = 6,	// 위치유지.
		SH_MOVE = 7,	// 이동.
		SH_FIRE = 8,	// 교전.
		SH_RETRUN = 9,	// 복귀.
		SH_FAULT = 10,	// 고장복귀.
		SH_SERVICE = 11,	// 정비.
		SH_MINEINSTALL = 12, // 기뢰부설
		SH_MINESWEEP = 13, //기뢰소해
		SH_MINESEARCH =14 //기뢰탐지

	};

	// 작전 태세
	enum TOpAttitude {
		
		OAT_OPERAION = 1,	// 작전
		OAT_READY = 2,		// 대기
		OAT_REPAIR = 3,		// 수리
		OAT_SUPPLY = 4		// 보급
	
	};

	// 임무 태세
	enum TMisAttitude {
	
		MAT_COMBAT			= 10,	// 전투
		MAT_INST_CANC		= 11,	// 설치
		MAT_PROTECT		= 12,	// 보호
		MAT_SEARCH			= 13,	// 탐색
		MAT_MOVE				= 14,	// 이동
		MAT_STOP				= 15,	// 위치유지
		MAT_RETURN			= 16,	// 복귀
		MAT_SINKED			= 17,	// 침몰
		MAT_PERMEATION	= 18,	// 침투(2005-03-30 특작부대 침투, 이태경)
		MAT_REMOVAL		= 19,	// 철거
		MAT_READY			= 20,	// 대기
		MAT_CONCEAL		= 21,	// 엄폐
		MAT_HIDE				= 22,	// 은폐
		MAT_REPAIR			= 30,	// 수리
		MAT_SUPPLY			= 40,	// 공급
		MAT_DEMAND			= 41	// 수급

	};

	// 출/입항 구분.
	// 이유선 2004-07-14 추가.
	enum TWaterCourseMode {
		OUTCOURSE=1,	// 출항 전용 협수로.
		INCOURSE=2,		// 입항 전용 협수로.
		ALLCOURSE=3		// 출/입항 모두 허용.
	};

	// 진형함정 구분.
	// 2004-08-03 추가 이유선.
	enum TFormationPlatType {
		GUIDE_PLATFORM = 1,			// 향도함
		SUB_PLATFORM = 2,			// 예하함
		NORMAL_PLATFORM=3		// 기본 상태
	};
	
	// 진형 설정 변경.
	// 2004-08-05 추가 이유선.
	enum TFormationSetChange {
		FM_ADD=1,		// 플랫폼 추가.
		FM_DEL=2,		// 플랫폼 삭제.
		FM_SP_CHANGE=3	// 진형 속도변경.
	};


	// 전술기동의 종전/일제회전.
	// 이유선 5월 21일 추가.
	enum TTactics {
		JONGJEON = 1,
		ILJEA = 2
	};

	// 2004.08.03 YSJ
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
		ST_SUBSEEKER,   // 어뢰 Seeker 2004.10.04 lby
		ST_CHAFFLAUNCHER,  // 2004.10.13 YSJ  (17)
        ST_CHAFF,          // 2004.10.13 YSJ
        ST_DAGAIE          // 2004.10.13 YSJ
	};
	

	// 2004.05.04 YSJ
	enum TRadarType {
		AM = 1,			//대공
		APPRO = 2,	// (APPRO)
        FIRE  = 3,		// (사통레이다)
		SM = 4			//대함
	};


	// 2004.05.25 YSJ
	enum TIffDeviceType {
		ANSWER_DEVICE=1,    // 응답기만 되는경우
		BOTH_DEVICE=2       // 질문기만 되는경우
	};

	//
	// 2004.05.13 YSJ
	// 소나 분류
	//
	enum TSonarClass {
		HULL_SONAR = 1,     // 선체 고정식 소나
		CABLE_SONAR = 2,    // 함정 예인 소나
		DIPPING_SONAR = 3,  // 가변 수심 소나
		IPS_SONAR=4			 // 소노브이		
	};

	// 소나 타입
	enum TSonarType {
		ACT = 1,           // 능동만 가능한 소나
		PASS = 2,          // 수동만 가능한 소나
		BOTH = 3           // 능/수동 모두 가능한 소나
	};

	//
	// 2004.05.12 YSJ
	//
	enum TDetectType {
		ACT_DETECT = 1,     // 능동탐지
		PASS_DETECT = 2     // 수동탐지
	};

	// Sonobuoy Zone Pattern 2005.01.10 YSJ
    enum TZonePattern {
        LINEAR		= 1,    // 선형
        CHEVRON		= 2,    // 쐐기형
        CONTAIN		= 3,    // 상자형
        PRUDENTIAL	= 4,    // 십자형
		FIVESIXFIVE = 5		// 5.6.5 방책(2005.04.04	이용근)
    };

	////////////////////////////////////////////////
    // 탐지 우선순위  2004.10.23 YSJ              //
    ////////////////////////////////////////////////
   	enum PriorityIndex {
         FIRST   = 4,				//시각
         SECOND  = 3,			// ISAR
         THIRD   = 2,
         FOURTH  = 1   
    };
	// 동작 타입 (모의반, 개별 플랫폼)
	enum TEmconOrderType {
		WS_CHOICE=1,
		PLATFORM_CHOICE=2
	};

	// 명령 리스트 
	enum TEmconOperList {
		EMCON_ALPHA=1,
		EMCON_BRAVO=2,
		EMCON_CHARLIE=3,
		EMCON_DELTA=4
	};

	//2004.05.10 구창모 추가
	//기뢰부설소해/중지 구분
	enum TMineType {	
		MINE_STOP = 1, //기뢰부설/소해 중지
		MINE_START = 2  //기뢰부설/소해
	};

	//2004.05.10 구창모 추가
	//기뢰타입및 종류 구분
	enum TMineweaponType{
		MOORED_MINE = 1, //계류기뢰
		BOTTOM_MINE = 2,	//해저기뢰
		CAPTOR_MINE = 3,	//목표추적식 기뢰
		SLMM_MINE	= 4	//자항기뢰
	};

	//2004.05.10 구창모 추가
	//기뢰원 좌표 
	enum TLocationType{
		LOCATION_LONGITUDE = 1, // 좌표(경도).
		LOCATION_LATITUDE = 2 //좌표(위도)
	};

	//2005.12.12 이태경 추가 기뢰구역정보
	enum TMineRouteType {	//기뢰구역정보
		MN_INSTALL	= 1,		//부설구역
		MN_SEARCH	= 2,		//탐색저장구역
		MN_SWEEP	= 3,		//소해저장구역
		MN_TEMP	= 4,		//부설예정구역
		MN_QROUTE	= 5,		//Q-route구역
		MN_DETECT	= 6,		//탐색된 기뢰
		MN_SCROUTE	= 7,		//소해완료구역
		MN_TEMPSEAR	= 8,		//탐색예정구역
		MN_TEMPSWEEP= 9			//소해예정구역

	};

	//2005.12.12 이태경 추가 항로구분
	enum TPortType {	//항로구분
		PORT_MAIN = 1,		//주항로
		PORT_SUB  = 2		//부항로
	};


	// 기동구분 : 이유선 5월 6일 수정
enum TMoveType {
		MT_STOP = 1,				// 기동중지.
		MT_SALLY = 2,				// 출항.
		MT_RETURN = 3,				// 귀환.
		MT_MOVE = 4,				// 기동.
		MT_ROUTE = 5,				// 경로기동.
		MT_AREA = 6,				// 구역기동.
		MT_ALIGN=7,					// 동조기동.
		MT_COLLISION = 8,			// 충돌기동.
		MT_TOW = 9,					// 예인기동.
		MT_FORMMOVE = 10,			// 진형기동.
		MT_RECHARGE = 11,			// 충전.
		MT_ORBIT = 12,				// 선회기동.
		MT_FORM = 13,				// 진형성.
		MT_SINK = 14,				// 침몰중.
		MT_SINKED = 15,				// 침몰.
		MT_FORMADD = 16,			// 진형성 추가.
		MT_TOW_AFTER = 17,			// 예인기동(예인완료후).
		MT_FORMDEL = 18,			// 진형플랫폼삭제.
		MT_ALONGSIDE = 19,			// 접안.
		MT_MAGIC = 20,				// 매직.
		MT_SUPPLY = 21,				// 보급.
		MT_RECOVER = 22,			// 복구.
		MT_BREAKAWAY = 23,			// 이안.
		MT_SEIZURE = 24,			// 나포.
		MT_RELIEF = 25,				// 인명구조.
		MT_BLOCK = 26,				// 차단기동.
		MT_AIRENGAGE = 27,          // 항공기 직접교전.
		MT_CAPTUREDSHIP = 28,		// 나포선박기동.
		MT_TOW_DELAY = 29,			// 예인준비중
		MT_SEIZUREFREE = 30,		// 나포해제.
		MT_MINEINSTALL = 31,		// 기뢰부설기동.
		MT_MINESWEEP = 32,			// 기뢰소해기동.
		MT_MINESTOP = 33,			// 기뢰부설/소해/탐지중지.
		MT_MINESEARCH = 34,			// 기뢰탐지기동
		MT_SONOINSTALL = 35,		// 소노브이 설치기동.
		MT_RECALL = 36,				// 회수	
		MT_RETURN_ROUTE = 37,		// 입항중
		MT_TOW_TARGET = 38,			// 예인중
		MT_DEMAND = 39,				// 수급.
		MT_TOWCANCEL = 40,			// 예인해제
		
		MT_ENGAGE = 41,				// 지정교전 동조기동.
		MT_ASSAULT = 42,			// 항공강습.
		MT_SPCOPER = 43,					// 특수작전기동(침투기동)
		MT_LANDOPER = 44,				// 상륙작전기동
		MT_SPCOPER_STOP= 45,        // 특수작전기동(침투기동 위치유지)
		MT_LANDOPER_STOP = 46,      // 상륙작전기동종료
		MT_ASSAULT_ATTACK = 47,		// 항공강습 결과에 따른 기동
		
		MT_BARGE_RM_DELAY = 48,		// 바지선 철거중
		MT_TOW_POINT = 49,				// 예인기동
		MT_AUTO_RETURN = 50,			// 자동복귀
		MT_HOVERING = 51,					// 호버링
		MT_CTL_RETURN = 52,				// 고속정 통제권 기지로 변경시
		MT_FORM_JOIN = 53,				// 항공기 합류
		MT_CAPTURE_AFTER = 54,		// 나포기동
		MT_RESCUE_DURING = 55,		// 인명구조하는중
		MT_AUTO_ORBIT = 56,				// 선회기동(복귀불가능시)
		MT_HIDING = 57,						// 은폐
		MT_AIR_EMPLOY = 58,					// 무인항공기 기동
		MT_SONOCTRL_MOVE = 59,		// 단순기동(소노브이 통제운용), 2005.04.12, 이용근
		MT_AIR_PA_MODE = 60,			// 무인항공기 수동모드
		MT_REFLOAT = 61,					// 이탈
		MT_VECTOR = 62,					// 항공기 어뢰 공격
		MT_ENGAGE_FINISH = 63,			 // 교전 종료
		MT_BARGE_INSTALL = 64,			// 설치
		MT_BARGE_REMOVAL = 65,		// 철거
		MT_BARGE_RM_END = 66,		// 바지선 철거완료
		MT_FORM_OUT = 67,				// 편대 이탈
		MT_BARGE_INS_END = 68,		// 바지선 설치 완료
		MT_BARGE_INS_DELAY = 69,		// 바지선 설치중
		MT_CAPTURE_POINT = 70,		// 나포기동
		MT_CAPTURE_DELAY = 71,		// 나포준비중
		MT_SALLY_DELAY = 72,		// 출항/이륙준비중
		MT_RETURN_DELAY = 73,		// 입항/복귀준비중
		MT_SALLY_END = 74,			// 출항/이륙완료
		MT_RETURN_END = 75,			// 입항/복귀완료
		MT_RETURN_POINT = 76		// 복귀중
	};

	// 이유선 5월 6일 추가
	// 속력구분.
	enum TSpeedType {

		SPD_MAX = 1,		// 최대 속력.
		SPD_MIN = 2,		// 최소 속력.

		SPD_TACT = 3,		// 작전 속력.
		SPD_ECONO = 4,	// 경제 속력.

		SPD_OSS = 5,		// 최적 음탐 속력.
		SPD_MSS = 6,		// 최대 음탐 속력.

		SPD_SUB_MAX = 7,	// 수상 최대 속력.
		SPD_SUB_MIN = 8,	// 수상 최소 속력.
		SPD_SUB_ECONO = 9,	// 수상 경제 속력.

		SPD_SNORKELING = 10	// 스노켈 속력.
	};

	// 이유선 2004-07-23 추가.
	enum TRouteType {
		ROUTE = 1,						// 경로
		AREA = 2,							// 구역
		WATERCOURSE = 3,			// 협수로
		FORM_AREA = 4,					// 전술기동 구역
		MINE_ROUTE = 5,				// 기뢰Qroute 구역 2005.03.14 구창모 추가
		SWEEP_ROUTE = 6,			// 기뢰소해 구역 2005.03.23 구창모 추가
		TEMP_ROUTE = 7,				// 임시 경로
		SALLY_ROUTE = 8,				// 출항후경로
		ALONGSIDE_ROUTE = 9,		// 접안경로
		BLOCK_ROUTE = 10,			// 차단경로
		AIR_ROUTE = 11,					// 무인항공기 경로
		OPERATION_ROUT = 12,		// 작전 경로
		OPERATION_ARAE = 13,		// 작전 구역
		OPERATION_POINT = 14		// 작전 참조점
	};
	
	// 진형성 타입 이유선 5월 20일 추가 
	enum TFormationType{
		FT_CROSS=1,				// 사열진
		FT_DOWNLENGTH=2,	// 종렬진	(진형1)
		FT_RIGHTWIDTH=3,		// 우횡렬진	(진형3)
		FT_LEFTWIDTH=4,		// 좌횡렬진	(진형4)
		FT_DOUBLE=5,			// 복종렬진	(진형5)
		FT_DIAPER=6,				// 능형진
		FT_BOUNDARY=7,		// 경계진
		FT_ROUND=8,				// 원형진
		FT_RIGHTDOUBLE=9,	// 복우횡렬진			
		FT_LEFTDOUBLE=10,	// 복좌횡렬진	
		FT_NON_FORM=11		// 진형을 이루지 않음

	};

	// 이유선 2004-06-10 수정.
	// 고/심도구분. ( , 잠망경 심도, 최저 심도 )
	enum TElevationType {
		ET_BUSANG = 1,		// 부상 심도. 
		ET_JAMMANG = 2,		// 잠망경 심도.
		ET_MIN = 3,			// 최저 심도.
		ET_MAX = 4,			// 최대 고도.
		ET_MNALT = 5,		// 최소 고도.
		ET_ACRU = 6,			// 순항 고도.
		ET_SNORKELING = 7	// 스노켈 심도.
	};

	// 이유선 2004-10-06 추가.
	// 검색방법
	enum TSearchType {
	   	SCH_VISUAL = 1,		// 시각 검색.
		SCH_DETAIL = 2		// 정밀 검색.
	};

	// 예/배속 구분.
	enum TBelongType{
		BT_SUBORDINATION = 1,	// 예속
		BT_ATTACHMENT = 2		// 배속
	};	

	// 작업구분
	enum TEditing{
		ET_ADD = 1,		// 추가.
		ET_EDIT = 2,		// 편집.
		ET_DELETE = 3	// 삭제.
	};
	
	// 세력구분.
	enum TSide { BLUE=1, RED=2, GREEN=3, YELLOW=4 };

	// 장비 ON/OFF
	enum TOnOff { ON=1, OFF=2 };

	// 교전방법. 2004.04.30 이보영 수정 05.21일 이보영 좌표사격 추가
	enum TEngageMethod { 
			EM_FIRE_STOP = 1,		//교전 중지
			EM_WEAPON_FREE = 2, //자동교전
			EM_TAKE = 3,					//지정교전
			EM_COMMENCE_FIRE = 4,	//직접교전
			EM_WARNING_FIRE = 5,		//경고사격
			EM_POINTER_FIRE = 6,			//좌표지원사격
			EM_ASSAULT = 7	,				//항공강습
			EM_URGENCY = 8,				//어뢰 비상 발사
			EM_HIDING        = 9
	};
	// 발사모드
	enum TEngageMode {
			EM_HIGH = 1, 
			EM_MEDIUM = 2, 
			EM_LOW = 3,
			EM_DEFAULT=4
	};
	// 함포유형 
	enum TGunType { 
			SHIP_GUN = 1,
			SEA_GUN = 2,
			RIFLE = 3			
	};
	// 함포주부포
	enum TGunSubType { 
			MAIN = 1, 
			SUB  = 2 
	};
	// 폭뢰유형 
	enum TDepthChargeSubType { 
			MK9 = 1, 
			MK9S =	2, 
			RBU1200=3
	};
	// EngageAtomic에서 사용하는 값 
	enum TEngageState { 
			READY = 1, 
			ENGAGE = 2, 
			STOP = 3, 
			RECHARGE = 4, 
			RECHARGECHECK = 5, 
			REPAIR = 6, 
			DESTRUCTION = 7 
	};
	// 기총 유형 2004.05.17일 추가
	enum TAirGunType { 
		AAGUN = 1
	};
// 미사일 유형 
	enum TMissileType { 
		AAM = 1,  //대공미사일
		AGM = 2,  //대지미사일
		ASM = 3,  //대함미사일
		ASGM = 4  //대함_대지 공용
	};
	// 미사일 서브 타입
	enum TMissileSubType { 
			AA       = 1,  //
			AG       = 2,  //
			AS       = 3,  //
			CSKUA    = 4,  //
			DEPODNG  = 5,  //
			EXECET   = 6,  //
			HAWK     = 7,  //
			HELLFIRE = 8,  //
			HRPON1C  = 9, //
			HRPON1G  = 10, //
			MSTRL    = 11, //
			NIKE     = 12, //
			NODNG    = 13, //
			RAM      = 14, //
			SAMLET   = 15, //
			SCUD     = 16, //
			SEASP    = 17, //
			SILKWORM = 18, //
			SM2      = 19, //
			STYX     = 20, //
			TOMAHAWK = 21, //
			TRITON   = 22  //
	};
	// HARPOON 유도탄 발사 모드. 2004.05.21 윤인모 추가
	enum THarpoonMode { 
			BOL=1, 
			RBL=2, 
			NO_HRPON 
	};
	// RBL 모드 탐색 패턴. 2004.05.21 윤인모 추가
	enum TRBLPattern { 
			LARGE=1, 
			MEDIUM=2, 
			SMALL=3 
	};
	// 폭탄 타입 2004.05.31일 추가
	enum TBombType { 
			BOMB_GEN = 1,   //일반폭탄
			BOMB_CHM = 2,   //화학폭탄
			BOMB_BIO = 3    //생물학폭탄
	};
	// 로켓 타입 2004.05.31일 추가
	enum TRocketType { 
			ROCKET_GEN   = 1,		 //일반로켓
			ROCKET_CHEM  = 2,	 //화학로켓
			ROCKET_BIO   = 3		 //생물학로켓
	};
	// CIWS 타입
	enum TCiwsType { 
			GEN      = 1,
			AK63     = 2,
			GOAL     = 3,
			PHALX    = 4,
			VULC     = 5,
			ZSU23    = 6
	};
	// DECOY 타입
	enum TDecoyType { 
		 GEN_DECOY = 1
	};
	// 화생방작용제타입
	enum TChemBioType{
			NONE = 0,   //일반탄
			CM   = 1,   //화학탄
			BIO  = 2    //생물학탄
	};
		// 화생방작용제 지속성 여부
	enum TChemBioContinue{
			CONTINUE = 1,         //지속성
			NO_CONTINUE = 2       //비지속성
	};
		// 화생방작용제 액체 기체 여부
	enum TChemBioWaterAir{
			CHEM_WATER = 1, //액체
			CHEM_AIR   = 2  //기체
	};
		// 화생방작용제명
	enum TChemBioName{
			CHEM_GB = 1,
			CHEM_VX = 2,
			CHEM_HL = 3,
			CHEM_AC = 4,
			CHEM_T2 = 5,
			CHEM_ANTH = 6
	};
		//화생방 확산여부
	enum TChemBioSpread{
			SPREAD = 1,  //확산
			NON_SPREAD = 2
	};
		//공기안정도
	enum TAirCondition{
			SAFE     = 1,  //안정
			NEUTRAL  = 2,  //중립
			UNSTABLE = 3   //불안정
	};
	// 은폐 상태
	enum THidingState {
			HS_NORMAL = 1,
			HS_HIDING = 2,
			HS_HIDING_READY = 3,
			HS_HIDING_CANCEL = 4
	};
	enum TEquipType { ET_CIWSCONTROL = 1, ET_COMM = 2, ET_DE = 3, ET_FIRECONTROL = 4, ET_GT = 5, ET_GENERATOR = 6, ET_KNTDS = 7, ET_LAUNCHER = 8, ET_SENSOR = 9, ET_SWITCHBOARD = 10, ET_TORPCONTROL = 11};

	enum TEquipFunction 
	{ EF_COMM = 1, EF_ELECTRIC = 2, EF_ENGINE = 3, EF_KNDTS = 4, EF_SENSOR = 5, EF_WEAPON = 6};

	// Atomic종류.
	// 이용근 : 2004-05-03 (월) : 정비(AT_RECOVERY), 기동군수(AT_MOVESUPPLY) 추가.
	// 이유선 : 2004-06-13 (일) : 진형(AT_FORMATION) 추가.
	enum TAtomicType { AT_DETECT=1, AT_ENGAGE=2, AT_DAMAGE=3, AT_RECOVERY=4, AT_SUPPLY=5, AT_MOVE=6, AT_FORMATION=7 ,AT_MINE=8 };

	// CIWS, 기총, 소병기, 20mm함포탄, 30mm함포탄, 40mm함포탄, 76mm함포탄, 127mm 함포탄.
	enum TAmmunitionType { AMMU_GIWS=1, AMMU_AIRGUN=2, AMMU_RIFLE=3, AMMU_GUN20=4, AMMU_GUN30=5, AMMU_GUN40=6, AMMU_GUN76=7, AMMU_GUN127=8,
	AMMU_GUN14=9, AMMU_GUN85=10, AMMU_GUN100=11, AMMU_GUN122=12, AMMU_GUN130=13, AMMU_GUN155=14, AMMU_GUN170=15, AMMU_GUN240=16, AMMU_GUN76_2=17,
	AMMU_GUN90, AMMU_GUN20VAL, AMMU_GUN82, AMMU_GUN57, AMMU_GUN37, AMMU_GUN25};

	// 직주어뢰, 음향어뢰, 선유도어뢰.
	enum TTorpedoType { 
			TORP_STRAIGHT = 1, 
			TORP_SONAR    = 2, 
			TORP_LINE     = 3,
//			TORP_ASROC    = 4,
//			TORP_BLUE     = 5   // 청상어
	};

	enum TTorpedoSubType{
			TORP_ASROC    = 1, //ASROC
			TORP_ET53	  = 2, //ET53
			TORP_ET80     = 3, //ET80
			TORP_MK44     = 4, //MK44
			TORP_SUT      = 5, //SUT
			TORP_YU       = 6, //YU
			TORP_K745     = 7, //K745   청상어
			TORP_CAPTOR   = 8  //CAPTOR			
	};

	// 일반폭뢰, 소형폭뢰.
	enum TDepthChargeType {
			DC_GENERAL=1, 
			DC_SMALL=2, 
			DC_RBU=3 
	};

	// 경유(디젤), 가솔린, 항공유 (2004-06-09 (수) 추가).
	enum TOilType { OIL_DIESEL=1, OIL_GASOLINE=2, OIL_AIROIL=3 };


		// 군수품 구분 (자함용, 지원용,무장)
	enum TMunitionType { MUNI_SELF = 1, MUNI_SUPPLY = 2,MUNI_LAUNCHER = 3};

	// 보급 구분. (기동군수, 해상계류, 기지보급)
	enum TSupportType { SUPPLY_MOVE = 1, SUPPLY_MOORING = 2, SUPPLY_BASE = 3};

	// 기동군수 수급패턴(좌현, 우현)
	enum TSupportPattern { SP_LEFT = 1, SP_RIGHT = 2};

	// 보급중지 및 불가 타입.
	enum TSupplyStop 
	{ 
		SS_NORMAL = 1,				//정상중지
		SS_EMERGENCY = 2,		//긴급중지
		SS_DISTANCE = 3,			//보급거리 초과
		SS_LACK = 4,					//보급품 부족
		SS_ATTIUDE = 5,				//태세
		SS_DAMAGE = 6,				//손상
		SS_BOTH = 7,					//동시이송불가
		SS_CART = 8,					//탄약이송장비 미보유
		SS_WAVE = 9,					//해상 상태
		SS_SHIP  = 10,				//기동군수 불가 함정
		SS_EXCESS = 11				//적재가능용량 초과
	};
	
	// 기동체계 수리부속.
	enum TMoveRepair { CLAMP = 1, CLAMP_HOSE, CONVERTER_M, COPPER_PROFILE, FO_FILTER, FILLING_BOTTLE, GE_PUMP_IMPELIER, HOSE, IMPELLER, INJ_ASSY,
			          INJECTOR, LSMP, NOSSLE_ASSY, OIL_FILTER_ELEMENT, PAPER_INSERT, RUBBER_HOSE, SCREW, SPARK_PULUG, STRAINER, THROW_AWAY_FILTER };

	// 탐지체계 수리부속.
	enum TDetectRepair { CRYSTAL_D = 1, CONNECTOR_PCB_D, CONVERTER_D, DATA_STORAGE_PCB_D, FUSE_D, GUNN_OSC_D, INTER_FRENCE_REJECT_D, INVERTER_D,
				LAMP_D, LOG_VIDED_AMP_D, MAGNETRON_D, POWER_CONTRCAL_D, POWER_SUPPLY_D, PRF_GEN_PCB_D, SWEEP_GEN_D, TIMING_CONTROL_D, 
				TR_LIMITER_D, TUBE_D, TUBE_TIIYRATRON_D, VRM_PCB_D };

	// 무장체계 수리부속.
   	enum TWeaponRepair { ARMING_CONNECTOR = 1, BATTERY, BLOCK, BOLT, CHUT_ASSY, CIRCUIT_CARD, CRANK, EXTRACTOR, EXTRACTOR_SET, FEEDER_ASSY, 
			               LEVER, LEVER_ASSY, LINK_CHUTE_ASSY, LOCK_BREECH, PIN, PIN_FIRING, SEAR, SOLENDID_ASSY, SPRING, SPRING_DRIVING };

	// 통신체계 수리부속.
	enum TCommRepair { CRYSTAL_C = 1, CONNECTOR_PCB_C, CONVERTER_C, DATA_STORAGE_PCB_C, FUSE_C, GUNN_OSC_C, INTER_FRENCE_REJECT_C, INVERTER_C,
				LAMP_C, LOG_VIDED_AMP_C, MAGNETRON_C, POWER_CONTRCAL_C, POWER_SUPPLY_C, PRF_GEN_PCB_C, SWEEP_GEN_C, TIMING_CONTROL_C, 
			  	TR_LIMITER_C, TUBE_C, TUBE_TIIYRATRON_C, VRM_PCB_C };
	
	// 수리 구분 : 입고정비, 이동정비반 정비, 자체정비
	enum TRecoveryPattern {RP_BASE_REPAIR = 1, RP_REPAIRMAN = 2,  RP_SELF_REPAIR = 3};
	
	//장비 손상 정도(자체정비, M/F 교체, 부속 교체)
	enum TDamageEquip { DE_SELF = 1, DE_MF = 2, DE_REPAIR = 3};

	//
	// ---> 이용근 : 2004-05-04 (화).

	// 이용근 : 2004-06-14 (월) : 보고서 타입 추가.
	// 경로설정 현황 보고서, 구역설정 현황 보고서, 진형성 현황 보고서, 침몰시작 보고, 침몰(격추)완료 보고
	// 공수급 보고서, 군수현황 보고서.
	enum TReportType {		RPT_ROUTE=100, 		RPT_AREA=101,		RPT_FORMATION=102, 		RPT_SINKING=103, RPT_SINK=104, RPT_SUPPLY=400, RPT_STATE=401 };
	// 이용근 : 2004-05-24 (월).
	// 정비 가능 또는 불가능 타입.
	

	// 수리불가 사유 --> 손상율 초과(입고정비 요망), 수리부속 부족, M/F 장비 부족, 정박함정이 아님, 수리시설이 없음, 이동정비반 없음, 
	//                   수리인원 없음, 수리가능거리 초과, 중지명령.
	enum TDontRecovery { DR_EXCESS = 1, DR_REPAIR_LACK = 2, DR_MF_LACK = 3, DR_PORT = 4, DR_INSTALLATION = 5, DR_MOVEREPAIR = 6,
						 DR_REPAIRMAN = 7, DR_DISTANCE = 8, DR_STOP = 9};

	// 통제 손상복구 체계. (기동체계, 탐지체계, 무장체계, C4I체계, 부두, 활주로, 탄약저장시설, 유류저장시설, 보급품저장시설, 지하함정대피시설, 격납고, 수리창) 2005.04.06 정재욱 수정
	enum TDamagePart { DP_CRAFT=1, DP_SENSOR=2, DP_WEAPON=3, DP_C4I=4, DP_PIER=5, DP_RUNWAY=6, DP_AMMO=7, DP_OIL=8, DP_SUPPLY=9, DP_CAVE=10, DP_HANGAR=11, DP_REPAIR=12};

	// 손상 위치 정재욱 2004.09.14 추가
	enum TDamageArea { DA_L1=100, DA_L2=200, DA_L3=300, DA_L4 =400, DA_S1=10, DA_S2=20, DA_A1=1, DA_A2=2, DA_A3=3, DA_A4=4 };

	// 손상 정도. (정상, 경파, 중파, 대파) 2005. 07. 21 정재욱
	enum TDamageDegree { DD_NORMAL =1, DD_LIGHT = 2, DD_MIDDLE=3, DD_HEAVY };

	// 인원 손상. (사망, 부상, 실종/포로) 2004. 05. 11 정재욱
	enum TLossManType { LMT_DEATH=1, LMT_WOUND=2, LMT_MISSING=3 };

	//부대형태 SubType (성분작전,해상전투,항공,잠수함,연안방어,해상군수지원,조기경보,구조전,기지,특수전,연합사,조선인민공화국,작전사,해병대)  이태경 추가 05 .21
	enum TUnitType { OPER=1, SEABATTLE = 2, AVIATION =3, SUBMARINE_UT= 4,DEFENSE=5,SUPPLY=6,ALERT=7, RESCUE=8,  BASE_UT=9, SFS=10, CFC=11,KPA=12,INFAN=13,CTF=90,MARINE=91};
	
	//부대크기   // 연합사,조선인민공화국,작전사,함대,전단,전대,단대
	enum TUnitSize { 		CFC_SIZE	= 1,CNOC_SIZE	= 2, FLEET_SIZE	= 3, FLOT_SIZE	= 4, SQUA_SIZE	= 5, SSQUA_SIZE	= 6     };  
	
	//계획관련 상태정보    계획,탑재,침투/돌격/실시,삭제
	enum TPlanState {  PL_PLAN    = 1, PL_EMBAR	= 2, PL_EXECUTE = 3, PL_DELETE = 4	};  

	//2004.06.05 이태경 추가(특수전팀 침투방법)
	enum TInfiltType {
						CRRC=1,			//고무보트
						SDV=2,
						RIB=3,
						SWIM=4,			//수영
						SSM_S=5,		//반잠수정
						LAND_DAY=6,		//육상(낮)
						LAND_NIGHT=7,	//육상(밤)
						AIRDIRECT=8		//항공침투
	};
		// Net Listener Type.
	enum TNETType { ENGINE_SIDE, UI_SIDE };

	// Connection 상태.
	enum TCStatus { DISCONNECTED = 0, CONNECTED = 1, UIC_REFRESH = 2, UIS_REFRESH = 3 };

	// 인사 : 부상자후송, 부상자 이송, 부상자 회복
	enum TPersonType { PERSON_EVACUAT =1,PERSON_TRANSFER =2,PERSON_REVIVE =3,PERSON_EMBAR =4  };

	
	/* 부상인원, 사망인원,실종인원, 후송인원, 편승(수용)인원,증가인원,감소인원 ,예비인원, 회복인원,동원인원  */	
	/*	2005.12.16
	enum TPeopleType {	PEOPLE_INJURY	= 731,	PEOPLE_DEATH	= 732,		PEOPLE_LOSS		= 733,	PEOPLE_EVACUAT	= 734,	PEOPLE_EMBAR	= 735,
						PEOPLE_INCREASE = 736,	PEOPLE_DECREASE	= 737,		PEOPLE_RESERVE	= 738,	PEOPLE_REVIVE	= 739,	PEOPLE_SUMMONS	= 740};	
	*/

	// 전장환경 타입 2004.10.05 구창모 추가
	// 전장환경 타입
	enum TEnvType {
		ET_SEA = 1,				// 해양환경
		ET_AIR = 2,					// 공중환경
		ET_LAND = 3,				// 장애물
		ET_ENV_AREA = 4,		// 해군 전장환경 구역
		ET_DEPTH = 5,			// 수심
		ET_OPER_AREA = 6,	// 작전구역
	};

	enum TEnvSubType 
	{ 
		OBSTACLE = 1,				//정치어망
		BARRIER = 2,					//용치
		DEPTHAREA = 3				//저수심 구역 
	};		

	// 항공강습에 의한 명령타입(시작/취소/실패/성공/중지)
	enum TAssaultType { START=1, CANCEL = 2, FAIL =3,SUCCESS=4, BROKEN=5};

	// 인원 : 장교, 부사관, 병사,민간인,수리요원.
	enum TCrewType {OFFICER=1,	NCO=2,	ENLISTEE=3, PEOPLE = 4, REPCAP=5};
	
	// 인원 : 장교, 부사관, 병사.
	/*2004 12.16
	enum TCrewmanType 
	{
						CREW_OFFICER=1,			CREW_PETTY=2,			CREW_RANKS=3, 
	                    INJURY_OFFICER=4,			INJURY_PETTY=5,			INJURY_RANKS=6, 
	                    DEATH_OFFICER=7,			DEATH_PETTY=8,			DEATH_RANKS=9, 
	                    LOSS_OFFICER=10,			LOSS_PETTY=11,		LOSS_RANKS=12, 
	                    EVACUAT_OFFICER=13,	EVACUAT_PETTY=14,	EVACUAT_RANKS=15, 
	                    EMBAR_OFFICER=16,		EMBAR_PETTY=17,		EMBAR_RANKS=18, 
	                    INCREASE_OFFICER=19,	INCREASE_PETTY=20,	INCREASE_RANKS=21, 
	                    DECREASE_OFFICER=22,	DECREASE_PETTY=23,	DECREASE_RANKS=24, 
	                    RESERVE_OFFICER=25,	RESERVE_PETTY=26,	RESERVE_RANKS=27, 
	                    REVIVE_OFFICER=28,		REVIVE_PETTY=29,		REVIVE_RANKS=30,
	                    SUMMONS_OFFICER=31,	SUMMONS_PETTY=32,	SUMMONS_RANKS=33,
	};
	*/
	//장비의 사용 유무
	enum TOperMode { POSSIBLE = 1, IMPOSSIBLE = 2};

	// 기지의 함대사 보유여부 1:있음 2:없음
	enum TFleetHoldType {  LOCATE=1,	LACK=2	};

	// 특수부대 임무타입 : 정찰감시,타격,장애물제거
	enum TSpcMissionType { EXAMINE=1,	EXPLOSION=2,	REMOVE=3,	MINEREMOVE=4	};
	 // *********************************
    // 자동, 수동 기능  2005.01.06 YSJ;			1자동, 2수동
    // *********************************
	enum TOperationMode {        AUTO=1,    NON_AUTO=2         };
   
	///////////////////////추가
	// 지하함정 대피구분		2005.2.28
	enum TInPort {
		TP_PIER = 1,		// 부두
		TP_NOT_INPORT = 2,	// 정박하지 않은 함정
		TP_BUNKER = 3,		// 지하함정 대피소
	};
	// 기지 시설. (부두, 활주로, 무장체계, 탐지체계, C4I체계, 탄약 저장시설, 유류 저장시설, 보급품 저장시설, 지하함정대피시설, 격납고, 수리시설, 병원시설, 예비대) 2005.02.28 정재욱 
	enum TBaseSector  { 
		BS_PIER = 1, BS_RUNWAY = 2, BS_WEAPON = 3, BS_SENSOR = 4, BS_C4I = 5, BS_AMMO = 6, BS_OIL = 7, BS_SUPPLY = 8, BS_CAVE = 9, BS_HANGAR = 10, 
						 BS_REPAIR = 11, BS_HOSPITAL = 12, BS_RESERVE = 13,BS_AUTO = 100
	};
	
	/////////////////////// 항공기 임무////////////////////////////
	/////////////////////////////////////////////////////////////////
	// 기타0
	enum TAirMission {
		AM_NORMAL						= 1,	// 기본무장
		AM_PATROL						= 2,	// 초계임무
		AM_SHIP							= 3,	// 대함전_1
		AM_SHIP2							= 4,	// 대함전_2
		AM_SUB								= 5,	// 대잠전_1
		AM_SUB2							= 6,	// 대잠전_2
		AM_MINE							= 7,	// 기뢰부설_1
		AM_MINE2							= 8,	// 기뢰부설_2
		AM_ASSAULT						= 9,	// 항공강습	
		AM_APP_SUPP					= 10,	// 근접항공지원
		AM_INTERCEPT					= 11, 	// 공중요격
		AM_CHEMICAL					= 12,	// 화학전
		AM_PAT_SURF					= 13,	// 대함초계
		AM_PAT_SUB						= 14	// 대잠초계

	};
	enum TAirP3CMission {		//P3C=3130
		APM_NORMAL						= 1,	// 기본무장
		APM_PATROL						= 2,	// 초계임무
		APM_SHIP							= 3,	// 대함전_1
		APM_SHIP2						= 4,	// 대함전_2
		APM_SUB							= 5,	// 대잠전_1
		APM_SUB2							= 6,	// 대잠전_2
		APM_MINE							= 7,	// 기뢰부설_1
		APM_MINE2						= 8,	// 기뢰부설_2
		APM_MMINE						= 15,	// 계류기뢰부설_1
		APM_MMINE2						= 16	// 계류기뢰부설_2

	};
	enum TAirLynxMission {	//LYNX=3210,
		ALM_NORMAL					= 1,	// 기본무장
		ALM_SHIP						= 3,	// 대함전
		ALM_SUB						= 5,	// 대잠전
		ALM_SUB2						=6,	//대잠전2
		ALM_PAT_SURF				= 13,	// 대함초계
		ALM_PAT_SUB				= 14	// 대잠초계
	};
	//MIG                         = 3102,
	//FIGHTER                     = 3100
	enum TAirFighterMission { 
		AFM_NORMAL						= 1,	// 기본무장
		AFM_ASSAULT					= 9,	// 항공강습	
		AFM_APP_SUPP					= 10,	// 근접항공지원
		AFM_INTERCEPT					= 11 	// 공중요격
	};
	//	SU                          = 3103,		// 수호이기
	enum TAirSUMission {	
		ASM_NORMAL						= 1,	// 기본무장
		ASM_ASSAULT					= 9,	// 항공강습	
		ASM_APP_SUPP					= 10,	// 근접항공지원
		ASM_INTERCEPT					= 11,	// 공중요격
		ASM_CHEMICAL					= 12	// 화학전
	};
	//	IL28                        = 3122,			// IL-28폭격기
	enum TAirIL28Mission {
		AIM_NORMAL					= 1,	// 기본무장
		AIM_ASSAULT					= 9,	// 항공강습	
		AIM_CHEMICAL				= 12	// 화학전
	};
//	APACHI                      = 3200,		// 아파치
	enum TAirApachiMission {
		AAM_NORMAL						= 1,	// 기본무장
		AAM_APP_SUPP					= 10	// 근접항공지원
	};
	/////////////////////// 잠수함 임무////////////////////////////
	/////////////////////////////////////////////////////////////////
	enum TSubMission {
		SM_TORP						= 1,	// 어뢰 단독 적재
		SM_LAY							= 2,	// 해저 기뢰 부설 적재
		SM_MIX							= 3	// 혼합 적재
	};

	 enum TYesNo {
        YES = 1,
        NO = 2
    };

	 enum TTargetType {
        SURFACE_TARGET   = 1,  // 수상표적
        SUBMARINE_TRACK  = 2,  // 잠수함 항적
        AIRCRAFT_TRACK   = 3,  // 항공기항적
        TEL_TARGET             = 4,  // TEL
        SEASHORE_GUN     = 5,  // 해안포
        SEASHORE_RADAR   = 6,  // 해안 레이다 시설
        LAND_TROOPS      = 7   // 지상 병력
	 };

	 enum TInformationType {
        SATELLITE_INFO  = 1,  // 인공위성 정보
        AIRFORCE_INFO   = 2,  // 공군정보
        LANDARMY_INFO   = 3,  // 육군정보
        UNION_INFO      = 4,  // 연합정보
        SPY_INFO        = 5   // 첩보
	 };
    enum TTargetSize {
        BIG_SIZE    = 1,      // 대
        MIDDLE_SIZE = 2,      // 중
        SMALL_SIZE  = 3       // 소
    };
	/////////////////////// 항공기 임무 끝////////////////////////////
	/////////////////////////////////////////////////////////////////
	// 플랫폼 생성 구분
	enum TPlatformCreate{
		INIT_PLATFORM = 1,		// 초기화 생성 플랫폼
		TEMP_PLATFORM = 2,		// 임시 생성 플랫폼
		NON_PLATFORM=3			// 플랫폼이 아닌 객체
	};
	// 수상함(바지선) 설치/철거 구분
	enum TInstallationType {
		IT_MEANINGLESS = 1,		// 관계없음
		IT_INSTALL = 2,				// 설치
		IT_REMOVAL = 3				// 철거
	};
	//이동정비반 인원타입
	enum TMoveRepcapType { 
		MoveRepcap=1				//수리요원
	};
};

#endif
