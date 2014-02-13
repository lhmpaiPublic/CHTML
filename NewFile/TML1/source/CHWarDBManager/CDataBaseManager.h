#pragma once

#include "StdAfx.h"
// 
// 작성자		:	현진철
// 설  명			:	DataBase Manager	(ItemConst항목이 모두 DB 화 되어져 있어야 한다)
// 수정날짜		:	
// 수정내용		:	
//

#ifdef	AFX_EXT_CLASS
	#undef	AFX_EXT_CLASS
	#ifdef	CHWARDBMANAGER_IMPL
	#define	AFX_EXT_CLASS	AFX_CLASS_EXPORT
	#else
		#define	AFX_EXT_CLASS	AFX_CLASS_IMPORT
	#endif
#endif

#define		KOREANAME		1
#define		ENGLISHNAME		2

class CQuery;

// DB 관련 클래스
class AFX_EXT_CLASS CDataBaseManager
{
protected:
	CQuery *m_pQry;											// 쿼리 컨트롤 변수
	CString	m_strResult;									// 쿼리 결과 저장용
	UINT	m_uLanageType;									// 언어 저장용
	CString	m_strTmp;										// 임시 저장용
public:
	CDataBaseManager(void);									// 생성자
	~CDataBaseManager(void);								// 소멸자
	CDataBaseManager(CString strFile);						// 생성자
	
	UINT GetLangageType(void);								// 현재 언어타입
	void SetLangageType(UINT nType);						// 현재 언어타입세팅
	void MakeSqlStr(UINT nID,CString strType);				// sql 만들기 함수...

	BOOL GetList(vector<CString>* pvtstring,CString Sql,	CString ColName);	// 값 리스트
	BOOL GetSpeedList(vector<SqlData>* pvtdata,UINT PlatfType);					// 스피드 리스트
	BOOL GetElevationList(vector<SqlData>* pvtdata,UINT PlatfType);				// 고도 심도 리스트
//	BOOL GetToolbarList(vector<ToolBarData>* pvtdata,UINT ToolbarType);			// 툴바 리스트 불러온다.
//	BOOL UpdateToolbarList(UINT nIdx,BOOL show);

	// 데이터 베이스 파일 열기
	CString GetAirCraftCat(UINT nType);					// 항공기 유형(중분류 : CAT)
	CString GetAirCraftClass(UINT nType);				// 항공기 유형(대분류 : Class)
	CString GetAirCraftType(UINT nType);				// 항공기 유형(소분류 : Type)
	CString GetModelType(UINT nType);					// ModelType
	CString GetObjectType(UINT nType);				// 기동 및 탑재 객체
	CString GetCourseFlag(UINT nType);				// 진방위/상대방위 구분
	CString GetSubClass(UINT nType);					// 잠수함 유형(대분류 : Class)
	CString GetSubType(UINT nType);					// 잠수함 유형(소분류 : Type)
	CString GetShipType(UINT nType);					// 잠수함 유형(중분류 : CAT)
	CString GetAirLanding(UINT nType);					// 함정에 착륙가능한 항공기 타입
	CString GetShipClass(UINT nType);					// 수상함 유형(대분류 : Class)
	CString GetShipCat(UINT nType);						// 수상함 유형(중분류 : CAT)
	CString GetAttitude(UINT nType);						// 함정의 태세
	CString GetOpAttitude(UINT nType);					// 작전 태세
	CString GetMisAttitude(UINT nType);					// 임무 태세
	CString GetWaterCourseMode(UINT nType);		// 출/입항 구분
	CString GetFormationPlatType(UINT nType);		// 진형함정 구분.
	CString GetBaseType(UINT nType);					// 기지 유형(소분류 : Type)
	CString GetTactics(UINT nType);						// 전술기동의 종전/일제회전
	CString GetSensorType(UINT nType);				// SensorType
	CString GetRadarType(UINT nType);					// RadarType
	CString GetIffDeviceType(UINT nType);				// IffDeviceType
	CString GetSonarClass(UINT nType);				// 소나 분류
	CString GetSonarType(UINT nType);					// 소나 타입
	CString GetDetectType(UINT nType);				// DetectType
	CString GetMineweaponType(UINT nType);		// 기뢰타입및 종류 구분
	CString GetMoveType(UINT nType);					// 기동구분
	CString GetSpeedType(UINT nType);				// 속력구분
	CString GetRouteType(UINT nType);					// RouteType
	CString GetFormationType(UINT nType);			// 정보 타입
	CString GetElevationType(UINT nType);				// 고/심도구분
	CString GetSearchType(UINT nType);				// 검색방법
	CString GetAirMission(UINT nType);					// 항공기 임무
	CString GetSide(UINT nType);							// 세력구분
	CString GetOnOff(UINT nType);						// 장비 ON/OFF
	CString GetEngageMethod(UINT nType);			// 교전방법
	CString GetEngageMode(UINT nType);				// 발사모드
	CString GetGunType(UINT nType);					// 함포유형
	CString GetDepthChargeSubType(UINT nType);	// 폭뢰유형
	CString GetAirGunType(UINT nType);				// 기총 유형
	CString GetMissileType(UINT nType);				// 미사일 유형
	CString GetMissileSubType(UINT nType);			// 미사일 서브 타입
	CString GetHarpoonMode(UINT nType);			// HARPOON 유도탄 발사 모드
	CString GetRBLPattern(UINT nType);				// RBL 모드 탐색 패턴
	CString GetBombType(UINT nType);					// 폭탄 타입
	CString GetRocketType(UINT nType);				// 로켓 타입
	CString GetCiwsType(UINT nType);					// Ciws 타입
	CString GetDecoyType(UINT nType);				// DECOY 타입
	CString GetEquipType(UINT nType);					// EquipTyp
	CString GetEquipFunction(UINT nType);				// EquipFunction 
	CString GetAmmunitionType(UINT nType);			// AmmunitionType
	CString GetTorpedoType(UINT nType);				// TorpedoType
	CString GetDepthChargeType(UINT nType);		// DepthChargeType
	CString GetOilType(UINT nType);						// OilType
	CString GetMunitionType(UINT nType);				// 군수품 구분
	CString GetSupportType(UINT nType);				// 보급 구분
	CString GetSupportPattern(UINT nType);			// 기동군수 수급패턴
	CString GetSupplyStop(UINT nType);				// 보급중지 및 불가 타입
	CString GetMoveRepair(UINT nType);				// 기동체계 수리부속
	CString GetDetectRepair(UINT nType);				// 탐지체계 수리부속
	CString GetWeaponRepair(UINT nType);			// 무장체계 수리부속
	CString GetCommRepair(UINT nType);				// 통신체계 수리부속
	//CString GetRecoveryType(UINT nType);			// RecoveryType
	CString GetDontRecovery(UINT nType);			// 수리불가 사유
	CString GetDamagePart(UINT nType);				// 통제 손상복구 체계
	CString GetLossManType(UINT nType);			// 인원 손상
	CString GetUnitType(UINT nType);					// 부대형태
	CString GetInfiltType(UINT nType);					// 특수전팀 침투방법
	CString GetVehicleType(UINT nType);				// 육상차량 유형(소분류 : Type)
	CString GetPersonType(UINT nType);				// 인사
	CString GetEnvType(UINT nType);					// 전장환경 타입
	CString GetEnvSubType(UINT nType);				// EnvSubType
	CString GetCrewType(UINT nType);					// 인원
	CString GetOperMode(UINT nType);					// 장비의 사용 유무
	CString GetSpcMissionType(UINT nType);			// 특수부대 임무 구분
	CString GetZonePattern(UINT nType);				// 소보브이 존 패턴
	CString GetBaseSector (UINT nType);				// 기지시설
	CString GetTargetType (UINT nType);				// 표적 유형
	CString GetInformationType (UINT nType);			// 정보 수단
	CString GetTargetSize(UINT nID);						// 타겟 사이즈
	CString GetHidingState(UINT nID);					// 은폐 상태
	CString GetChemBioType(UINT nID);					// 화생방작용제타입
	CString GetChemBioName(UINT nID);				// 화생방작용제명
	CString GetChemBioContinue(UINT nID);			// 화생방작용제 지속성 여부
	CString GetChemBioWaterAir(UINT nID);			// 화생방작용제 액체 기체 여부
	CString GetChemBioSpread(UINT nID);				// 화생방 확산여부
	CString GetAirCondition(UINT nID);					// 공기안정도
	CString GetMoppType(UINT nID);						// Mopp Type
	CString GetTorpedoSubType(UINT nID);			// 어뢰 SubType
	CString GetSubMission(UINT nID);					// 항공기 임무
	CString GetRecoveryPattern(UINT nID);				// 수리 구분
	CString GetPlanState(UINT nID);						// 계획관련 상태정보
	CString GetMineRouteType(UINT nID);				// 기뢰구역 정보
	CString GetPortType(UINT nID);						// 항로구분
	CString GetDamageEquip(UINT nID);					// 장비 손상 정도
};