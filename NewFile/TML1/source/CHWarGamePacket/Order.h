#ifndef _CP_ORDER_H
#define _CP_ORDER_H

// 명령값 정의를 위한 클래스
class COrder {
	public : 
		//////////////////////////////
		//	Packet의 명령코드.
		//////////////////////////////
		enum TOrderCode {
			////////////////////////////////////
			// 모의엔진 명령(Order) 관련 코드 //
			////////////////////////////////////
			//기동 : 1100 ~ 1199
			ORD_MOVE_SIMPLE								= 1100,		//단순기동
			ORD_MOVE_ROUTE								= 1101,		//경로기동
			ORD_MOVE_ROUTEMAKE							= 1103,		//경로설정
			ORD_MOVE_ROUTEDELETE						= 1104,		//경로삭제
			ORD_MOVE_AREA								= 1105,		//구역기동
			ORD_MOVE_AREAMAKE							= 1107,		//구역설정
			ORD_MOVE_AREADELETE							= 1108,		//구역삭제
			ORD_MOVE_DIAGONAL							= 1109,		//진형성(사열진)
			ORD_MOVE_FILE								= 1110,		//진형성(종렬진)
			ORD_MOVE_RIGHTRANK							= 1111,		//진형성(우횡렬진)
			ORD_MOVE_LEFTRANK							= 1112,		//진형성(좌횡렬진)
			ORD_MOVE_DOUBLEFILE							= 1113,		//진형성(복종렬진)
			ORD_MOVE_DIAPER								= 1114,		//진형성(능형진)
			ORD_MOVE_BOUNDARY							= 1115,		//진형성(경계진)
			ORD_MOVE_ROUND								= 1116,		//진형성(원형진)
			ORD_MOVE_DOUBLERIGHTRANK					= 1117,		//진형성(복우횡렬진)
			ORD_MOVE_DOUBLELEFTRANK						= 1118,		//진형성(복좌횡렬진)
			ORD_MOVE_ILJEA								= 1119,		//일제회전
			ORD_MOVE_JONGJEON							= 1120,		//종전
			ORD_MOVE_FORMCHANGE							= 1121,		//진형 변경
			ORD_MOVE_FORMPLATDELETE						= 1122,		//진형내 플랫폼삭제
			ORD_MOVE_FORMDELETE							= 1123,		//진형 삭제
			ORD_MOVE_SHIPRETURN							= 1124,		//수상함 입항
			ORD_MOVE_SHIPRETURNCANCEL					= 1125,		//수상함 입항 취소
			ORD_MOVE_SHIPSALLY							= 1126,		//수상함 출항
			ORD_MOVE_SHIPSALLYCANCEL					= 1127,		//수상함 출항 취소
			ORD_MOVE_SHIPALIGN							= 1128,		//수상함 동조기동
			ORD_MOVE_SHIPCRASH							= 1129,		//수상함 충돌기동
			ORD_MOVE_SHIPBLOCK							= 1130,		//수상함 차단기동
			ORD_MOVE_SHIPTOW							= 1132,		//수상함 예인기동
			ORD_MOVE_SHIPTOWRELEASE						= 1134,		//수상함 예인기동 해제
			ORD_MOVE_SHIPCAPTURE						= 1135,		//수상함 나포기동
			ORD_MOVE_SHIPCAPTURERELEASE					= 1137,		//수상함 나포기동 해제
			ORD_MOVE_SHIPRELIEF							= 1138,		//수상함 구조
			ORD_MOVE_SHIPALONGSIDE						= 1139,		//수상함 접안
			ORD_MOVE_SHIPBREAKAWAY						= 1140,		//수상함 이안
			ORD_MOVE_SHIPQUARANTINE						= 1141,		//수상함 정선 명령
			ORD_MOVE_SHIPFIND							= 1142,		//수상함 검색 명령
			ORD_MOVE_SHIPREFLOAT						= 1143,		//수상함 이탈 명령
			ORD_MOVE_BARGEREMOVAL						= 1144,		//바지선 철거 명령
			ORD_MOVE_BARGEINSTALL						= 1145,		//바지선 설치 명령
			ORD_MOVE_SUBMARINESALLY						= 1146,		//잠수함 출항
			ORD_MOVE_SUBMARINESALLYCANCEL				= 1147,		//잠수함 출항 취소
			ORD_MOVE_SUBMARINERETURN					= 1148,		//잠수함 입항
			ORD_MOVE_SUBMARINERETURNCANCEL				= 1149,		//잠수함 입항 취소
			ORD_MOVE_SUBMARINEREFLOAT					= 1150,		//잠수함 이탈 명령
			ORD_MOVE_AIRSALLY							= 1151,		//항공기 이륙
			ORD_MOVE_AIRSALLYCANCEL						= 1152,		//항공기 이륙 취소
			ORD_MOVE_AIRRETURN							= 1153,		//항공기 착륙
			ORD_MOVE_AIRRETURNCANCEL					= 1154,		//항공기 착륙 취소
			ORD_MOVE_AIRORBIT							= 1155,		//항공기 선회
			ORD_MOVE_AIRHOVRING							= 1156,		//항공기 Hovring
			ORD_MOVE_AIRILJEA							= 1157,		//항공기 일제회전
			ORD_MOVE_AIRALIGN							= 1158,		//항공기 동조기동
			ORD_MOVE_AIREMPLOY							= 1159,		//무인항공기 운용계획 설정
			ORD_MOVE_AIREMPLOYSTART						= 1160,		//무인항공기 운용
			ORD_MOVE_AIREMPLOYDELETE					= 1161,		//무인항공기 운용계획 삭제
			ORD_MOVE_AIRPASSMODE						= 1162,		//무인항공기 수동모드
			ORD_MOVE_AIRRECALL							= 1163,		//무인항공기 회수
			ORD_MOVE_VEHICLESALLY						= 1164,		//육상차량 전개
			ORD_MOVE_VEHICLEMOVE						= 1165,		//육상차량 이동
			ORD_MOVE_VEHICLERETURN						= 1166,		//육상차량 복귀
			ORD_MOVE_UNIT								= 1167,		//부대이동
			ORD_MOVE_ETACPA								= 1169,		//ETA_CPA 산출
	 		ORD_MOVE_OPERATION_POINT_ADD				= 1170,		// 작전 참조점 설정
			ORD_MOVE_OPERATION_POINT_DEL				= 1171,		// 작전 참조점 삭제
			ORD_MOVE_OPERATION_ARAE_ADD					= 1172,		// 작전 구역 설정
			ORD_MOVE_OPERATION_ARAE_DEL					= 1173,		// 작전 구역 삭제
			ORD_MOVE_OPERATION_ROUTE_ADD				= 1174,		// 작전 경로 설정
			ORD_MOVE_OPERATION_ROUTE_DEL				= 1175, 	// 작전 경로 삭제

			//탐지/식별 : 1200 ~ 1299
			ORD_DETECT_RD								= 1200,		// 레이다 작동/정지 (2005.12.20)
			ORD_DETECT_SONAR							= 1201,		// 소나 작동/정지 (2005.12.20)
			ORD_DETECT_IFF								= 1202,		// 적아식별기 작동/정지 (2005.12.20)
			ORD_DETECT_MIC								= 1203,		// 수중통신기 작동/정지 (2005.12.20)
			ORD_ELEC_ES									= 1204,		// ES 작동/정지 (2005.12.20)
			ORD_DETECT_SONOBUILD						= 1205,		//소노브이 방책 설정
			ORD_SENSOR_ONOFF							= 1210,		//탐지장비 ON/OFF 명령
			ORD_VISUAL_ALL_ON							= 1211,		//플랫폼 초기화시 육안탐지 아토믹생성 및 탐지 시작
			ORD_VISUAL_TEMP								= 1212,		//기지의 육안 탐지 명령 (임시)
			ORD_EMCON_OPERATION							= 1213,		//EMCON 작동 명령  2005.03.07 YSJ
			ORD_SUS_DROP								= 1214,		// SUS 투하 명령   2005.03.11 YSJ
			ORD_ISAR_ONOFF								= 1215,		// ISAR 작동/정지 명령 (2005.12.07)
			ORD_YEILD_SNV								= 1220,		//소노브이 인계/인수
			ORD_DETECT_MODE								= 1240,		//능동/수동 변환 (2005.12.19 - 삭제요망)
			ORD_BUILD_SONO								= 1250,		//소노브이 방책 명령
			ORD_CTRL_SONO								= 1251,		//소노브이 통제운용 명령 : 2005.04.11, 이용근
			ORD_BUILD_DATUM								= 1260,		//DATUM 생성 명령
			ORD_REMOVE_DATUM							= 1261,		//DATUM 제거 명령
			ORD_ELEC_ATTACK								= 1262,		// 전자공격 (2005.09.21 )			
			ORD_CHAFF_FIRE								= 1263,		//CHAFF 발사 명령
			ORD_COMM_RUN								= 1264,		//통신장비 on/off 2005.01.03 이성제 추가
			
			//교전(손상평가) : 1300 ~ 1399
			ORD_FIRE_GUNCOMMENCE						= 1300,		//함포 직접교전
			ORD_FIRE_GUNTAKE							= 1301,		//함포 지정교전
			ORD_FIRE_GUNFREE							= 1302,		//함포 자동교전
			ORD_FIRE_GUNSUPPORT							= 1303,     //함포 지원사격
			ORD_FIRE_GUNWARNING							= 1304,     //함포 경고사격
			ORD_FIRE_SEAGUN								= 1305,     //해안포
			ORD_FIRE_CIWSCOMMENCE						= 1310,     //CIWS 직접
			ORD_FIRE_CIWSFREE							= 1311,     //CIWS 자동
			ORD_FIRE_RECHARGE							= 1312,		//CIWS 재장전(2006.03.27 추가)
			ORD_FIRE_MISSCOMMENCE						= 1320,     //유도탄 직접교전
			ORD_FIRE_MISSFREE							= 1321,     //유도탄 자동교전

			ORD_FIRE_TORPCOMMENCE						= 1330,     //어뢰 직접발사
			ORD_FIRE_TORPURGENCY						= 1331,     //어뢰 비상발사
			ORD_FIRE_DEPTHCAHRGE						= 1340,     //폭뢰 발사
			ORD_FIRE_AIRGUN								= 1350,     //기총
			ORD_FIRE_ROCKET								= 1351,     //로켓
			ORD_FIRE_BOMB								= 1352,     //폭탄
			ORD_FIRE_STOP								= 1379,     //교전중지
			ORD_FIRE_HIDING								= 1380,     //은폐설정
			ORD_FIRE_FINDING							= 1381,     //교전
			
			ORD_FIRE_MSLOAD								= 1390,		//임무별 무장 탑재
			ORD_FIRE_MSSEARCH							= 1391,		//임무별 무장 조회

			//전근지 : 1400 ~ 1499
			ORD_SUPPLY_EVACUAT							= 1401,		//전근지(부상자 후송)
			ORD_SUPPLY_TRANSFER							= 1402,		//전근지(부상자 이송)
			ORD_SUPPLY_EMBAR							= 1403,		//전근지(병력이송)
		
			ORD_SUPPLY_SURF								= 1451,		//해상보급
			ORD_SUPPLY_STOPMMUN							= 1452,		//군수지원 중지
			ORD_SUPPLY_LOAD								= 1453,		//보급/적재
			ORD_SUPPLY_TRANSPORT						= 1454,		//육상수송
			ORD_SUPPLY_REPAIR							= 1455,		//수리(수리창)
			ORD_SUPPLY_STOPREPAIR						= 1456,		//수리 중지	
			ORD_SUPPLY_UNLOAD							= 1457,		//하역	
			
			//지휘통제 : 1500 ~ 1599
			ORD_CMDCTL_SHIPHHQ							= 1500,		//수상함 예속변경
			ORD_CMDCTL_SUBMARINEHHQ						= 1501,		//잠수함 예속변경
			ORD_CMDCTL_AIRHHQ							= 1502,		//항공기 예속변경
			ORD_CMDCTL_SHIPATTACHED						= 1503,		//수상함 배속변경
			ORD_CMDCTL_SUBMARINEATTACHED				= 1504,		//잠수함 배속변경
			ORD_CMDCTL_AIRATTACHED						= 1505,		//항공기 배속변경
			ORD_CMDCTL_SHIPCHANGEGROUP					= 1506,		//수사함 기동편성 변경
			ORD_CMDCTL_SHIPCHANGE						= 1507,		//수상함 통제권 변경
			ORD_CMDCTL_MOVE								= 1508,		//통제기동
			ORD_CMDCTL_ENVIRONMENTEDIT					= 1509,		//전장환경 편집
			ORD_CMDCTL_OBSTACLE							= 1510,		//장애물 편집
			ORD_CMDCTL_SUPPLY							= 1511,		//통제물자변경
			ORD_CMDCTL_PERSON							= 1512,		//통제보급(병력)
			ORD_CMDCTL_TARGET							= 1513,		//표적지정
			ORD_CMDCTL_RECOVERY							= 1514,		//플랫폼 재생성
			ORD_CMDCTL_MOVEPLATCREATE					= 1515,		//기동플랫폼 생성
			ORD_CMDCTL_DELETEPLATFORM					= 1516,		//플랫폼 삭제
			ORD_CMDCTL_CREATEFIRE						= 1517,		//전투함정 생성
			ORD_CMDCTL_AIRRETURN						= 1518,		//항공기 회수
			ORD_CMDCTL_CONTROL							= 1519,		//작전통제 {동원 응소율, 개조/개장율, 상륙작전 성공확률}
			ORD_CMDCTL_RETURN							= 1520,		//통제입항
			ORD_CMDCTL_MINE								= 1521,		//통제관 기뢰부설
			ORD_CMDCTL_DELMINE							= 1522,		//통제관 기뢰소해
			ORD_CMDCTL_SIDECHANGE						= 1523,		//Side 변경 명령
			ORD_CMDCTL_SATELLITE						= 1524,		//인공위성 정보 공유 명령
			ORD_CMDCTL_DAMAGE							= 1525,		//통제 손상 및 복구 명령
			ORD_CMDCTL_SONO_DEL							= 1526,		//소노브이 운용중지

			ORD_CMDCTL_AIRFORMOUT						= 1528,		//항공기편대 이탈
			ORD_CMDCTL_LANDING							= 1529,		//상륙전 전투력 설정
			ORD_CMDCTL_DECONTAMINATE					= 1530,		//통제 제독 명령
			ORD_CMDCTL_CHARGE							= 1531,		//통제보급(잠수함 밧데리 충전)
			ORD_CMDCTL_HIDING							= 1532,     //통제은폐설정
			ORD_CMDCTL_SINK								= 1533,		//통제침몰
			ORD_CMDCTL_AIRFORMJOIN						= 1534,		//항공기 편대 합류
			ORD_CMDCTL_DELO								= 1535,		//무장기동 객체 삭제		
			ORD_DESIGNATION								= 1536,		//적아구분 지정 (2005.09.30)
			ORD_CMDCTL_FINDING							= 1537,     //통제은폐해제
			ORD_CMDCTL_SENSOR							= 1538,		//탐지장비 통제 작동

			//성분/임무형작전 : 1600 ~ 1699               (항공강습, 특수전, 상륙전, 기뢰전,  화생방전)
			ORD_AIRAST_PLAN								= 1601,		//항공강습 계획
			ORD_AIRAST_EXEC								= 1602,		//항공강습 시작
			ORD_AIRAST_CANCEL							= 1603,		//항공강습 취소
			ORD_AIRAST_BREAK							= 1604,		//항공강습 중지
			ORD_SPC_PLAN								= 1621,		//특수작전 계획 : 2004.05.17 이태경 추가
			ORD_SPC_CANC								= 1622,		//특수작전 계획취소 : 2004.10.25 이태경 추가
			ORD_SPC_INFILTRAT							= 1623,		//특수작전 침투 : 2004.05.17 이태경 추가
			ORD_SPC_EMBAR								= 1624,		//특수작전 탑재 : 2004.10.25 이태경 추가
			ORD_SPC_MODIFY								= 1625,		//특수부대 계획변경
			ORD_SPC_EVACATE								= 1626,     //특수부대 퇴출
			ORD_SPC_LEAVING								= 1627,     //특수부대 기지하선
			ORD_INFIL_EMBAR								= 1628,     //특수부대 침투플랫폼 탑재
			ORD_INFIL_DEBACK							= 1629,     //특수부대 침투플랫폼 분리
			ORD_LAND_PLAN								= 1641,		//상륙작전 계획 : 2004.06.09 이태경 추가
			ORD_LAND_CANC								= 1642,		//상륙작전 계획취소 : 2004.06.09  이태경 추가
			ORD_LAND_RUSH								= 1643,		//상륙작전 돌격 : 2004.06.09 태경 추가
			ORD_LAND_EMBAR								= 1644,		//상륙작전 탑재 : 2004.06.09 태경 추가
			ORD_LAND_MODIFY								= 1645,		//상륙작전 수정
			ORD_LAND_LEAVING							= 1646,	  	//상륙작전 기지하선
			ORD_LANDING_EMBAR							= 1647,		//돌격플랫폼탑재			
			ORD_LANDING_DEBACK							= 1648,		//돌격플랫폼분리			
			ORD_UNIT_EMBAR								= 1649,		//상륙부대탑재		
			ORD_UNIT_DEBACK								= 1650,		//상륙부대분리			
			ORD_LAND_EXERCISE							= 1651,		//연습돌격			

			ORD_MINE_INSTALL							= 1681,		//기뢰부설
			ORD_MINE_SWEEP								= 1682,		//기뢰소해
			ORD_MINE_SEARCH								= 1683,		//기뢰탐색 
			ORD_MINE_SLMMINSTALL						= 1684,		//자항기뢰부설 2005.10.04 
			ORD_MINEN_INTSTALLCANCEL					= 1685,		//기뢰부설중지
			ORD_MINE_SWEEPCANCEL						= 1686,		//기뢰소해중지
			ORD_MINE_SEARCHCANCEL						= 1687,		//기뢰탐색중지
			
			//보고서요청 : 1700 ~ 1799
			ORD_REQ_MMUN								= 1840,		//군수관련 보고서 요청 명령
			
			/////////////////////////////////////
			// 모의엔진 처리결과(GT) 관련 코드 //
			/////////////////////////////////////
			//기동 : 2100 ~ 2199
			GT_INIT_MPLAT								= 2100,		//기동플랫폼 초기화
			GT_INIT_EPLAT								= 2101,		//탑재플랫폼 초기화
			GT_INIT_GROUP								= 2102,		//플랫폼그룹 초기화
			GT_CREATE_GROUP								= 2103,		//진형성 그룹에 플랫폼 추가
			GT_DELETE_GROUP								= 2104,		//진형성 그룹에 플랫폼 삭제
			GT_CAPTURE_SHIP								= 2105,		//피나포함 속성 변경
			GT_AIR_GROUP_CREATE							= 2106,		//항공기 편대 초기화
			GT_AIR_GROUP_DELETE							= 2107,		//항공기 편대내 플랫폼 삭제
			GT_AIR_GROUP_ADD							= 2108,		//항공기 편대내 플랫폼 추가
			GT_MOVE										= 2110,		//수상함/잠수함/항공기/육상차량기동
			GT_MAKE_ROUTE								= 2150,		//경로설정
			GT_MAKE_AREA								= 2151,		//구역설정
			GT_BREAKPOINT								= 2153,		//차단선 도시
			GT_AIR_EMPLOY								= 2154,		//무인항공기 계획 설정
			GT_AIR_ROUTE								= 2155,		//무인항공기 기동경로 도시
			GT_BASE_STATES								= 2156,		//기지 현황
			GT_SALLY_ROUTE								= 2157,		//출항후 경로 설정
			GT_ETA_CPA									= 2158,		//ETA, CAP 산출
			GT_BARGE_INSTALL							= 2159,		//바지선 설치
			GT_OPERATION_POINT							= 2160,		//작전구역 설정
			
			//탐지/식별 : 2200 ~ 2399
			GT_INIT_SENSOR								= 2200,		//탐지장비 초기화
			GT_SENSOR_ONOFF								= 2210,		//탐지장비 ON/OFF
			GT_EA_AUTO_SETTING							= 2211,		//EA 자동모드 작동
			GT_SONOBUOY_REMOVE							= 2213,		//소노브이 제거
			GT_SONOZONE_REMOVE							= 2214,		//소노브이 방책 제거
			GT_SONOBUOY_STOCK							= 2215,     // 소노브이 투하후 결과 반영.  2004.12.30 YSJ
			GT_SUS_RESULT								= 2216,		//SUS 투하 결과				2005.3.14
			GT_HOLDING_TARGET							= 2217,		//잠수함 표적 정보 유지
			GT_FREE_HOLDING_TARGET						= 2218,		//유지된 표적 정보 해제
			//GT_DELETE_ALL_TM							= 2219,		//통제기동한 표적 플랫폼 정보 삭제	2006.10.10
			GT_YEILD_SNV								= 2220,		//소노브이 인계/인수
			GT_INVISIBLE_DIPPING						= 2221,		//디핑소나 탐지 정보 삭제		2005.9.26
			GT_AUTO_EA									= 2222,		//EA 자동모드 작동 상황도 전시
			GT_IFF_INFO									= 2223,		//IFF 식별 정보
			GT_DETECT_EMPTY								= 2224,		//탐지 정보가 없음2006.03.3.29
			GT_WS_BROADCAST					            = 2225,     //동일 모의반에 전파 [2006.07.19]
			GT_WS_EMPTY							        = 2226,     //동일 모의반에서 접촉한 표적이 없을경우

			GT_SENSOR_RESULT							= 2230,		//탐지 결과
			GT_BROADCAST_RESULT							= 2231,		//탐지결과 전파
			GT_KNTDS_DETECT								= 2232,		//NTDS 전파
			//GT_REMOVE_SENSOR							= 2240,		//탐지 소실
			GT_REMOVE_BROADCAST							= 2241,		//탐지 소실 전파
			GT_REMOVE_KNTDS_DETECT						= 2242,		//NTDS 전바 소실
			GT_SONOZONE_BUILD							= 2250,		//소노브이 방책 생성
			GT_CHAFF_BUILD								= 2251,		//CHAFF 생성
			GT_CHAFF_REMOVE								= 2252,		//CHAFF 운 소멸
			GT_CHAFF_FIRE_RESULT						= 2253,		//CHAFF 발사후 상황도 정보 갱신
			GT_BUILD_DATUM								= 2290,		//데이텀 생성
			GT_REMOVE_DATUM								= 2291,		//데이텀 소멸
			GT_SONOBUOY_BUILD							= 2280,		//각각의 소노브이 생성시
			
			//교전(손상평가) : 2300 ~ 2399
			GT_INIT_WEAPON								= 2300,		//무장 초기화
			GT_FIRE_WEAPON								= 2310,		//무장 발사/중지
			GT_WEAPON_RECHARGE							= 2315,		//재장전 GT
			GT_WEAPON_HIDING							= 2320,		//은폐
			GT_DART_CREATE								= 2321,		//기동무장 생성
			GT_DART_MOVE								= 2322,		//기동무장 기동위치
			GT_DART_REMOVE								= 2323,		//기동무장 삭제
			GT_STATE_WEAPON								= 2350,		//무장의 상태
			GT_WEAPON_LOAD								= 2395,		//임무별 무장 탑재
			GT_DAMAGE_CHANGE							= 2396,		//손상정도에 따른 색상변경
			GT_DAMAGE_PERSON							= 2397,		//인원 손상
			GT_DAMAGE_MMUN								= 2398,		//저장시설에 대한 손상정보
			GT_DAMAGE									= 2399,		//플랫폼,탐지장비,무장에 대한 손상정보

			//전근지 : 2400 ~ 2499
			GT_INIT_MMUN								= 2400,		//군수지원 품목 초기화
			GT_PERSON_SUPPORT							= 2401,		//전근지(인원공급 플랫폼)
			GT_PERSON_MUNITION							= 2402,		//전근지(인원수급 플랫폼)
			GT_SURVIVOR_ERASE							= 2403,		//전근지(인명 객체 삭제)
			GT_BASESECTOR_PERSON						= 2404,		//전근지(기지구역별 인원)
			GT_INIT_PERSON								= 2405,		//군수지원 품목 초기화(인원)
			GT_READY_MMUN								= 2451,		//기동군수 물자 공수급 시작
			GT_EMB_MMUN									= 2452,		//공급플랫폼 군수 물자 정보
			GT_END_MMUN									= 2453,		//기동군수 물자 공수급 완료
			GT_START_RECOVERY							= 2454,		//입고정비 시작
			GT_END_RECOVERY								= 2455,		//입고정비 완료
			GT_RECOVERY									= 2456,		//플랫폼 탐지, 무장에 대한 복구
			GT_TRANSPORT								= 2457,		//육상수송 정보   
			GT_TRANSPORT_END							= 2458,		//육상수송 완료
			GT_DEMAND_MMUN								= 2459,		//수급플랫폼 군수 물자 정보
			GT_WEAPON_SUPPLY							= 2460,		//무장 보급/적재

			//지휘통제 : 2500 ~ 2599
			GT_CMDCTL_TECHGROUP							= 2511,		//기동편성
			GT_CMDCTL_HHQ								= 2512,		//예/배속 변경
			GT_CMDCTL_PLAT								= 2513,		//고속정 통제권 변경
			GT_CMDCTL_MOVE								= 2514,		//통제기동 위치변경
			GT_CMDCTL_SUPPLY							= 2515,		//통제보급. 2004.05.14 윤인모 추가
			GT_CMDCTL_ENV_INIT							= 2516,		//전장환경 초기화 2004.10.05 구창모 추가
			GT_CMDCTL_ENV_EDIT							= 2517,		//전장환경 편집 2004.10.05 구창모 추가
			GT_CMDCTL_OBSTACLE_INIT						= 2518,		//장애물 초기화 2004.10.05 구창모 추가
			GT_CMDCTL_OBSTACLE_EDIT						= 2519,		//장애물 편집 2004.10.05 구창모 추가
			GT_CMDCTL_AREA_INIT							= 2520,		//전장환경 구역 초기화 2004.10.05 구창모 추가
			GT_CMDCTL_DELPLAT							= 2521,		//기동객체 삭제
			GT_CMDCTL_RECOVERY							= 2522,		//플랫폼 재생성
			GT_CMDCTL_MINE_INSTALL						= 2523,		//통제관 기뢰 부설
			//GT_CMDCTL_MINE_SWEEP						= 2524,		//통제관 기뢰 소해
			GT_CMDCTL_SIDECHANGE						= 2525,		// Side 변경
			GT_CMDCTL_SATELLITE							= 2526,		//인공위성 정보 공유
			GT_CMDCTL_UNSATELLITE						= 2527,		//인공위성 정보 삭제
			GT_CMDCTL_TMP_CODE							= 2528,		//기동객체 생성 Template Code
			GT_CMDCTL_DAMAGE							= 2529,		//통제 손상 및 복구 명령

			//성분/임무형작전 : 2600 ~ 2699               (특수전, 상륙전, 기뢰전, 항공강습, 화생방전)
			GT_INIT_MTEMP								=	2600,	//생존자객체등 임무형작전중 생성GT
			
			GT_PLAN_AIRA								= 2601,		//항공강습 계획/실시
			GT_EXEC_AIRA								= 2602,		//항공강습 시작/중지
			
			GT_SPC_PLAN									= 2621,		//특수작전 계획 : 2004.05.17 이태경 추가
			GT_SPC_CANC									= 2622,		//특수작전 계획취소 : 2004.10.25 이태경 추가
			GT_POSS_SEPRN								= 2623,		//특수작전 침투 : 2004.06.3 이태경 추가
			GT_SPC_EMBAR								= 2624,		//특수작전 탑재 : 2004.10.25 이태경 추가
			GT_SPC_OBSTACLE								= 2625,		//특수작전 장애물제거 : 2004.10.28 이태경 추가
			GT_SPC_MODIFY								= 2626,		//특수전 계획 수정
			GT_SPC_ENDDING								= 2627,		//특수전 침투 완료	2005.7.21
			GT_SPC_DETECT								= 2628,		//특수부대정찰정보	2005.9.28

			GT_LAND_PLAN							    = 2641,		//상륙작전 계획 : 2004.06.09 이태경 추가
			GT_LAND_CANC								= 2642,		//상륙작전 계획취소 : 2004.06.09  이태경 추가
			GT_LAND_RUSH								= 2643,		//상륙작전 계획돌격 : 2004.06.09 태경 추가
			GT_LAND_EMBAR								= 2644,		//상륙작전 탑재 : 2004.06.10 태경 추가
			GT_LAND_MODIFY								= 2645,		//상륙작전 수정
			GT_LAND_POWER								= 2646,		//상륙전 전투력설정
			GT_LAND_ENDDING								= 2647,		//상륙전 침투 완료	2005.7.21
			GT_EXER_ENDDING								= 2648,		//상륙연습 돌격 
	
			GT_MINE_STATE								= 2681,		//기뢰부설/소해 2005.01.03 구창모 추가
			GT_CAPTORMINE_INSTALL						= 2683,		//자함기뢰부설
			GT_CAPTORMINE_SWEEP							= 2684,		//자함기뢰소해
			
			GT_SEARCH_MINE								= 2685,		//기뢰 탐색 : 2004.06.14 구창모 삽입
			GT_MINE_ROUTE								= 2691,		//기뢰구역정보
		
			GT_MOVE_MINE								= 2690,		//기뢰작도를 위한 초기화
			GT_MOVE_MINE_DEL							= 2695,		//기뢰작도 구역 삭제
			GT_SWEEPED_CHANNEL							= 2696,		//기뢰소해완료구역작도

			/////////////////////////////////////////////
			// 모의엔진 요약 보고서(RPT_???) 관련 코드 //
			/////////////////////////////////////////////
			//기동 : 3100 ~ 3199
			RPT_SALLY									= 3110,		//출항 보고서
			RPT_AIR_SALLY								= 3111,		//이륙 완료 보고서
			RPT_RETURN_ORDIN							= 3112,		//입항 보고서
			RPT_AIR_RETURN_ORDIN						= 3113,		//항공기 복귀 보고서
			RPT_RETURN									= 3114,		//입항 완료 보고서
			RPT_AIR_RETURN								= 3115,		//착륙 완료 보고서
			RPT_TOW_ORDIN								= 3116,		//예인기동 보고서
			RPT_TOW_START								= 3117,		//예인시작 보고서
			RPT_CRASH_ORDIN								= 3118,		//충돌기동 보고서
			RPT_ROUTE_CREATE							= 3119,		//기동경로 설정 보고서
			RPT_ROUTE									= 3120,		//경로 기동 보고서
			RPT_ALIGN									= 3121,		//동조 기동 보고서
			RPT_BLOCK									= 3124,		//차단 기동 보고서
			RPT_AREA_CREATE								= 3125,		//전술(초계)구역 설정 보고서
			RPT_AREA									= 3126,		//구역기동 보고서
			RPT_RELIEF_ORDIN							= 3127,		//인명구조 시작 보고서
			RPT_RELIEF									= 3128,		//인명구조 완료 보고서
			RPT_TACTICS									= 3129,		//전술 기동 보고서
			RPT_FORMATION								= 3130,		//진형성 완료 보고서
			RPT_CAPTURE_ORDIN							= 3131,		//나포 기동 보고서
			RPT_CAPTURE									= 3132,		//나포 완료 보고서
			RPT_CAPTURE_CANCEL							= 3133,		//나포 철회 보고서
			RPT_BARGE_INSTALL							= 3134,		//설치 시작 보고서
			RPT_BARGE_REMOVAL							= 3135,		//철거 시작 보고서

			/*
			//탐지/식별 : 3200 ~ 3299
			RPT_SENSOR_ONOFF							= 3200,		//탐지장비 작동현황 보고서
			RPT_SONO_YIELDING							= 3201,		//소노브이 인계 인수 보고서
			RPT_DEEPSEA_VOICE							= 3204,		//수중통신기 작동 보고서
			RPT_ELEC_ATTACK								= 3205,		//전자 공격 보고서
			RPT_IFF_ONOFF								= 3206,		//IFF  작동 보고서
			RPT_DROP_SUS								= 3207,		//SUS 투하 보고서
			RPT_CHAFF_FIRE								= 3208,     //CHAFF 발사 보고서 2005.01.24 YSJ
		
			//탐지/식별 : 3200 ~ 3299
			RPT_SENSOR_ONOFF							= 3200,		//탐지장비 작동현황 보고서
			RPT_SONO_YIELDING							= 3201,		//소노브이 인계 인수 보고서
			RPT_BDA										= 3203,		//BDA 보고서
			RPT_DEEPSEA_VOICE							= 3204,		//수중통신기 작동 보고서
			RPT_ELEC_ATTACK								= 3205,		//전자 공격 보고서
			RPT_IFF_ONOFF								= 3206,		//IFF  작동 보고서
			RPT_DROP_SUS								= 3207,		//SUS 투하 보고서
			*/
			RPT_SENSOR_ONOFF							= 3200,		//탐지장비 작동현황 보고서
			RPT_SONO_YIELDING							= 3201,		//소노브이 인계 인수 보고서
			RPT_STOP_ELECATTACK							= 3202,		//[2006.05.15] - 전자공격 중지 보고서
			RPT_DEEPSEA_VOICE							= 3204,		//수중통신기 작동 보고서
			RPT_ELEC_ATTACK								= 3205,		//전자 공격 보고서
			RPT_IFF_ONOFF								= 3206,		//IFF  작동 보고서
			RPT_DROP_SUS								= 3207,		//SUS 투하 보고서
			RPT_CHAFF_FIRE								= 3208,     //CHAFF 발사 보고서 2005.01.24 YSJ
			RPT_SUS_DETECT								= 3209,		//SUS_투하_인지_보고서
			RPT_SONO_ZONE_BUILD							= 3210,		//소노브이_방책_생성_보고서
			RPT_SENSOR_OFF								= 3211,		//탐지장비 정지 보고서

			//교전(손상평가) : 3300 ~ 3399
			RPT_GUN_FIRE								= 3300,		//함포 발사 보고서
			RPT_GUN_WARNFIRE							= 3309,		//경고 사격 보고서(함포)
			RPT_SEAGUN_FIRE								= 3310,		//해안포 발사 보고서
			RPT_MISSILE_FIRE							= 3311,		//유도탄 발사 보고서
			RPT_TORPEDO_FIRE							= 3315,		//어뢰 발사 보고서
			RPT_DEPTH_FIRE								= 3320,		//폭뢰 투하 보고서
			RPT_DECOY_FIRE								= 3325,		//어뢰기만기 발사 보고서
			RPT_AIRGUN_FIRE								= 3330,		//기총 발사 보고서
			RPT_ROCKET_FIRE								= 3331,		//로켓 발사 보고서
			RPT_BOMB_FIRE								= 3332,		//폭탄 발사 보고서
			RPT_CIWS_FIRE								= 3333,		//CIWS 발사 보고서
//			RPT_POLLUTION_CREATE						= 3340,		//오염원 생성보고서
//			RPT_POLLUTION_DEL							= 3341,		//오염원 소멸보고서
			RPT_WEAPON_STOP								= 3350,		//무장 발사 중지 보고서
			RPT_WEAPON_HIDINGSTART						= 3360,	    //무장 은폐/해제 준비 보고서
			RPT_WEAPON_HIDING							= 3361,		//무장 은폐/해제 완료 보고서
			RPT_RECHARGE_COM							= 3370,		// 재장전 완료 보고서

			//전근지 : 3400 ~ 3499
			RPT_PERSON_SUPPORT							= 3401,		//부상자 인계/인수 보고서
			RPT_PERSON_MUNITION							= 3402,		//병력 이송 보고서
			RPT_READY_MMUN								= 3451,		//군수물자 보급 준비 보고서
			RPT_START_MMUN								= 3452,		//군수물자 보급 시작 보고서
			RPT_START_RECOVERY							= 3453,		//정비 시작 보고서
			
			//지휘통제 : 3500 ~ 3599
			RPT_CMDCTL_GRPCHG							= 3510,		//기동편성 변경 보고서
			RPT_CMDCTL_HHQCHG							= 3511,		//예/배속 변경 보고서
			RPT_CMDCTL_RECALL							= 3513,		//함재헬기/항공기 회수 보고서
			RPT_CMDCTL_PATCHG							= 3514,		//고속정 통제권 변경 보고서
			RPT_CMDCTL_PERSON_ADD						= 3517,		//동원병력 증강 보고서
			RPT_CMDCTL_SONO_DEL							= 3518,		//소노브이 운용중지 보고서
			
			//성분/임무형작전 : 3600 ~ 3699
			RPT_AIR_ASS_PLAN							= 3601,		//항공강습계획보고서
			RPT_AIR_ASS_EXECUTE							= 3602,		//항공강습집행보고서
			RPT_AIR_ASS_CANCEL							= 3603,		//항공강습취소보고서
			RPT_RANGER_MISSION							= 3621,		//특수작전계획보고서
			RPT_RANGER_CANCEL							= 3622,		//특수작전계획취소보고서
			RPT_EMB_RANGER								= 3623,     //특수부대탑재완료보고서
			RPT_POSS_SEPRN								= 3624,     //특수부대분리성공보고서
			RPT_RANGER_INFT								= 3625,     //특수부대침투완료보고서
			RPT_SPC_MODIFY								= 3626,		//특수작전계획변경 보고서
			RPT_EVACATE_START							= 3627,		//특수부대 퇴출 시작 보고서
			RPT_EVACATE_END								= 3628,		//특수부대 퇴출/탑재 완료 보고서
			RPT_SPC_BASERETURN							= 3629,		//특수부대 하선 완료 보고서
			RPT_INFIL_EMBAR								= 3630,		//침투플랫폼 탑재완료보고서
			RPT_INFIL_DEBACK							= 3631,		//침투플랫폼 분리완료보고서

			RPT_LDN_MISSION								= 3641,		//상륙작전계획보고서
			RPT_LAND_CANCEL								= 3642,		//상륙작전계획취소보고서
			RPT_EMB_LNDFRC								= 3643,		//상륙부대탑재완료보고서
			RPT_POSS_RUSH								= 3644,		//상륙작전 돌격보고서
			RPT_LND_ATTACK								= 3645,		//상륙작전 돌격완료보고서
			RPT_LND_MODIFY								= 3646,		//상륙작전 수정보고서
			RPT_LND_BASERETURN							= 3647,		//상륙부대 하선완료보고서
			RPT_EXER_ATTACK								= 3648,		//상륙작전 연습돌격 보고서
			RPT_INSTALL_MINE							= 3681,		//기뢰부설 지시보고서
			RPT_SWEEP_MINE								= 3682,		//기뢰소해 지시보고서
			RPT_SEARCH_MINE								= 3683,		//기뢰탐색 지시보고서

			//공통(기타) : 3700 ~ 3799
			RPT_REQ_MUN									= 3840,		//군수관련 보고서 요청에 대한 응답 보고서
			
			/////////////////////////////////////////////
			// 모의엔진 오류 보고서(ERR_???) 관련 코드 //
			/////////////////////////////////////////////
			//기동 : 4100 ~ 4199
			ERR_FAIL_RETURN								= 4111,		//입항(복귀) 불가보고서
			
			//탐지/식별 : 4200 ~ 4299
			ERR_SENSOR_ONOFF							= 4200,		//탐지 장비 작동 불가 보고서
			ERR_SONOBUOY_YIELDING						= 4201,		//인수인계 불가 보고서
			ERR_SUS_DROP								= 4202,		//SUS 투하 오류 보고서
//			ERR_ISAR_ONOFF								= 4203,		//ISAR 작동 오류 보고서
			ERR_SONOBUOY_BUILD							= 4204,		//소노브이 설치 오류 보고서

			//교전(손상평가) : 4300 ~ 4399
			ERR_FIRE_FAIL								= 4300,		//무장 발사 실패 보고 및 기동 무장 명중 실패 보고서
			ERR_RECHARGE_FAIL							= 4301,		// 재장전 불가 보고서 2006.04.04

			//전근지 : 4400 ~ 4499
			ERR_PERSON_RESULT							= 4401,		//부상자 인계/인수 불가 보고서
			ERR_PERSON_TRANSFER							= 4402,		//병력이송불가 보고서

			ERR_STOP_MMUN								= 4451,		//군수물자 보급 중지 보고서
			ERR_STOP_RECOVERY							= 4452,		//정비 중지 보고서
			ERR_DONT_REPAIR								= 4453,     //자체정비 불가 보고서
			
			//지휘통제 : 4500 ~ 4599
			
			//성분/임무형작전 : 4600 ~ 4699
			ERR_IMPOEMB_RANGER							= 4621,		//특수부대_탑재불가_보고서    
			ERR_IMPO_SEPRN								= 4622,		//특수부대_분리_불가 보고서
			ERR_EVACATE_END								= 4623,		//특수부대 퇴출/탑재 불가보고서
			ERR_IMPO_EMBAR								= 4624,		//침투플랫폼 탑재 불가 보고서
			ERR_IMPO_DEBACK								= 4625,		//침투플랫폼 분리 불가 보고서

			ERR_IMPO_EMBLND								= 4641,		//상륙작전_탑재불가_보고서
			ERR_IMPO_RUSH								= 4642,		//상륙부대_돌격불가 보고서
	
			ERR_INSTALL_MINE							= 4681,		//기뢰부설/중지 보고
			ERR_SWEEP_MINE								= 4682,		//기뢰소해/중지 보고
			ERR_SEARCH_MINE								= 4683,		//기뢰탐색/중지 보고서
			
			/////////////////////////////////////////////
			// 모의엔진 긴급 보고서(HOT_???) 관련 코드 //
			/////////////////////////////////////////////
			//기동 : 5100 ~ 5199
			HOT_SALLY_FAILED							= 5110,		//이륙(착륙) 실패 보고서
			HOT_AUTO_RETURN								= 5111,		//항공기 자동복귀 보고서
			HOT_CALL_RELIEF								= 5112,		//생존자 발생 보고서
			HOT_RETURN_FAILED							= 5113,		//항공기복귀불가보고서
			HOT_CRASH									= 5114,		//충돌공격 완료 보고서

			//탐지/식별 : 5200 ~ 5299
			HOT_TORPEDO_CONTACT							= 5200,		//어뢰 접촉 보고서
			HOT_MISSILE_CONTACT							= 5201,		//미사일 접촉 보고서
			HOT_WAVE_CONTACT							= 5202,		//유도탄 위협 전자파 접촉 보고서
			HOT_BDA										= 5203,     // BDA 보고서 (2005.01.24 YSJ)
			HOT_REMOVE_SONOBUOY							= 5204,     // 소노브이 소멸 보고서 

			//HOT_CTRL_SONO								= 5205,		//소노브이 통제운용시간 경과 보고서
			HOT_POLLUTION_DETECT						= 5206,     //오염구역 탐지 보고서 : 2005.04.20 lby
			HOT_POLLUTION_CONTAGION						= 5207,     //오염구역 접촉 보고서 : 2005.04.20 lby
			HOT_FAR_SONO								= 5208,		//소노브이 통제권 이탈 보고서

			//교전(손상평가) : 5300 ~ 5399
			HOT_WARNIG_DEPTH							= 5300,		//폭뢰공격 인지 보고서
			HOT_MISSILE_HIT								= 5310,		//유도탄 명중 보고서
			HOT_MISSILE_FAIL							= 5311,		//유도탄 명중 실패 보고서
			HOT_TORPEDO_HIT								= 5320,		//어뢰 명중 보고서
			HOT_TORPEDO_FAIL							= 5321,		//어뢰 명중 실패 보고서
			HOT_WARNING									= 5391,		//경고사격 인지보고서
			HOT_DAMAGE									= 5392,		//손상평가 보고서
			
			//전근지 : 5400 ~ 5499
			HOT_PERSON_RECOVERY							= 5401,		//환자회복/복귀보고서
			HOT_END_MMUN								= 5451,		//군수물자 보급 완료 보고서
			HOT_END_RECOVERY							= 5452,		//정비 완료 보고서
			HOT_END_REPAIR								= 5453,     //자체정비 완료 보고서

			//성분/임무형작전 : 5600 ~ 5699
			HOT_AIR_ASS_EXECUTE							= 5601,		//항공강습완료보고서   
			HOT_ENEMY_DETECT							= 5621,     //특수부대정찰보고서
			HOT_OBSTACLE_DETECT							= 5622,		//특수부대장애물접촉보고서
			HOT_RANGER_OBSTACLE							= 5623,		//특수부대장애물제거완료보고서
			HOT_PLATFORM_DETECT							= 5625,     //특수부대정찰보고서II
			HOT_UNIT_IMPOSSIBLE							= 5626,     //특수부대 임무실패보고서

			HOT_INSTALL_MINE							= 5681,		//기뢰부설시작보고서
			HOT_INSTALL_MINE_END						= 5682,		//기뢰부설완료보고서
			HOT_SWEEP_MINE								= 5683,		//기뢰부소해시작보고서
			HOT_SWEEP_MINE_END							= 5684,		//기뢰소해중간/완료보고서
			HOT_SEARCH_MINE								= 5685,		//기뢰탐색시작보고서
			HOT_SEARCH_MINE_END							= 5686,		//기뢰탐색완료보고서 ==> 기뢰원 탐색보고서
			HOT_SEARCH_END								= 5687,		//기뢰원 탐색기동 완료 2005.5.12
			HOT_MINE_SWEEPED_END						= 5688,		//기뢰소해 완료 보고서 2005.5.21

			HOT_SIDE_CHANGE								= 5501,		//Side 변경 보고서

			///////////////////////////////////////////////
			// 모의엔진 플래쉬 보고서(FSH_???) 관련 코드 //
			///////////////////////////////////////////////
			//기동 : 6100 ~ 6199	
			FSH_QUARANTINE								= 6100,		//정선 보고서
			FSH_FIND_MOVE								= 6101,		//검색 보고서	
			FSH_CRASH_RECOGNITION						= 6102,		//충돌인지 보고서
			FSH_PLAN_ANCHOR								= 6103,		//부두 입항 보고서
			FSH_ORDER_FAILED							= 6104,		//명령실행 불가보고서
			FSH_BATTERY_WARNING							= 6105,		//배터리 용량 경고 보고서
			FSH_MOVE_FAILED								= 6106,		//기동불가 보고서
			FSH_ORDER_SUCCESS							= 6107,		//명령수행 완료 보고서

			FSH_CONTACT_MISSILE							= 6200,     // 유도탄 접촉 보고서 (2005.09.13)
			FSH_CONTACT_TORPEDO							= 6201,     // 어뢰 접촉 보고서(2005.09.13)
			FSH_CONTACT_FREQUENCY						= 6202,     // 위협 전자파 접촉 보고서(2005.09.14)
			FSH_RECEIVE_VOICE							= 6203,     // 수중통신기 수신 보고서 

			FSH_WARNING									= 6302,		// 경고사격 인지 보고서
			FSH_WEAPON_SEARCH							= 6303,		//임무별 무장 조회
			FSH_MOPP_SET								= 6300,		//Mopp 설정/해제 보고서
			FSH_DECONTAMINATE							= 6301,		//제독 완료 보고서
			FSH_INPUT_ERROR								= 6399,		//입력 오류 보고서
	
			FSH_MINEWARFARE								= 6601,		//기뢰전보고서
			FSH_ASSAULTOPERATIONS						= 6602,		//항공강습보고서
			FSH_SPCOPERATIONS							= 6603,		//특수작전보고서
			FSH_LANDOPERATIONS							= 6604,		//상륙작전보고서

			//////////////////////////////
			// 시스템 및 연동 관련 코드 //
			//////////////////////////////
			//연동관련 코드 : 8901 ~ 8999
			CTL_CREATE_FEDERATION						= 8905,
			CTL_JOIN_FEDERATION							= 8906,
			CTL_RESIGN_FEDERATION						= 8907,
			CTL_DESTROY_FEDERATION						= 8908,
			CTL_SIMTIME									= 8920,
			CTL_RELTIME									= 8921,
			CTL_REFRESHALL								= 8946,
			CTL_REFRESH									= 8947,
			CTL_INITIALALL								= 8948,
			CTL_REGISTRATION							= 8950,
			CTL_PUBLISH									= 8951,
			CTL_SUBSCRIBE								= 8952,
			CTL_ENRL_SYNC								= 8953,
			CTL_EXEC_SYNC								= 8954,
			CTL_RECV_SYNC								= 8955,
			CTL_OWNER_REQ								= 8956,
			CTL_OWNER_ACK								= 8957,
			CTL_RECV_OWNER								= 8958,
			CTL_NUM_OF_REGISTER							= 8960,
			CTL_NUM_OF_UPDATE							= 8961,
			CTL_NUM_OF_SEND								= 8962,
			CTL_NUM_OF_DISCOVER							= 8963,
			CTL_NUM_OF_REFLECT							= 8964,
			CTL_NUM_OF_RECEIVE							= 8965,
			
			//NMS 및 Network 관련 명령코드 : 9100 ~ 9399
			NMS_CONNET_REQ								= 9101,		//접속요청.
			NMS_DISCON_REQ								= 9111,		//종료요청.
			NMS_CLTDIS_REQ								= 9113,		//특정노드강제종료요청.
			NMS_QRYUM_REQ								= 9201,		//UserMap 정보요청.
			NMS_QRYUM_ACK								= 9202,		//UserMap 정보요청결과.
			NMS_QRYUM_EOF								= 9203,		//UserMap 정보의 EOF.
			NMS_SELUM_REQ								= 9204,		//특정 UI Server의 UserMap정보 요청.
			NMS_SELUM_ACK								= 9205,		//특정 UI Server의 UserMap정보 응답.
			NMS_SELUM_EOF								= 9206,		//UserMap 정보의 EOF.
			NMS_ADDUM_REQ								= 9211,		//UserMap 사용자 추가요청.
			NMS_ADDUM_ACK								= 9212,		//UserMap 사용자 추가응답.
			NMS_DELUM_REQ								= 9221,		//UserMap 사용자 삭제요청.
			NMS_DELUM_ACK								= 9222,		//UserMap 사용자 삭제응답.
			NMS_QRYPKT_ACK								= 9302,		//특정노드의 송수신량 응답.
			NMS_QRYRES_ACK								= 9312,		//특정서버의 자원상황응답.
			NMS_CON_RESULT								= 9314,     //인증의 상태 보냄.
			NMS_FED_ID									= 9315,     //연동 federate ID 상황도로 보냄.  
			NMS_LOOP_BACK								= 9316,		//상황도로 loopback 패킷 보냄.

			//연습통제도구관련 명령코드 : 9401 ~ 9599
			CTL_GAME_START								= 9401,		//게임시작
			CTL_INIT_FORCE								= 9402,		//세력초기화
			CTL_GAME_SPEED								= 9403,		//모의속도 변경
			CTL_GAME_PAUSE								= 9404,		//모의엔진 일시정지
			CTL_GAME_RESUME								= 9405,		//일시정지된 엔진 재시작
			CTL_GAME_END								= 9406,		//엔진종료
			CTL_PARAM_SET								= 9407,		//모의엔진 Parameter 설정
			CTL_PARAM_ACK								= 9408,		//모의엔진 Parameter 응답
	
			CTL_CMD_REQ									= 9410,		//명령제한 설정
			CTL_CMD_ACK									= 9411,		//명령제한 해제
			CTL_CMD_RST									= 9412,		//명령제한 설정
			CTL_CMD_CAL									= 9413,		//명령제한 해제
			CTL_SEND_MSG								= 9414,		//Message 전달
			CTL_INIT_EOF								= 9415,		//세력초기화 EOF
	        CTL_MESSAGE									= 9416,     // WSID로 Message 전달

			CTL_CMD_CLEAR								= 9421,     //상황도 메모리 클리어 
			CTL_START_CURTIME							= 9423,     // 상황도로 시작시에 현재시간보냄.
			CTL_GAME_BEGIN								= 9424,     // 게임시작 상황도로 전송
			CTL_PAUSE_BEGIN								= 9425,     //엔진 일시정지 상황도로 전송
            CTL_PAUSE_END								= 9426,     //엔진 재시작 상황도로 전송
			CTL_REFRESH_EOF								= 9438,		// 상황도에서 refresher가 끝나면 보내는 오더.

			ADP_OWNERSHIP_CHANGE						= 9516,		//상황도로 소유권이전 정보 보냄

//			CTL_CMDCTL_SINKED							= 9525,		// 통제 침몰

			//저장/복구 관련 코드 : 9601 ~ 9699
			CTL_SAVE_REQUEST							= 9601,
			CTL_SAVE_BEGIN								= 9602,
			CTL_SAVE_END								= 9603,
			CTL_RESTORE_REQUEST							= 9604,
			CTL_RESTORE_BEGIN							= 9605,
			CTL_RESTORE_END								= 9606,
			CTL_INIT_SAVE								= 9607,
			CTL_FEDERATION_SAVED						= 9608,
			CTL_FEDERATION_NOT_SAVED					= 9609,
			CTL_REQ_FEDERATION_RESTORE_SUCCEEDED		= 9610,
			CTL_REQ_FEDERATION_RESTORE_FAILED			= 9611,
			CTL_FEDERATE_RESTORE_BEGUN					= 9612,
			CTL_INIT_FEDERATE_RESTORE					= 9613,
			CTL_FEDERATE_RESTORED						= 9614,
			CTL_FEDERATE_NOT_RESTORED					= 9615,
			
			/////////////////////////////////////////////
			// 모의엔진 내부 메세지(MSG) 관련 코드     //
			//  : 메시지를 송신하는 기능에서 작성      //
			//    수신하는 기능은 Remark의 ()안에 기록 //
			/////////////////////////////////////////////
			//기동 : 7100 ~ 7199
			MSG_MOVE_CRASH								= 7120,		//충돌완료시 손상평가를 위한 내부메세지(손상평가)
			MSG_MOVE_RETURN								= 7130,		//복귀 완료시 복귀를 위한 내부메세지(기동)
			MSG_MOVE									= 7110,		//기동 내부메세지(기동)
			MSG_SONO_INSTALL							= 7140,		//소노브이 설치 내부메세지(탐지)
			MSG_MAD_ONOFF								= 7150,		//MAD ON을 위한 내부메세지(탐지)
			MSG_SINK_CREWMAN							= 7160,		//침몰시 인원객체 생성메세지(손상평가)
			
			//탐지/식별 : 7200 ~ 7299
			MSG_REMOVE_SONOBUOY							= 7200,		//소노브이 소멸(탐지)
			MSG_REMOVE_CHAFF							= 7201,		//CHAFF 소멸(탐지)
			MSG_SONOBUOY_BUILD							= 7202,		//소노브이 생성(탐지)
			MSG_INFIL_UNIT								= 7203,		//침투부대 피탐지 메시지 (손상평가)
			
			//교전(손상평가) : 7300 ~ 7399
			MSG_MOVE_ENGAGE								= 7300,		//지정교전을 위한 동조기동용 내부 메세지(기동)
			MSG_ATTACK									= 7310,		//교전 메세지(손상평가)
			MSG_DEPTHCHARGE								= 7320,		//폭뢰 기동 폭파 처리를 위한 MSG(기동)
			MSG_MISSILE									= 7330,		//유도탄 기동 객체 생성을 위한 MSG(교전)
			MSG_AIRSEEKER								= 7335,		//유도탄(어뢰) Seeker/탐지 아토믹 생성(교전)
			MSG_TORPEDO									= 7340,		//어뢰 기동 객체 생성을 위한 MSG
			MSG_MINE									= 7341,		//기뢰원 탐지 객체 생성을 위한 MSG
			MSG_DAMAGE									= 7391,		//손상평가 메세지(정비)
			
			//전근지 : 7400 ~ 7499
			MSG_MOVE_SUPPLY								= 7451,		//공급함 단순기동 또는 공수급 완료/중지(기동)
			MSG_MOVE_DEMAND								= 7452,		//기동군수시 수급함 동조기동 메세지(기동)
			MSG_PERSON_REVIVE							= 7401,		//전근지(부상자 회복)
			
			//지휘통제 : 7500 ~ 7599
			MSG_CMDCTL_PERSON							= 7508,		//전근지(병력동원)
			
			//성분/임무형작전 : 7600 ~ 7699
			MSG_MOVE_SALLY								= 7601,		//성분작전을위한 기동
			MSG_FIRE_WEAPON								= 7602,		//성분작전을 위한 교전
			
			//공통(기타) : 7700 ~ 7799
			MSG_REMOVE_ATOMIC							= 7700 		//ControlAtomic에 Atomic삭제요청
		};

		////////////////////////////// 
		//	Packet의 항목 Code.
		//////////////////////////////
		enum TItemCode {
			MOVE_TYPE									= 1,		//기동 구분
			PLAT_TYPE									= 2,		//플랫폼 종류
			PLAT_CATE									= 3,		//플랫폼 분류(Class)
			PLAT_STYL									= 4,		//플랫폼 유형(Type)
			PLAT_ID										= 5,		//플랫폼 식별자 ID
			GRP_ID										= 6,		//그룹 식별자 ID
			PLAT_BEHV									= 7,		//플랫폼 작전태세
			PLAT_PWR									= 8,		//플랫폼 지탱능력(총 전투력)
			SPEED										= 9,		//지정속력
			SPEED_TYPE									= 10,		//속력 구분
			COURSE										= 11,		//방위(침로)
			ALTITUDE									= 12,		//고도/심도
			ALTITUDE_TYPE								= 13,		//고도/심도 구분
			LONGITUDE									= 14,		//좌표(경도)
			PAT_NAME									= 15,		//각종 플랫폼/계획/설정 명칭
			PATTERN										= 16,		//각종 설정/설치 패턴(유형#1)
			DISTANCE									= 17,		//거리
			INTERVAL									= 18,		//간격
			NOISE										= 19,		//소음
			PAT_ID										= 20,		//각종 계획/설정 식별자 ID
			DEST_PLAT_TYPE								= 21,		//대상(표적) 플랫폼 종류
			DEST_PLAT_CATE								= 22,		//대상(표적) 플랫폼 분류(Class)
			DEST_PLAT_STYL								= 23,		//대상(표적) 플랫폼 유형(Type)
			DEST_PLAT_ID								= 24,		//대상(표적) 플랫폼 식별자 ID
			MISSION_ID									= 25,		//임무 식별자 ID
			CMD_WS_ID									= 26,		//WS ID
			RETN_UNIT_ID								= 27,		//부대#1 식별자 ID
			BASE_ID										= 28,		//모기지 식별자 ID(Base ID)
			CONTROL_ID									= 29,		//통제함소 식별자 ID(Control ID)
			FUEL_QNTY_RATE								= 30,		//유류 잔여율
			BAT_CHRG_RATE								= 31,		//배터리 충전율
			FAIL_REASON									= 32,		//불가사유 코드
			SENSOR_CATE									= 33,		//통신/탐지장비 분류
			SENSOR_STYL									= 34,		//통신/탐지장비 유형
			SENSOR_ID									= 35,		//통신/탐지장비 식별자 ID
			OPER_TYPE									= 36,		//작동/중지 구분
			OPER_CAPTY									= 37,		//운용능력(장비별 전투력)
			OPER_MODE									= 38,		//동작모드
			TRACK_ID									= 39,		//접촉항적 식별자 ID(트랙번호)
			EWAVE_STYL									= 40,		//전자파 유형
			SIDE										= 41,		//세력구분
			TGT_COURSE									= 42,		//침로(방위#1)
			MIS_ATTITUDE								= 43,		//플랫폼 임무태세
			TIME_LIMIT									= 44,		//각종 일자/시간(#1)
			CABLE_LEN									= 45,		//케이블 길이
			WEAPON_CATE									= 46,		//무장 분류
			WEAPON_STYL									= 47,		//무장 유형
			WEAPON_ID									= 48,		//무장 식별자 ID
			ENGAGE_METHOD								= 49,		//교전 구분
			ENGAGE_MODE									= 50,		//발사모드
			NUM_OF_FIRE									= 51,		//발사탄수
			SEEK_ON_DIST								= 52,		//Seeker 작동 거리
			SEEK_OFF_DIST								= 53,		//Seeker 정지 거리
			FIRE_DELAY									= 54,		//각종 일자/시간(#2)
			DEFENSE_STYL								= 55,		//각종 유형(#2)
			DAMAGED_PART								= 56,		//손상부위/정비부위
			DAMAGE_RATE									= 57,		//손상률/소해율
			SUM_OF_DAMAGE								= 58,		//누적 손상률/소해율
			NUM_OF_HIT									= 59,		//명중탄수
			DAMAGE_DEGREE								= 60,		//손상정도
			EQUIP_STYL									= 61,		//Etc 유형(장비/무장SUB/전장환경
			NUMERIC										= 62,		//각종 수치 값(#1)
			STOCK										= 63,		//각종 수치 값(#2)
			CURRENT_SUPPLY								= 64,		//각종 수치 값(#3)
			PROC_TIME									= 65,		//각종 일자/시간(#3)
			ENV_STYL									= 66,		//장애물 종류(1:정치어망,2:용치)
			ENV_VALUE									= 67,		//각종 수치 값(#4)
			AFTER_SPEED									= 68,		//Other 지정속력
			AFTER_SPEED_TYPE							= 69,		//Other 속력 구분
			AFTER_ALTITUDE								= 70,		//Other 고도/심도
			AFTER_ALTITUDE_TYPE							= 71,		//Other 고도/심도 구분
			DEST_COURSE									= 72,		//Other 침로
			PARAM_CODE									= 73,		//Other 명칭(#1)
			LATITUDE									= 74,		//좌표(위도)
			CMD_HHQ_ID									= 75,		//지휘통제부대 식별자 ID(HHQ ID)
			PARENT_ID									= 76,		//부모 식별자 ID(Parent ID)
			TACTICS_MODE								= 77,		//전술기동방법
			FORM_MODE									= 78,		//진형유형
			SEARCH_MODE									= 79,		//검색 방법
			ENV_WAVE									= 80,		//파고
			ENV_EBBTIDEHIGH								= 81,		//간조높이
			ENV_TIDEHIGH								= 82,		//만조높이
			ENV_FOG										= 83,		//안개
			ENV_RAIN									= 84,		//강우
			ENV_SNOW									= 85,		//강설
			ENV_WINDDIRECT								= 86,		//풍향
			ENV_WINDSPEED								= 87,		//풍속
			ENV_CLOULDAMOUNT							= 88,		//운량
			ENV_CLOULDHIGH								= 89,		//운고
			SECOND_NAME									= 90,		//Other 명칭(#2)
			MUNITION_TYPE								= 91,		//군수물자타입
			OUT_PORT									= 92,		//출항지
			COUNTRY										= 93,		//국적
			IN_PORT										= 94,		//입항지
			CREW_GENERAL								= 95,		//선원
			CARGO_ON_BOARD								= 96,		//적재물
			TGT_LONGITUDE								= 97,		//Other 좌표(경도#1)
			TGT_LATITUDE								= 98,		//Other 좌표(위도#1)
			COUNT										= 99,		//순서
			RPT_STYL									= 100,		//보고서 유형
			RPT_TITLE									= 101,		//보고서 제목
			RPT_CONTENTS								= 102,		//보고서 내용
			HARPOON_MODE								= 103,		//하픈 모드
			RBL_MODE									= 104,		//RBL 모드
			MINE_SPEED									= 105,		
			WEAPON_SUBTYPE								= 107,		//무장 Sub Type
			
			THIRD_NAME									= 141,		//연동위한 표적명

			PLAT_CLASS									= 106,		//플랫폼 구분(Class)
			OBJECT_MANAGE								= 200,		//객체 생성/소멸
			MAGIC_ORD									= 201,		//매직명령 구분자
			
			ATOMIC_TYPE									= 600,		//Atomic 종류
			
			GRP_AMMUNITION								= 701,		//탄약 그룹코드
			GRP_TORPEDO									= 702,		//어뢰 그룹코드
			GRP_DEPTHCHARGE								= 703,		//폭뢰 그룹코드
			GRP_OIL										= 704,		//유류 그룹코드
			GRP_CREWMAN									= 705,		//인원 그룹코드
			GRP_MOVEREPAIR								= 706,		//기동수리부속 그룹코드
			GRP_DETECTREPAIR							= 707,		//탐지수리부속 그룹코드
			GRP_WEAPONREPAIR							= 708,		//무장수리부속 그룹코드
			GRP_COMMREPAIR								= 709,		//통신수리부속 그룹코드
			GRP_EQUIPMENT								= 710,		//장비 그룹코드
			GRP_MINE									= 711,		//기뢰 그룹코드
			GRP_MISSILE									= 712,		//유도탄 그룹코드
			GRP_BOMB									= 713,		//폭탄 그룹코드	
			GRP_ROCKET									= 714,		//로켓 그룹코드
			GRP_SONOBUOY								= 715,		//소노부이 그룹코드
			GRP_SUS										= 716,		//SUS 그룹코드
			GRP_CHAFF									= 717,		//채프 그룹코드
			GRP_DECOY									= 718,		//Decoy 그룹코드
			GRP_CIWS									= 719,		// CIWS 그룹 코드

			GRP_DAMAGERATE								= 721,		//손상률 그룹코드
			GRP_RECOVERY_NOT							= 722,		//정비불가 그룹코드
			GRP_DAMAGEPART								= 723,		//손상부위 그룹코드

			GRP_DEATH									= 731,		//사망자 그룹코드 
			GRP_INJURY									= 732,		//부상자 그룹코드 
			GRP_LOSS									= 733,		//실종자 그룹코드 
			GRP_EVACUAT									= 734,		//후송자 그룹코드 
			GRP_EMBARPER								= 735,		//입원자 그룹코드 
			GRP_REVIVE									= 736,		//회복자 그룹코드 
			GRP_SUMMONS									= 737,		//동원자 그룹코드 
			GRP_RESERVE									= 738,		//예비자 그룹코드 
			GRP_PRISONER								= 739,		//포로 그룹코드
			GRP_REPCAP									= 740,		//이동정비반 그룹코드
			/*
			GRP_INJURY									= 731,		//부상인원 그룹코드
			GRP_DEATH									= 732,		//사망인원 그룹코드
			GRP_LOSS									= 733,		//실종인원 그룹코드
			GRP_EVACUAT									= 734,		//후송인원 그룹코드
			GRP_EMBARPER								= 735,		//편승인원 그룹코드
			GRP_INCREASE								= 736,		//증가인원 그룹코드
			GRP_DECREASE								= 737,		//감소인원 그룹코드
			GRP_RESERVE									= 738,		//예비인원 그룹코드
			GRP_REVIVE									= 739,		//회복인원 그룹코드
			GRP_SUMMONS									= 740,		//동원인원 그룹코드
			*/
			GRP_TIMECOORD								= 751,		//시간 및 좌표그룹
			GRP_AIRCRAFT								= 752,		//항공기 그룹
			GRP_SHIP									= 753,		//수상함그룹
			GRP_SUBMARINE								= 754,		//잠수함그룹
			GRP_VEHICLE									= 755,		//육상차량그룹
			GRP_UNIT									= 756,		//부대그룹
			GRP_EMBAR									= 757,		//탑재그룹
			GRP_CYCLE									= 758,		//주파그룹
			GRP_TIMEEXECOORD							= 759,		//연습시간과 좌표그룹
			GRP_EXERCOORD								= 760,		//연습대기지점및 플랫폼
			
			GRP_PLATID									= 770,		//플랫폼 그룹코드
			GRP_WEAPON									= 771,		//무장과 장비 그룹코드
			GRP_SENSOR									= 772,		//그룹코드(탐지장비 유형/ID/이름
			GRP_AIRATTACKLIST							= 773,		//무장과 표적 그룹코드
			GRP_PLATBOUNDARY							= 774,		//플랫폼ID와 경계구역

			GRP_COORD									= 775,		//그룹 좌표
	
			CTL_RATIO									= 800,		//게임 배속

			NMS_VIEW									= 899,		//Node의 VIEW
			NMS_SN										= 900,		//Node의 SN
			NMS_WSID									= 901,		//Node의 W/S ID
			NMS_CLASS_ID								= 902,		//Node의 Class ID
			NMS_GROUP_ID								= 903,		//Node의 Group ID
			NMS_GROUP_NAME								= 904,		//Node의 Group Name
			NMS_NODE_IP									= 905,		//Node의 IP Address
			NMS_NODE_DESC								= 906,		//Node의 설명
			NMS_PARENT_SN								= 907,		//접속 Node의 SN
			NMS_NUM_OF_PKT								= 908,		//Packet량
			NMS_NUM_OF_RECV								= 909,		//Node가 받은 Packet량
			NMS_NUM_OF_SEND								= 910,		//Node가 보낸 Pack량
			NMS_DISK_INFO								= 912,		//Server의 Dist정보
			NMS_CPU_INFO								= 913,		//Server의 CPU 정보
			NMS_RESULT									= 920,		//NMS 처리결과
			NMS_MSG										= 930,		//NMS에서 사용하는 Message
			NMS_FED_GRP									= 941,		//federate ID 그룹패킷 항목
			NMS_FROM_TO									= 942,		//FROM,TO
			NMS_CON_VALUE								= 950,		//인증 종류 0:비연결 1:연결

			CTL_PARAM_RPHDE								= 951,		//비사통 명중률(RPH).
			CTL_PARAM_RPH								= 952,		//사통 명중률(RPH). 
			CTL_PARAM_TGAIR								= 953,		//대공 표적일 때의 명중 감소율
			CTL_PARAM_TGMISS							= 954,		//유도탄 표적일 때의 명중 감소율
			CTL_PARAM_NIGHT								= 955,		//야간시 명중 감소율
			CTL_PARAM_WAVERPH							= 956,		//해상상태에 따른 명중 감소율.
			CTL_PARAM_RESPEEDRPH						= 957,		//상대속력에 따른 명중 감소율.
			CTL_PARAM_PARAMCODE							= 958,		// PARAM CODE
			CTL_PARAM_MANAGER							= 959,		// 파라메터
			
			CTL_PARAM_PH								= 960,		// 표적명중율(%) param:183
			CTL_PARAM_DELAY								= 961,		// 재장전지연시간 param:272
			CTL_PARAM_UNIT								= 962,		// 특수부대 탑재능력(팀) param:26
			CTL_PARAM_AMAX								= 963,		// 최대고도(feet) param:156
			CTL_PARAM_MNALT								= 964,		// 최저고도(feet) param:157
			CTL_PARAM_AIRS								= 965,		//항공기 주기능력 param:42

			IO_MODEL									= 1000,		//IO_MODEL
			IO_ROLE										= 1001,		//IO_ROLE
			IO_SIZE										= 1002,		//IO_SIZE
			IO_NUM										= 1003,		//IO_NUM
			IO_UNITNUM									= 1004,		//IO_UNITNUM
			SIMTIME										= 1005,		//SIMTIME
			CTL_SAVE_LABEL								= 1006,		//CTL_SAVE_LABEL
			CTL_SAVE_TIME								= 1007,		//CTL_SAVE_TIME
			CTL_RESTORE_LABEL							= 1008,		//CTL_RESTORE_LABEL
			CTL_CURTIME									= 1010,		//현재시간 상황도로 보냄.
			CTL_TIME_DELAY								= 1011		//모의 시간 delay 현황		// 1 : delay,2:running
		};
};

#endif
