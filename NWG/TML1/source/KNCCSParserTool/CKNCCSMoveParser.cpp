#include "stdafx.h"
#include ".\..\CHWarGamePacket\Packet.h"
#include "CKNCCSMoveParser.h"
#include ".\cknccsmoveparser.h"
#include ".\..\KNCCSParserTool\knccsparsertool.h"
#include ".\..\CHToKNCCS\CHToKNCCSDlg.h"
#include ".\..\CHToKNCCS\ch232data.h"

CKNCCSMoveParser::CKNCCSMoveParser(void)
: m_nInitCount(0)
{
	m_uGameType = 0;
	pCHToKNCCSDlg = NULL;
	SetInitCount();
}

CKNCCSMoveParser::~CKNCCSMoveParser(void)
{
}

void CKNCCSMoveParser::SetWsIdNSide(CString strId, UINT pSide,UINT nGameType)
{
	m_strWSId = strId;
	m_nSide = pSide;
	m_uGameType = nGameType;
}

BOOL CKNCCSMoveParser::SetParsingData(CPacket *pPacket)
{
	m_pPacket = pPacket;
	return Processing();
}

BOOL CKNCCSMoveParser::Processing()
{
	CString strRpt;
	//  적군 아군 통제관에 따라 파싱을 다르게 해야 한다...(5월 3일 )
	UINT OrderCode = m_pPacket->getOrderCode();	// Order Type ==> (Idx =2)
	UINT	nSide = m_pPacket->getSide();

	switch(OrderCode)
	{
	case COrder::GT_INIT_MPLAT:
		if(Processing_G100())					//기동플랫폼 초기화
		{
			G100++;
			return TRUE;
		}
		break;
	case COrder::GT_MOVE:
		if(Processing_G110())					//귀환	또는 기동
		{
			G110++;
			return TRUE;
		}
		break;
	default:
		if(nSide == m_nSide || m_nSide == CItemConst::GREEN)
		{
			switch(OrderCode)
			{
			case COrder::RPT_RETURN :	 
				if(Processing_3114())			//입항 완료 보고서
				{
					C3114++;
					return TRUE;
				}
				break;
			case COrder::RPT_AIR_RETURN:	 
				if(Processing_3115())			//착륙 완료 보고서
				{
					C3115++;
					return TRUE;
				}
				break;
			default:
				strRpt.Format("CKNCCSMoveParser => Report Code %d 구현 중",OrderCode);
				WriteErr_Log(strRpt);
				break;
			}
		}
		break;
	}
	return FALSE;
}

// 기동 플랫폼 초기화
// 동일군은 View가 다르더라도 전시하도록 변경 .9.15
BOOL CKNCCSMoveParser::Processing_G100()
{
	CString PlatCode, strtmp;
	UINT PlatID,PlatCate,PlatClass,PlatType,PlatSubtype,Attitude,Pow,MoveType;
	double lon,lat,Elevation,course,speed;
	int	Mopp,oil,battery,BaseID;

	BaseID = m_pPacket->getValueAsInt(COrder::PARENT_ID);
	// 기지내에 있으면 생성 취소
	if(BaseID) 
	{
		return FALSE;
	}
	MoveType = m_pPacket->getValueAsInt(COrder::MOVE_TYPE);
	// 침몰이면 생성 취소
	if(MoveType == CItemConst::MT_SINKED)
	{
		return FALSE;
	}
	PlatSubtype = m_pPacket->getValueAsInt(COrder::PLAT_STYL);	// 4
	//SubType 가 0 일경우 에러 메시지 생성...
	if(PlatSubtype == 0)
	{
		WriteErr_Log(strtmp);
		return FALSE;
	}

	PlatID = m_pPacket->getValueAsInt(COrder::PLAT_ID);			// 5
	PlatClass = m_pPacket->getValueAsInt(COrder::PLAT_CLASS);	// 106
	PlatCate = m_pPacket->getValueAsInt(COrder::PLAT_TYPE);		// 2
	PlatType = m_pPacket->getValueAsInt(COrder::PLAT_CATE);		// 3
	Attitude = m_pPacket->getValueAsInt(COrder::PLAT_BEHV);// 태세값...// Op_Attitude 7
	strtmp.Format("%s",m_pPacket->getValueAsStr(COrder::PAT_NAME));	//	15
	lon = m_pPacket->getValueAsDouble(COrder::LONGITUDE);		// 14
	lat = m_pPacket->getValueAsDouble(COrder::LATITUDE);		// 74
	course = m_pPacket->getValueAsDouble(COrder::COURSE);		// 11
	speed = m_pPacket->getValueAsDouble(COrder::SPEED);			// 9
	Elevation = m_pPacket->getValueAsDouble(COrder::ALTITUDE);	// 12
	PlatCode.Format("%s",m_pPacket->getValueAsStr(COrder::PARAM_CODE)); // 73 플랫 코드
	Mopp = m_pPacket->getValueAsInt(COrder::ENV_VALUE);		//Mopp 단계 67
	Pow = (UINT)m_pPacket->getValueAsDouble(COrder::PLAT_PWR);	//	8

	CItemConst::TSide cId = m_pPacket->getSide();

	if(pCHToKNCCSDlg == NULL) return FALSE;
	if(PlatCate != CItemConst::SUBMARINE && PlatCate != CItemConst::SHIP && PlatCate != CItemConst::AIRCRAFT)	
		return FALSE;

	char ds[16];
	memset(ds, 0, 16);
	char* p1001 = NULL;

	strtmp.Replace("/", "\\/");
	pCHToKNCCSDlg->GetParserTool()->Get2525NameArr(ds, cId, PlatCate, PlatSubtype);
	if(PlatCate == CItemConst::SUBMARINE)
	{
		battery = (int)m_pPacket->getValueAsDouble(COrder::BAT_CHRG_RATE);
		p1001 = Parser1001(PlatID, cId, PlatCate, PlatClass, PlatType, PlatSubtype, speed, course, lon, lat, Attitude, Pow, Mopp, Elevation, battery, ds, strtmp.GetLength(), (LPSTR)(LPCSTR)strtmp);
		strLog.Format("%d,%d,%d,%d,%d,%d,%f,%f,%f,%f,%d,%d,%d,%f,%d,%s,%d,%s\n",PlatID, cId, PlatCate, PlatClass, PlatType, PlatSubtype, speed, course, lon, lat, Attitude, Pow, Mopp, Elevation, battery, ds, strtmp.GetLength(), strtmp);
	}
	else if(PlatCate == CItemConst::SHIP || PlatCate == CItemConst::AIRCRAFT)
	{
		oil = (int)m_pPacket->getValueAsDouble(COrder::FUEL_QNTY_RATE);		//초기 유류 잔량
		p1001 = Parser1001(PlatID, cId, PlatCate, PlatClass, PlatType, PlatSubtype, speed, course, lon, lat, Attitude, Pow, Mopp, Elevation, oil, ds, strtmp.GetLength(), (LPSTR)(LPCSTR)strtmp);
		strLog.Format("%d,%d,%d,%d,%d,%d,%f,%f,%f,%f,%d,%d,%d,%f,%d,%s,%d,%s\n",PlatID, cId, PlatCate, PlatClass, PlatType, PlatSubtype, speed, course, lon, lat, Attitude, Pow, Mopp, Elevation, oil, ds, strtmp.GetLength(), strtmp);
	}

	if(p1001)
	{
		if(pCHToKNCCSDlg)
			pCHToKNCCSDlg->m_pQueue->Push232(p1001, strParser.GetLength());

		if(PlatCate == CItemConst::SHIP && cId == CItemConst::BLUE)
		{
			CString strTmp;
			CDataBase CData;

			InitXml(M_CHA15392);		//시작
			strTmp.Format("%s/%d/%s/%d/1/%d", CData.InputDateTime((long)m_pPacket->getSimTime()).Left(12), PlatID, strtmp, USED_UNIT, m_pPacket->getSide());
			WriteXml(strTmp);
			CloseXmL();		//종료

			if(strParsing)
			{
				if(pCHToKNCCSDlg)
					pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParsing, strParsing.GetLength());
				return TRUE;
			}
		}
		// 여기까지 정보 페킷

		return TRUE;
	}
	return FALSE;
}

// 기동 타입에 따른 기동 방법 파싱
BOOL CKNCCSMoveParser::Processing_G110()
{
	CString PlatCode, strtmp;
	UINT PlatID,PlatCate,PlatClass,PlatType,PlatSubtype,Attitude,Pow,MoveType;
	double lon,lat,Elevation,course, speed;
	int	Mopp,battery,oil,BaseID;

	BaseID = m_pPacket->getValueAsInt(COrder::PARENT_ID);
	PlatID = m_pPacket->getValueAsInt(COrder::PLAT_ID);			// 5
	PlatClass = m_pPacket->getValueAsInt(COrder::PLAT_CLASS);	// 106
	PlatCate = m_pPacket->getValueAsInt(COrder::PLAT_TYPE);		// 2
	PlatType = m_pPacket->getValueAsInt(COrder::PLAT_CATE);		// 3
	PlatSubtype = m_pPacket->getValueAsInt(COrder::PLAT_STYL);	// 4
	Attitude = m_pPacket->getValueAsInt(COrder::PLAT_BEHV);// 태세값...// Op_Attitude 7
	lon = m_pPacket->getValueAsDouble(COrder::LONGITUDE);		// 14
	lat = m_pPacket->getValueAsDouble(COrder::LATITUDE);		// 74
	course = m_pPacket->getValueAsDouble(COrder::COURSE);		// 11
	speed = m_pPacket->getValueAsDouble(COrder::SPEED);			// 9
	Elevation = m_pPacket->getValueAsDouble(COrder::ALTITUDE);	// 12
	PlatCode.Format("%s",m_pPacket->getValueAsStr(COrder::PARAM_CODE)); // 73 플랫 코드
	Mopp = m_pPacket->getValueAsInt(COrder::ENV_VALUE);		//Mopp 단계 67
	Pow = (UINT)m_pPacket->getValueAsDouble(COrder::PLAT_PWR);	// 8
	strtmp.Format("%s",m_pPacket->getValueAsStr(COrder::PAT_NAME));	//	15

	CItemConst::TSide cId = m_pPacket->getSide();

	if(pCHToKNCCSDlg == NULL) return FALSE;

	strtmp.Replace("/", "\\/");
	MoveType = m_pPacket->getValueAsInt(COrder::MOVE_TYPE);			// MoveType(1)
	if(MoveType == CItemConst::MT_SINKED || BaseID)
	{
		CString strTmp;
		char ds[16];
		memset(ds, 0, 16);
		char* p0999 = NULL;
		strLog.Format("%d,%s\n",PlatID, strtmp);

		if(PlatCate == CItemConst::SHIP)
		{
			CDataBase CData;

			InitXml(M_CHA35392);		//시작
			strTmp.Format("%s/%d/%s/%d/1/%d", CData.InputDateTime((long)m_pPacket->getSimTime()).Left(12), PlatID, strtmp, DELETE_UNIT, cId);
			WriteXml(strTmp);
			CloseXmL();		//종료

			if(strParsing)
			{
				if(pCHToKNCCSDlg)
					pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParsing, strParsing.GetLength());
			}
		}

		p0999 = Parser0999(PlatID, (LPSTR)(LPCSTR)strtmp);
		if(p0999)
			pCHToKNCCSDlg->m_pQueue->Push232(p0999, strParser.GetLength());
		// 여기까지 정보 페킷

		return TRUE;
	}

	char ds[16];
	memset(ds, 0, 16);
	char* p1001 = NULL;

	pCHToKNCCSDlg->GetParserTool()->Get2525NameArr(ds, cId, PlatCate, PlatSubtype);

	if(PlatCate == CItemConst::SUBMARINE)
	{
		battery = (int)m_pPacket->getValueAsDouble(COrder::BAT_CHRG_RATE);	// 31
		p1001 = Parser1001(PlatID, cId, PlatCate, PlatClass, PlatType, PlatSubtype, speed, course, lon, lat, Attitude, Pow, Mopp, Elevation, battery, ds, strtmp.GetLength(), (LPSTR)(LPCSTR)strtmp);
		strLog.Format("%d,%d,%d,%d,%d,%d,%f,%f,%f,%f,%d,%d,%d,%f,%d,%s,%d,%s\n",PlatID, cId, PlatCate, PlatClass, PlatType, PlatSubtype, speed, course, lon, lat, Attitude, Pow, Mopp, Elevation, battery, ds, strtmp.GetLength(), strtmp);
	}
	else if(PlatCate == CItemConst::SHIP || PlatCate == CItemConst::AIRCRAFT)
	{
		oil = (int)m_pPacket->getValueAsDouble(COrder::FUEL_QNTY_RATE);		//초기 유류 잔량 30
		p1001 = Parser1001(PlatID, cId, PlatCate, PlatClass, PlatType, PlatSubtype, speed, course, lon, lat, Attitude, Pow, Mopp, Elevation, oil, ds, strtmp.GetLength(), (LPSTR)(LPCSTR)strtmp);
		strLog.Format("%d,%d,%d,%d,%d,%d,%f,%f,%f,%f,%d,%d,%d,%f,%d,%s,%d,%s\n",PlatID, cId, PlatCate, PlatClass, PlatType, PlatSubtype, speed, course, lon, lat, Attitude, Pow, Mopp, Elevation, oil, ds, strtmp.GetLength(), strtmp);
	}

	if(p1001)
	{
		if(pCHToKNCCSDlg)
			pCHToKNCCSDlg->m_pQueue->Push232(p1001, strParser.GetLength());

		if(PlatCate == CItemConst::SUBMARINE)
			strParser.Format("%s/%d/1/4/%d//", M_CHCSS022, PlatID, battery);
		else if(PlatCate == CItemConst::SHIP)
			strParser.Format("%s/%d/1/1/%d//", M_CHCSS022, PlatID, oil);
		else
			strParser.Format("%s/%d/1/3/%d//", M_CHCSS022, PlatID, oil);
		if(pCHToKNCCSDlg)
			pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParser, strParser.GetLength());

		return TRUE;
	}

	return FALSE;
}

// 현재 기동 GT 패킷 양 에 대한 개수를 얻는다...
UINT CKNCCSMoveParser::GetInitCount(void)
{
	return m_nInitCount;
}
// 초기화 GT 카운트 값 초기화
void CKNCCSMoveParser::SetInitCount(void)
{
	m_nInitCount = 0;

	G100 = 0;	//기동플랫폼초기화
	G110 = 0;	//귀환또는기동
	C3114 = 0;		//입항 완료 보고서
	C3115 = 0;		//착륙(복귀)완료 보고서
}

//입항 완료 보고서
BOOL	CKNCCSMoveParser::Processing_3114()
{
	CString strTmp;
	char* p0999 = NULL;
	CString strtmp;
	UINT PlatID;

	PlatID = m_pPacket->getValueAsInt(COrder::PLAT_ID);			// 5
	strtmp.Format("%s",m_pPacket->getValueAsStr(COrder::PAT_NAME));	//	15
	strtmp.Replace("/", "\\/");

	strLog.Format("%d, %s\n", PlatID, strtmp);

	CDataBase CData;

	InitXml(M_CHA35392);		//시작
	strTmp.Format("%s/%d/%s/%d/1/%d", CData.InputDateTime((long)m_pPacket->getSimTime()).Left(12), PlatID, strtmp, DELETE_UNIT, m_pPacket->getSide());
	WriteXml(strTmp);
	CloseXmL();		//종료

	if(strParsing)
	{
		if(pCHToKNCCSDlg)
			pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParsing, strParsing.GetLength());
	}

	p0999 = Parser0999(PlatID, (LPSTR)(LPCSTR)strtmp);
	if(p0999)
		pCHToKNCCSDlg->m_pQueue->Push232(p0999, strParser.GetLength());

	return TRUE;

	// 여기까지 정보 페킷
}		

//착륙(복귀)완료 보고서
BOOL	CKNCCSMoveParser::Processing_3115()
{
	CString strTmp;
	char* p0999 = NULL;
	CString strtmp;
	UINT PlatID;

	PlatID = m_pPacket->getValueAsInt(COrder::PLAT_ID);			// 5
	strtmp.Format("%s",m_pPacket->getValueAsStr(COrder::PAT_NAME));	//	15

	strLog.Format("%d, %s\n", PlatID, strtmp);

	p0999 = Parser0999(PlatID, (LPSTR)(LPCSTR)strtmp);
	if(p0999)
		pCHToKNCCSDlg->m_pQueue->Push232(p0999, strParser.GetLength());

	return TRUE;
}		

void CKNCCSMoveParser::WriteErr_Log(CString Msg)
{
	//에러 로그를 남기기 시작.
	FILE* file = fopen(DEV_ERRLOG,"at+");

	char pData[10000];
	memset(pData,0,sizeof(pData));
	m_pPacket->buildPacket(pData);

	fprintf(file,"%s",pData);

	fprintf(file,"\r\n%s\r\n",((LPSTR)(LPCTSTR)Msg));

	fflush(file);
	fclose(file);
}