#ifndef _CP_ORDER_H
#define _CP_ORDER_H


class COrder {

public : 

	//////////////////////////////
	//	Packet의 명령코드.
	//////////////////////////////

	enum TOrderCode {

		////////////////////////////////////////
		// 	NMS 및 Network관련 명령코드.
		////////////////////////////////////////

		NMS_CONNET_REQ=9101,	// 접속요청.
		NMS_CONNET_ACK=9102,	// 접속응답.

		NMS_DISCON_REQ=9111,	// 종료요청.
		NMS_DISCON_ACK=9112,	// 종료응답.

		NMS_CLTDIS_REQ=9113,	// 특정노드강제종료요청.
		NMS_CLTDIS_ACK=9114,	// 특정노드강제종료응답.

		NMS_UIDIS_REQ=9115,		// UI Server 강제종료요청.
		NMS_UIDIS_ACK=9116,		// UI Server 강제종료응답.

		NMS_QRYUM_REQ=9201,		// UserMap 정보요청.
		NMS_QRYUM_ACK=9202,		// UserMap 정보요청결과.
		NMS_QRYUM_EOF=9203,		// UserMap 정보의 EOF.

		NMS_SELUM_REQ=9204,		// 특정 UI Server의 UserMap정보 요청.
		NMS_SELUM_ACK=9205,		// 특정 UI Server의 UserMap정보 응답.
		NMS_SELUM_EOF=9206,		// UserMap 정보의 EOF.

		NMS_ADDUM_REQ=9211,		// UserMap 사용자 추가요청.
		NMS_ADDUM_ACK=9212,		// UserMap 사용자 추가응답.

		NMS_DELUM_REQ=9221,		// UserMap 사용자 삭제요청.
		NMS_DELUM_ACK=9222,		// UserMap 사용자 삭제응답.

		NMS_MODUM_REQ=9231,		// UserMap 사용자 수정요청.
		NMS_MODUM_ACK=9232,		// UserMap 사용자 수정응답.

		NMS_QRYPKT_REQ=9301,	// 특정노드의 송수신량 조회. 
		NMS_QRYPKT_ACK=9302,	// 특정노드의 송수신량 응답.

		NMS_QRYRES_REQ=9311,	// 특정서버의 자원상황조회.
		NMS_QRYRES_ACK=9312,	// 특정서버의 자원상황응답.

		NMS_PAUSE_REQ=9001,		// 시스템중지요청.
		NMS_PAUSE_ACK=9002,		// 시스템중지응답.

		NMS_RESUME_REQ=9011,	// 시스템제개요청.
		NMS_RESUME_ACK=9012,	// 시스템제재응답.


		////////////////////////////////////////
		//	연습통제도구관련 명령코드.
		////////////////////////////////////////

		CTL_GAME_START=8900,		// 게임시작
		CTL_INIT_FORCE=8901,		// 세력초기화
		CTL_GAME_SPEED=8902,		// 모의속도 변경
		CTL_GAME_PAUSE=8903,		// 모의엔진 일시정지
		CTL_GAME_RESUME=8904,		// 일시정지된 엔진 재시작


		////////////////////////////////////////
		//	모의 Engine관련 명령코드.
		////////////////////////////////////////
		
		// Oerder Packets.

		ORD_MOVE_RETURN=1110,		// 귀환/입항/복귀.
		ORD_MOVE_SALLY=1112,		// 출격/이륙.
		ORD_MOVE=1120,				// 기동(침로,좌표)
		ORD_CHNG_FORM=1130,			// 진형변경.
		ORD_ADD_TO_FORM=1131,		// 플랫폼 진형추가.
		ORD_MOVE_SPECL=1140,		// 기동유형구분에 따른 기동. (진형성, 경로, 구역...)
		ORD_MAKE_ROUTE=1150,		// 경로설정.
		ORD_MAKE_AREA=1151,			// 구역설정.

		ORD_SENSOR_ONOFF=1210,		// RADAR ON/OFF.
		ORD_YEILD_SNV=1220,			// 소노브이 인계/인수.
		ORD_EMCON_ONOFF=1230,		// EMCON방책 시작/정지.

		ORD_FIRE_WEAPON=1310,		// 무장 발사/중지.
		ORD_FIRE_DART=1320,			// 발사체 발사/중지.
		ORD_PLAN_AIRA=1330,			// 항공강습 계획/실시.
		ORD_EXEC_ARIA=1331,			// 항공강습 시작/중지.

		ORD_EMB_LNDFRC=1410,		// 상륙부대 탑재(계획).
		ORD_CNL_LNDFRC=1411,		// 상륙부대 탑재(계획) 취소.
		ORD_EMB_RANGER=1420,		// 특수부대 탑재(계획).
		ORD_CNL_RANGER=1421,		// 특수부대 탑재(계획) 취소.
		ORD_EMB_MMUN=1430,			// 기동군수 물자(유류, 탄약, 수리부속, 인원) 탑재/변경.
		ORD_STOP_MMUN=1431,			// 기동군수 물자 공수급 중지.

		ORD_MAKE_UNIT=1500,			// 부대편성.
		ORD_CHNG_UNIT=1501,			// 부대변경.
		ORD_CHNG_CSHIP=1502,		// 통제함소 변경.
		ORD_CHNG_CNTL=1503,			// 통제권 변경.
		ORD_CHNG_PLTINF=1504,		// 플랫폼 정보/자원 변경.
		ORD_CHNG_WARENV=1505,		// 전장환경 변경.


		// GT Packets

		GT_INIT_MPLAT=2100,			// 기동플랫폼 초기화.
		GT_INIT_EPLAT=2101,			// 탑제플랫폼 초기화.
		GT_INIT_GROUP=2102,			// 플랫폼그룹 초기화.
		GT_MOVE=2110,				// 수상함/잠수함/항공기/육상차량기동.
		GT_TOW_MOVE=2120,			// 예인기동.
		GT_MOVE_SPECL=2140,			// 기동유형구분에 따른 기동. (진형성, 경로, 구역...)
		GT_MAKE_ROUTE=2150,			// 경로설정.
		GT_MAKE_AREA=2151,			// 구역설정.

		GT_INIT_SENSOR=2200,		// 탐지장비 초기화.
		GT_SENSOR_ONOFF=2210,		// RADAR ON/OFF.
		GT_YEILD_SNV=2220,			// 소노브이 인계/인수.
		GT_SENSOR_RESULT=2230,		// RADAR 탐지 결과.

		GT_INIT_WEAPON=2300,		// 무장 초기화.
		GT_FIRE_WEAPON=2310,		// 무장 발사/중지.
		GT_CONT_WEAPON=2311,		// 무장 발사 계속.
		GT_FIRE_DART=2320,			// 발사체 발사/중지.
		GT_PLAN_AIRA=2330,			// 항공강습 계획/실시.
		GT_EXEC_AIRA=2331,			// 항공강습 시작/중지.
		GT_DAMAGE=2399,				// 플랫폼,탐지장비,무장에 대한 송상정보.

		GT_EMB_LNDFRC=2410,			// 상륙부대 탑재(계획).
		GT_CNL_LNDFRC=2411,			// 상륙부대 탑재(계획) 취소.
		GT_EMB_RANGER=2420,			// 특수부대 탑재(계획).
		GT_CNL_RANGER=2421,			// 특수부대 탑재(계획) 취소.
		GT_EMB_MMUN=2430,			// 기동군수 물자(유류, 탄약, 수리부속, 인원) 탑재/변경.
		GT_STOP_MMUN=2431,			// 기동군수 물자 공수급 중지.

		GT_MAKE_UNIT=2500,			// 부대편성.
		GT_CHNG_UNIT=2501,			// 부대변경.
		GT_CHNG_CSHIP=2502,			// 통제함소 변경.
		GT_CHNG_CNTL=2503,			// 통제권 변경.
		GT_CHNG_PLTINF=2504,		// 플랫폼 정보/자원 변경.
		GT_CHNG_WARENV=2505,		// 전장환경 변경.


		// Report Packet.

		RPT_AIR_MISSION=3112,		// 항공임무 보고서.
		RPT_MAKE_FORM=3130,			// 함정 진형성, 항공기 편대형성 보고서.
		RPT_MAKE_ROUTE=3150,		// 기동경로 설정 보고서.
		RPT_MAKE_AREA=3151,			// 기동구역 설정 보고서.

		RPT_SENSOR_STAT=3210,		// 탐지장비 작동현황 보고서.
		RPT_ACTIVE_RESULT=3203,		// 능동접촉현황 보고서.
		RPT_ES_RESULT=3204,			// ES 접촉현황 보고서.
		RPT_ASONAR_RESULT=3205,		// 능동 음향 접촉 보고서.
		RPT_PSONAR_RESULT=3206,		// 수동 음향 접촉 보고서.
		RPT_EA_STAT=3207,			// 전자전 운용현황 보고서.

		RPT_ENGAGE_HIST=3300,		// 교전이력 보고서.
		RPT_WPNOPER_STAT=3310,		// 무장운용 현황 보고서.
		RPT_GUNOPER_STAT=3302,		// 함포운용 현황 보고서.
		RPT_TORPER_STAT=3303,		// 어뢰운용 현황 보고서.
		RPT_LDN_MISSION=3304,		// 상륙전 임무 보고서.
		RPT_RANGER_MISSION=3305,	// 특수전 임무 보고서.

		RPT_MUN_STAT=3401,			// 군수현황 보고서.
		RPT_CARRY_STAT=3402,		// 수송현황 보고서.
		RPT_FUELSPLY_STAT=3403,		// 유류보급 현황 보고서.
		RPT_MUNSPLY_STAT=3404,		// 탄약보급 보고서.
		RPT_ARM_STAT=3405,			// 함정병력 현황 보고서.


		// Simple Report.

		SR_TAKEOFF=4112,			// 항공기 이륙보고.
		SR_TAKEON=4114,				// 항공기 복귀/착륙 보고.
		SR_DONT_MOVE=4122,			// 기동불가 보고.
		SR_SUB_DONT_MOVE=4123,		// 기동불가 보고 (잠수함 충전시).

		SR_MAKE_FORM=4140,			// 진형성/편대형성 보고.
		SR_TOW_MOVE=4141,			// 예인기동 시작보고.
		SR_INSTALL_MINE=4142,		// 기뢰부설 보고.
		SR_INSTALL_SNV=4144,		// 소노브이 설치 보고.
		SR_LND_ATTACK=4145,			// 상륙돌격 보고.
		SR_RANGER_INFT=4146,		// 특수부대 침투 보고.

		SR_SENSOR_ONOFF=4210,		// 탐지장비 작동 보고.
		SR_YEILD_SNV=4220,			// 소노브이 인계/인수.
		SR_EMCON_ONOFF=4230,		// EMCON방책 시작/정지.
		SR_DONT_DETECT=4240,		// 탐지불가 보고

		SR_FIRE_WEAPON=4310,		// 무장 발사/중지 보고.
		SR_FIRE_FAIL=4311,			// 무장 발사 실패 보고.
		SR_FIRE_DEFENSE=4320,		// 유도탄/어뢰 대한책 발사보고.
		SR_DAMAGE=4399,				// 피해평가 보고.

		SR_EMB_LNDFRC=4410,			// 상륙부대 탑재 보고.
		SR_EMB_RANGER=4420,			// 특수부대 탑재 보고.
		SR_EMB_MMUN=4430,			// 기동군수 물자 탑재 보고.
		SR_SPLY_MUN=4440			// 물자공수급 보고.

	};


	////////////////////////////// 
	//	Packet의 항목 Code.
	//////////////////////////////

	enum TItemCode {

		MOVE_TYPE=1,				// 기동 구분.
		PLAT_TYPE=2,				// 플랫폼 구분.
		PLAT_CATE=3,				// 플랫폼 분류.
		PLAT_STYL=4,				// 플랫폼 유형.

		PLAT_ID=5,					// 시나리오에서 정의된 플랫폼의 식별자.
		GRP_ID=6,					// 진형성/편대형성 및 기타 그룹의 식별자.

		PLAT_BEHV=7,				// 플랫폼 태세.
		PLAT_PWR=8,					// 플랫폼의 지탱능력.

		SPEED=9,					// 지정속력.
		SPEED_TYPE=10,				// 속력구분 (지정속력, 최대속력, 경제 속력 등... 인덱스)
		COURSE=11,					// 방위(침로).

		ALTITUDE=12,				// 고도/심도.
		ALTITUDE_TYPE=13,			// 고도/심도 구분.	
		LONGITUDE=14,				// 좌표(경도).
		LATITUDE=114,				// 좌표(위도).

		PAT_NAME=15,				// 명칭(진형, 경로, 구역, 그룹, 소노브이방책 등...)
		GRP_COORD=115,				// 그룹좌표.
		PATTERN=16,					// 패턴(진형성, 편대형성, 소노브이 설치, 기뢰부설)
		DISTANCE=17,				// 대상 플랫폼과의 거리.
		INTERVAL=18,				// 대상플랫폼과 유지할 거리.
		NOISE=19,					// 수상함/잠수함 기동시 속력별 소음.
		PAT_ID=20,					// 명칭에 대한 식별자.
		
		DEST_PLAT_TYPE=21,			// 대상(표적)플랫폼 구분.
		DEST_PLAT_CATE=22,			// 대상(표적)플랫폼 분류.
		DEST_PLAT_STYL=23,			// 대상(표적)플랫폼 유형.

		DEST_PLAT_ID=24,			// 대상(표적)플랫폼 식별자.

		MISSION_ID=25,				// 임무 식별자.
		CMD_UNIT_ID=26,				// 지휘통제부대 식별자.
		ACPT_UNIT_ID=27,			// 인수부대 식별자.

		BASE_ID=28,					// 모기지식별자.
		CALLSIGN=29,				// 호출부호(Call Sign).
		FUEL_QNTY_RATE=30,			// 유류 잔여율.
		BAT_CHRG_RATE=31,			// 베터리 충전률.
		
		FAIL_REASON=32,				// 기동/탐지/교전 불가사유(인덱스)

		SENSOR_CATE=33,				// 탐지/통신 장비 분류.		
		SENSOR_STYL=34,				// 탐지/통신 장비 유형.
		SENSOR_ID=35,				// 탐지/통신 장비 식별자.

		OPER_TYPE=36,				// 작동구분.
		OPER_CAPTY=37,				// 운용능력.
		OPER_MODE=38,				// 동작모드.

		TRACK_ID=39,				// 접촉항적 식별자.
		EWAVE_STYL=40,				// 전자파유형.

		SIDE=41,					// 세력구분.
		TIME_LIMIT=44,				// 동작시간 (소노브이 기뢰 설치후 동작시간)
		CABLE_LEN=45,				// 케이블 길이 (가변소나, 예인소나 투하 길이)

		WEAPON_CATE=46,				// 무장분류.
		WEAPON_STYL=47,				// 무장유형(무장분류별 타입.)
		WEAPON_ID=48,				// 무장 식별자.

		ENGAGE_TYPE=49,				// 교전구분.
		FIRE_MODE=50,				// 발사모드. (함포, 유도탄..)
		NUM_OF_FIRE=51,				// 발사탄수, 기뢰부설 수량.

		SEEK_ON_DIST=52,			// Seeker 작동거리.
		SEEK_OFF_DIST=53,			// Seeker 정지거리.

		FIRE_DELAY=54,				// 발사 지연시간.
		DEFENSE_STYL=55,			// 대항책 유형.

		DAMAGED_PART=56,			// 손상부위.
		DAMAGE_RATE=57,				// 손상, 소해율.
		SUM_OF_DAMAGE=58,			// 누적 손상율/소해율.

		NUM_OF_HIT=59,				// 명중탄수.
		DAMAGE_DEGREE=60,			// 송상정도.

		EQUIP_STYL=61,				// 장비유형.
		NUMERIC=62,					// 수치값 (장비수량, 그룹참여 플랫폼수, 진형 순번...등)

		STOCK=63,					// 보유량.
		CURRENT_SUPPLY=64,			// 현재 수급량.
		PROC_TIME=65,				// 처리를 수행하기 위한 지정 일자/시간.
		
		ENV_STYL=66,				// 전장환경 유형.
		ENV_VALUE=67,				// 전장환경 값.

		DEST_SPEED=68,				// 대상(표적)플랫폼의 지정속력.
		DEST_SPEED_TYPE=69,			// 대상(표적)플랫폼의 속력구분 (지정속력, 최대속력, 경제 속력 등... 인덱스)
		DEST_ALTITUDE=70,			// 대상(표적)플랫폼의 고도/심도.
		DEST_ALTITUDE_TYPE=71,		// 대상(표적)플랫폼의 고도/심도 구분.	
		DEST_COURSE=72,				// 대상(표적)플랫폼의 방위(침로).
		
		OBJECT_MANAGE=98,			// 매직명령을 이용한 플랫폼 생성/삭제.
		MAGIC_ORD=99,				// 매직명령 구분자.

		RPT_STYL=100,				// 보고서 유형.
		RPT_TITLE=101,				// 보고서 제목.
		RPT_CONTENTS=102			// 보고서 내용.

	};


};


#endif
