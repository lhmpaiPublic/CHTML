#include "StdAfx.h"
#include ".\cdatabasemanager.h"

CDataBaseManager::CDataBaseManager(void)
{
	m_pQry = new CQuery;

	m_pQry->Connect(1,DEV_DBPATH);

	m_uLanageType = KOREANAME;
}

CDataBaseManager::CDataBaseManager(CString strFile)
{
	m_pQry = new CQuery;

	m_pQry->Connect(1, (LPSTR)(LPCSTR)strFile);

	m_uLanageType = KOREANAME;
}

CDataBaseManager::~CDataBaseManager(void)
{
	delete m_pQry;
}
// 현재 언어타입
UINT CDataBaseManager::GetLangageType(void)
{
	return m_uLanageType;
}
// 현재 언어타입세팅
void CDataBaseManager::SetLangageType(UINT nType)
{
	m_uLanageType = nType;
}
void CDataBaseManager::MakeSqlStr(UINT nID,CString strType)
{
	CString Sql;
	switch(m_uLanageType)
	{
	case KOREANAME:
		Sql.Format("Select Name from %s where ID = %d",strType,nID);
		break;
	case ENGLISHNAME:
		Sql.Format("Select ORG_NAME from %s where ID = %d",strType,nID);
		break;
	default:
		Sql.Format("Select Name from %s where ID = %d",strType,nID);
	}
	if(!m_pQry->Exec(Sql))
	{
		m_pQry->Clear();
		return;
	}
	if(m_pQry->Fetch() == SQL_NO_DATA)
	{
		m_pQry->Clear();
		return;
	}
	char tmp[255];
	memset(tmp,0,sizeof(tmp));

	m_pQry->GetStr(1,tmp);
	m_strResult.Format("%s",tmp);
	m_pQry->Clear();
}
BOOL CDataBaseManager::GetList(vector<CString>* pvtstring,CString Sql,CString ColName)
{
	CString tmp;
	char temp[255];
	vector<CString>::iterator str_it;

	if(!m_pQry->Exec(Sql))
	{
		m_pQry->Clear();
		return 0;
	}
	
	while (m_pQry->Fetch() != SQL_NO_DATA)
	{
		m_pQry->GetStr((LPSTR)(LPCTSTR)ColName,temp);
		tmp.Format("%s",temp);
		memset(temp,0,255);
        pvtstring->push_back(tmp);
	}
	
	m_pQry->Clear();

	return 0;
}

//스피트 리스트 불러온다.
BOOL CDataBaseManager::GetSpeedList(vector<SqlData>* pvtdata,UINT PlatfType)
{
	CString Sql;
	
	pvtdata->clear();

	Sql.Format("select ID,NAME from TSpeedType Where TYPE = %d  order by ID",PlatfType);
	
	if(!m_pQry->Exec(Sql))
	{
		m_pQry->Clear();
		return FALSE;
	}

	SqlData data;
	char tmp[100];
	memset(tmp,0,100);
	while (m_pQry->Fetch() != SQL_NO_DATA)
	{
		data.ID = m_pQry->GetInt("ID");
		m_pQry->GetStr("NAME",tmp);
		data.Name = tmp;
		
		pvtdata->push_back(data);
	}
	
	m_pQry->Clear();
	
	return TRUE;
}
//고도 리스트
BOOL CDataBaseManager::GetElevationList(vector<SqlData>* pvtdata,UINT PlatfType)
{
	CString Sql;

	pvtdata->clear();

	Sql.Format("select ID,NAME from TElevationType Where TYPE = %d  order by ID",PlatfType);
	
	if(!m_pQry->Exec(Sql))
	{
		m_pQry->Clear();
		return FALSE;
	}

	SqlData data;
	char tmp[100];
	memset(tmp,0,100);
	while (m_pQry->Fetch() != SQL_NO_DATA)
	{
		data.ID = m_pQry->GetInt("ID");
		m_pQry->GetStr("NAME",tmp);
		data.Name = tmp;
		
		pvtdata->push_back(data);
	}
	
	m_pQry->Clear();
	
	return TRUE;
}

// 항공기 종류T
CString CDataBaseManager::GetAirCraftCat(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TAirCraftCat");// 
	return m_strResult;
}
// 항공기 종류
CString CDataBaseManager::GetAirCraftClass(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TAirCraftClass");// 
	return m_strResult;
} 
// 항공기 종류
CString CDataBaseManager::GetAirCraftType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TAirCraftType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetModelType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TModelType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetObjectType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TObjectType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetCourseFlag(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TCourseFlag");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetSubClass(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TSubClass");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetSubType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TSubType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetShipType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TShipType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetAirLanding(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TAirLanding");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetShipClass(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TShipClass");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetShipCat(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TShipCat");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetAttitude(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TAttitude");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetOpAttitude(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TOpAttitude");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetMisAttitude(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TMisAttitude");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetWaterCourseMode(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TWaterCourseMode");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetFormationPlatType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TFormationPlatType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetBaseType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TBaseType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetTactics(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TTactics");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetSensorType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TSensorType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetRadarType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TRadarType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetIffDeviceType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TIffDeviceType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetSonarClass(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TSonarClass");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetSonarType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TSonarType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetDetectType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TDetectType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetMineweaponType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TMineweaponType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetMoveType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TMoveType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetSpeedType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TSpeedType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetRouteType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TRouteType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetFormationType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TFormationType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetElevationType(UINT nID)
{
	m_strResult = "";
	MakeSqlStr(nID,"TElevationType");// 
	return m_strResult;

}
//
CString CDataBaseManager::GetSearchType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TSearchType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetAirMission(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TAirMission");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetSide(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TSide");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetOnOff(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TOnOff");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetEngageMethod(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TEngageMethod");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetEngageMode(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TEngageMode");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetGunType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"GunType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetDepthChargeSubType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TDepthChargeSubType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetAirGunType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TAirGunType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetMissileType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TMissileType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetMissileSubType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TMissileSubType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetHarpoonMode(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"THarpoonMode");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetRBLPattern(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TRBLPattern");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetBombType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TBombType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetRocketType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TRocketType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetCiwsType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TCiwsType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetDecoyType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TDecoyType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetEquipType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TEquipType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetEquipFunction(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TEquipFunction");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetAmmunitionType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TAmmunitionType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetTorpedoType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TTorpedoType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetDepthChargeType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TDepthChargeType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetOilType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TOilType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetMunitionType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TMunitionType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetSupportType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TSupportType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetSupportPattern(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TSupportPattern");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetSupplyStop(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TSupplyStop");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetMoveRepair(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TMoveRepair");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetDetectRepair(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TDetectRepair");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetWeaponRepair(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TWeaponRepair");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetCommRepair(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TCommRepair");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetDontRecovery(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TDontRecovery");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetDamagePart(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TDamagePart");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetLossManType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TLossManType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetUnitType(UINT nID)
{
	
	m_strResult = "";
	MakeSqlStr(nID,"TUnitType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetInfiltType(UINT nID)
{
	m_strResult = "";
	MakeSqlStr(nID,"TInfiltType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetVehicleType(UINT nID)
{
	m_strResult = "";
	MakeSqlStr(nID,"TVehicleType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetPersonType(UINT nID)
{
	m_strResult = "";
	MakeSqlStr(nID,"TPersonType");// 
	return m_strResult;
}

//
CString CDataBaseManager::GetEnvType(UINT nID)
{
	m_strResult = "";
	MakeSqlStr(nID,"TEnvType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetEnvSubType(UINT nID)
{
	m_strResult = "";
	MakeSqlStr(nID,"TEnvSubType");// 
	return m_strResult;
}
//
CString CDataBaseManager::GetCrewType(UINT nID)
{
	m_strResult = "";
	MakeSqlStr(nID,"TCrewType");// 
	return m_strResult;
}

//
CString CDataBaseManager::GetOperMode(UINT nID)
{
	m_strResult = "";
	MakeSqlStr(nID,"TOperMode");// 
	return m_strResult;
}
CString CDataBaseManager::GetSpcMissionType(UINT nID)
{
	m_strResult = "";
	MakeSqlStr(nID,"TSpcMissionType");// 
	return m_strResult;
}
CString CDataBaseManager::GetZonePattern(UINT nID)
{
	m_strResult = "";
	MakeSqlStr(nID,"TZonePattern");// 
	return m_strResult;
}

CString CDataBaseManager::GetBaseSector(UINT nID)
{
	m_strResult = "";
	MakeSqlStr(nID,"TBaseSector");// 
	return m_strResult;
}
CString CDataBaseManager::GetTargetType(UINT nID)
{
	m_strResult = "";
	MakeSqlStr(nID,"TTargetType");// 
	return m_strResult;
}
CString CDataBaseManager::GetInformationType(UINT nID)
{
	m_strResult = "";
	MakeSqlStr(nID,"TInformationType");// 
	return m_strResult;
}
CString CDataBaseManager::GetTargetSize(UINT nID)
{
	m_strResult = "";
	MakeSqlStr(nID,"TTargetSize");// 
	return m_strResult;
}
CString CDataBaseManager::GetHidingState(UINT nID)
{
	m_strResult = "";
	MakeSqlStr(nID,"THidingState");// 
	return m_strResult;
}
CString CDataBaseManager::GetChemBioType(UINT nID)				//화생방작용제타입
{
	m_strResult = "";
	MakeSqlStr(nID,"TChemBioType");// 
	return m_strResult;
}
CString CDataBaseManager::GetChemBioName(UINT nID)				//화생방작용제명
{
	m_strResult = "";
	MakeSqlStr(nID,"TChemBioName");// 
	return m_strResult;
}
CString CDataBaseManager::GetChemBioContinue(UINT nID)		//화생방작용제 지속성 여부
{
	m_strResult = "";
	MakeSqlStr(nID,"TChemBioContinue");// 
	return m_strResult;
}
CString CDataBaseManager::GetChemBioWaterAir(UINT nID)			//화생방작용제 액체 기체 여부
{
	m_strResult = "";
	MakeSqlStr(nID,"TChemBioWaterAir");// 
	return m_strResult;
}
CString CDataBaseManager::GetChemBioSpread(UINT nID)			//화생방 확산여부
{
	m_strResult = "";
	MakeSqlStr(nID,"TChemBioSpread");// 
	return m_strResult;
}
CString CDataBaseManager::GetAirCondition(UINT nID)				//공기안정도
{
	m_strResult = "";
	MakeSqlStr(nID,"TAirCondition");// 
	return m_strResult;
}
CString CDataBaseManager::GetMoppType(UINT nID)					//Mopp Type
{
	m_strResult = "";
	MakeSqlStr(nID,"TMoppType");// 
	return m_strResult;
}
CString CDataBaseManager::GetTorpedoSubType(UINT nID)			//어뢰 SubType
{
	m_strResult = "";
	MakeSqlStr(nID,"TTorpedoSubType");// 
	return m_strResult;
}

CString CDataBaseManager::GetSubMission(UINT nID)				//어뢰 SubType
{
	m_strResult = "";
	MakeSqlStr(nID,"TSubMission");// 
	return m_strResult;
}

CString CDataBaseManager::GetRecoveryPattern(UINT nID)			//수리 구분
{
	m_strResult = "";
	MakeSqlStr(nID,"TRecoveryPattern");// 
	return m_strResult;
}
CString CDataBaseManager::GetPlanState(UINT nID)					//특수전 상태 정보
{
	m_strResult = "";
	MakeSqlStr(nID,"TPlanState");// 
	return m_strResult;
}
CString CDataBaseManager::GetMineRouteType(UINT nID)			//기뢰구역 정보
{
	m_strResult = "";
	MakeSqlStr(nID,"TMineRouteType");// 
	return m_strResult;
}				
CString CDataBaseManager::GetPortType(UINT nID)						//항로구분
{
	m_strResult = "";
	MakeSqlStr(nID,"TPortType");// 
	return m_strResult;
}
CString CDataBaseManager::GetDamageEquip(UINT nID)						//장비 손상 정도
{
	m_strResult = "";
	MakeSqlStr(nID,"TDamageEquip");// 
	return m_strResult;
}