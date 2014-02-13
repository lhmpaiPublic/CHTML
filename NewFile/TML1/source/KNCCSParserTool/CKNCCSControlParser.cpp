#include "stdafx.h"
#include ".\..\CHWarGamePacket\Packet.h"
#include ".\cknccscontrolparser.h"
#include ".\..\KNCCSParserTool\knccsparsertool.h"
#include ".\..\CHToKNCCS\CHToKNCCSDlg.h"
#include ".\..\CHToKNCCS\ch232data.h"

CKNCCSControlParser::CKNCCSControlParser(void)
{
	pCHToKNCCSDlg = NULL;
	SetInitCount();
}

CKNCCSControlParser::~CKNCCSControlParser(void)
{
}

void CKNCCSControlParser::SetWsIdNSide(CString strId, UINT pSide,UINT nGameType)
{
	m_strWSId = strId;
	m_nSide = pSide;
	m_uGameType = nGameType;
}

BOOL CKNCCSControlParser::SetParsingData(CPacket *pPacket)
{
	m_pPacket = pPacket;
	return Processing();
}

BOOL CKNCCSControlParser::Processing()
{
	CString strRpt;
	//  적군 아군 통제관에 따라 파싱을 다르게 해야 한다...(5월 3일 )
	UINT OrderCode = m_pPacket->getOrderCode();	// Order Type ==> (Idx =2)
	CString strWSId;

	strWSId.Format("%s",m_pPacket->getValueAsStr(COrder::CMD_WS_ID));

	UINT	nSide = m_pPacket->getSide();

	switch(OrderCode)
	{
	case COrder::GT_CMDCTL_MOVE:
		if(Processing_G514())			//통제기동
		{
			G514++;
			return TRUE;
		}
		break;
	case COrder::GT_CMDCTL_SUPPLY:
		if(Processing_G515())			//통제보급
		{
			G515++;
			return TRUE;
		}
		break;
	case COrder::GT_CMDCTL_RECOVERY:
		if(Processing_G522())			//재생성 .11.5
		{
			G522++;
			return TRUE;
		}
		break;
	case COrder::GT_CMDCTL_DELPLAT:	
		if(Processing_G521())			// 객체삭제
		{
			G521++;
			return TRUE;
		}
		break;
	case COrder::GT_CMDCTL_ENV_INIT:
		if(Processing_G516())			//전장환경 초기화
		{
			G516++;
			return TRUE;
		}
		break;
	case COrder::GT_CMDCTL_ENV_EDIT:
		if(Processing_G517())			//전장환경 편집 
		{
			G517++;
			return TRUE;
		}
		break;
	case COrder::GT_CMDCTL_OBSTACLE_INIT:
		if(Processing_G518())			//장애물 초기화
		{
			G518++;
			return TRUE;
		}
		break;
	case COrder::GT_CMDCTL_OBSTACLE_EDIT:
		if(Processing_G519())			//장애물 편집
		{
			G519++;
			return TRUE;
		}
		break;
	case COrder::GT_CMDCTL_AREA_INIT:
		if(Processing_G520())			//전장환경 구역 좌표 초기화
		{
			G520++;
			return TRUE;
		}
		break;
	case COrder::GT_CMDCTL_DAMAGE:
		if(Processing_G529())			// 통제 손상 및 복구 명령	.4.7
		{
			G529++;
			return TRUE;
		}
		break;
	default:
		break;
	}
	return FALSE;
}

// 매직 기동
BOOL CKNCCSControlParser::Processing_G514()
{
	UINT PlatID,Parent;
	double lon,lat;

	Parent = 0;

	PlatID = m_pPacket->getValueAsInt(COrder::PLAT_ID);
	lon = m_pPacket->getValueAsDouble(COrder::LONGITUDE);
	lat = m_pPacket->getValueAsDouble(COrder::LATITUDE);

	double Elv = m_pPacket->getValueAsDouble(COrder::ALTITUDE);			// 고도(74)
	return FALSE;
}

//통제 보급
BOOL CKNCCSControlParser::Processing_G515()
{
	UINT Plat_ID,Pat_Type;
	Plat_ID = m_pPacket->getValueAsInt(COrder::PLAT_ID);		// 공급 플랫폼 아이디(5)
	int nOrdNum = 701;

	UINT nSize;
	vector<vector<string>*> *pVector;

	Pat_Type = m_pPacket->getValueAsInt(COrder::MUNITION_TYPE);//물품 종류
	if(Pat_Type == 0)
	{
		WriteErr_Log("통제보급 GT 에러 용도 없음..");
		return FALSE;
	}

	if(Pat_Type != CItemConst::MUNI_LAUNCHER)
	{
		for(int i = 0; i < 19 ; ++i)
		{
			if(m_pPacket->exist((COrder::TItemCode)(nOrdNum + i)) == false)
				continue;

			pVector = m_pPacket->getValueAsGroup((COrder::TItemCode)(nOrdNum + i));

			if(pVector == NULL)
				continue;

			nSize = (UINT)pVector->size();

			for(UINT j = 0; j < nSize; ++j)
			{
				char* pstr = (char *)(*(*pVector)[j])[0].c_str();		//아이디
				char* Count = (char *)(*(*pVector)[j])[1].c_str();		//수량

				TakeSupplyGoods( Plat_ID, nOrdNum+i,pstr,Count,Pat_Type);

				if(nOrdNum+i == 704 && Pat_Type == CItemConst::MUNI_SELF)
				{
				}
			}
		}
	}
	else
	{

		pVector = m_pPacket->getValueAsGroup(COrder::GRP_WEAPON);
		if(pVector == NULL)
			return FALSE;

		nSize = (UINT)pVector->size();

		for(UINT j = 0; j < nSize; ++j)
		{
			UINT pstr = ::atoi((*(*pVector)[j])[0].c_str());				//아이디
			UINT nStyle = ::atoi((*(*pVector)[j])[1].c_str());
			UINT Count = ::atoi((*(*pVector)[j])[2].c_str());				//수량
			UINT MaxCount = ::atoi((*(*pVector)[j])[4].c_str());		//최대 보유량

			if(nStyle == CItemConst::DP_SENSOR)
			{
			}
			if(nStyle == CItemConst::DP_WEAPON)
			{
			}
		}
	}
	return FALSE;
}

//통제 재생성
BOOL CKNCCSControlParser::Processing_G522()
{
	CString PlatCode, strtmp;
	UINT PlatID,PlatCate,PlatClass,PlatType,PlatSubtype,Attitude,Pow;
	double lon,lat,Elevation,course, speed;
	int	Mopp,battery,oil;

	PlatID = m_pPacket->getValueAsInt(COrder::PLAT_ID);			// 5
	PlatClass = m_pPacket->getValueAsInt(COrder::PLAT_CLASS);	// 106
	PlatCate = m_pPacket->getValueAsInt(COrder::PLAT_TYPE);		// 2
	PlatType = m_pPacket->getValueAsInt(COrder::PLAT_CATE);		// 3
	PlatSubtype = m_pPacket->getValueAsInt(COrder::PLAT_STYL);	// 4
	Attitude = 0; // 태세값...// Op_Attitude 7
	lon = m_pPacket->getValueAsDouble(COrder::LONGITUDE);		// 14
	lat = m_pPacket->getValueAsDouble(COrder::LATITUDE);		// 74
	course = 0.; 		// 11
	speed = 0.; 			// 9
	Elevation = 0.; 	// 12
	Mopp = 0; 		//Mopp 단계 67
	Pow = 0; 	// 8
	strtmp.Format("%s",m_pPacket->getValueAsStr(COrder::PAT_NAME));	//	15

	CItemConst::TSide cId = m_pPacket->getSide();

	if(pCHToKNCCSDlg == NULL) return FALSE;

	char ds[16];
	memset(ds, 0, 16);
	char* p1001 = NULL;

	strtmp.Replace("/", "\\/");

	pCHToKNCCSDlg->GetParserTool()->Get2525NameArr(ds, cId, PlatCate, PlatSubtype);
	if(PlatCate == CItemConst::SUBMARINE)
	{
		battery = 0; 	// 31
		p1001 = Parser1001(PlatID, cId, PlatCate, PlatClass, PlatType, PlatSubtype, speed, course, lon, lat, Attitude, Pow, Mopp, Elevation, battery, ds, strtmp.GetLength(), (LPSTR)(LPCSTR)strtmp);
		strLog.Format("%d,%d,%d,%d,%d,%d,%f,%f,%f,%f,%d,%d,%d,%f,%d,%s,%d,%s\n",PlatID, cId, PlatCate, PlatClass, PlatType, PlatSubtype, speed, course, lon, lat, Attitude, Pow, Mopp, Elevation, battery, ds, strtmp.GetLength(), strtmp);
	}
	else if(PlatCate == CItemConst::SHIP || PlatCate == CItemConst::AIRCRAFT)
	{
		oil = 0;		//초기 유류 잔량 30
		p1001 = Parser1001(PlatID, cId, PlatCate, PlatClass, PlatType, PlatSubtype, speed, course, lon, lat, Attitude, Pow, Mopp, Elevation, oil, ds, strtmp.GetLength(), (LPSTR)(LPCSTR)strtmp);
		strLog.Format("%d,%d,%d,%d,%d,%d,%f,%f,%f,%f,%d,%d,%d,%f,%d,%s,%d,%s\n",PlatID, cId, PlatCate, PlatClass, PlatType, PlatSubtype, speed, course, lon, lat, Attitude, Pow, Mopp, Elevation, oil, ds, strtmp.GetLength(), strtmp);
	}
	if(p1001)
	{
		if(pCHToKNCCSDlg)
			pCHToKNCCSDlg->m_pQueue->Push232(p1001, strParser.GetLength());
		return TRUE;
	}
	return FALSE;
}

// 전장환경 초기화
BOOL CKNCCSControlParser::Processing_G516()
{
	if(pCHToKNCCSDlg)
	{
		BOOL bInsert = FALSE;
		std::map <int, stEnvironList*>::iterator iTmpIndex;
		stEnvironList *stEnviron;

		CString tmpName = m_pPacket->getValueAsStr(COrder::PAT_NAME);						//전장환경명
		tmpName.Replace("/", "\\/");
		int		itmpEnv_Type = 0;

		for(iTmpIndex = pCHToKNCCSDlg->m_EnvironList.begin(); iTmpIndex != pCHToKNCCSDlg->m_EnvironList.end(); iTmpIndex++)
		{
			stEnvironList* object = iTmpIndex->second;
			if(tmpName.Compare(object->Name) == 0)
			{
				stEnviron = iTmpIndex->second;
				break;
			}
		}
		if(iTmpIndex == pCHToKNCCSDlg->m_EnvironList.end())
		{
			stEnviron = new stEnvironList;
			bInsert = TRUE;
		}

		itmpEnv_Type = m_pPacket->getValueAsInt(COrder::EQUIP_STYL);						// 전장환경 타입(1:해상, 2:공중, 3:육상)
		if(itmpEnv_Type == 1)
		{
			stEnviron->Wave = m_pPacket->getValueAsDouble(COrder::ENV_WAVE);					//파고
			stEnviron->Ebbtide=m_pPacket->getValueAsStr(COrder::TIME_LIMIT);					//간조시간
			stEnviron->Tide =m_pPacket->getValueAsStr(COrder::PROC_TIME);						//만조시간
			stEnviron->EbbtideHigh = m_pPacket->getValueAsDouble(COrder::ENV_EBBTIDEHIGH);	//간조 높이
			stEnviron->TideHigh =  m_pPacket->getValueAsDouble(COrder::ENV_TIDEHIGH);			//만조 높이

			stEnviron->Ebbtide_Sec=m_pPacket->getValueAsStr(COrder::NUMERIC);					//간조시간		
			stEnviron->Tide_Sec=m_pPacket->getValueAsStr(COrder::STOCK);						//만조시간		
			stEnviron->EbbtideHigh_Sec=m_pPacket->getValueAsDouble(COrder::CURRENT_SUPPLY);	//간조 높이
			stEnviron->TideHigh_Sec=m_pPacket->getValueAsDouble(COrder::ENV_TIDEHIGH);		//만조 높이				
		}
		else if(itmpEnv_Type == 2)
		{
			stEnviron->Sunrise =m_pPacket->getValueAsStr(COrder::TIME_LIMIT);					//일출시간
			stEnviron->Sunset=m_pPacket->getValueAsStr(COrder::PROC_TIME);					//일몰시간
			stEnviron->Fog = m_pPacket->getValueAsInt(COrder::ENV_FOG);						//안개
			stEnviron->Rain = m_pPacket->getValueAsInt(COrder::ENV_RAIN);						//강우
			stEnviron->Snow = m_pPacket->getValueAsInt(COrder::ENV_SNOW);						//강설
			stEnviron->Wind_direct = m_pPacket->getValueAsInt(COrder::ENV_WINDDIRECT);		//풍향
			stEnviron->Wind_speed = m_pPacket->getValueAsInt(COrder::ENV_WINDSPEED);			//풍속
			stEnviron->Clould_amount = m_pPacket->getValueAsInt(COrder::ENV_CLOULDAMOUNT);	//운량
			stEnviron->Clould_high = m_pPacket->getValueAsInt(COrder::ENV_CLOULDHIGH);		//운고
			stEnviron->airtemp = m_pPacket->getValueAsInt(COrder::OUT_PORT);					//기온
			stEnviron->airpres = m_pPacket->getValueAsInt(COrder::COUNTRY);					//기압
			stEnviron->humidity = m_pPacket->getValueAsInt(COrder::IN_PORT);					//습도
		}
		else if(itmpEnv_Type == 4)
		{
			vector<vector<string>*> *pVectors;			// 좌표 얻기 위한 변수
			pVectors = m_pPacket->getValueAsGroup(COrder::GRP_COORD);
			if(pVectors)
			{
				int nSize = (int)pVectors->size();// 벡터 개수얻기
				double lon, lat;
				stEnviron->Point = "";

				for(int i = 0; i < nSize; ++i)// 경위도 좌표 개수만큼 돌린다...
				{
					lon = ::atof((*(*pVectors)[i])[0].c_str());			// 경도 좌표 얻기
					lat = ::atof((*(*pVectors)[i])[1].c_str());			// 위도 좌표 얻기
					if(lat > 0)	stEnviron->Point.AppendFormat("%sN", CalcDegree(lat, 1));
					else		stEnviron->Point.AppendFormat("%sS", CalcDegree(lat, 1));
					if(i == nSize-1)
					{
						if(lon > 0)	stEnviron->Point.AppendFormat("%sE", CalcDegree(lon, 2));
						else		stEnviron->Point.AppendFormat("%sW", CalcDegree(lon, 2));
					}
					else
					{
						if(lon > 0)	stEnviron->Point.AppendFormat("%sE^", CalcDegree(lon, 2));
						else		stEnviron->Point.AppendFormat("%sW^", CalcDegree(lon, 2));
					}
				}
			}
		}
		else
			return FALSE;

		stEnviron->Name = m_pPacket->getValueAsStr(COrder::PAT_NAME);					//전장환경명
		stEnviron->Name.Replace("/", "\\/");
		stEnviron->Area = m_pPacket->getValueAsInt(COrder::PAT_ID);						// 전장환경 구역
		stEnviron->Env_Type =m_pPacket->getValueAsInt(COrder::EQUIP_STYL);				// 전장환경 타입(1:해상, 2:공중, 3:육상)
		if(stEnviron->Env_Type != 3) stEnviron->Env_Type = 1;

		if(bInsert)
		{
			pCHToKNCCSDlg->m_EnvironList[pCHToKNCCSDlg->m_iEnvironCount++] = stEnviron;
			if(itmpEnv_Type == 4) bInsert = FALSE;
		}
		if(bInsert == FALSE && itmpEnv_Type == 4)
		{
			stEnvironList *p = stEnviron;

			if(stEnviron->Point.GetLength() < 1) stEnviron->Point.Format(" ");				//전장환경구역좌표(그룹)
			if(stEnviron->Ebbtide.GetLength() < 1) stEnviron->Ebbtide.Format(" ");			//간조시간
			if(stEnviron->Tide.GetLength() < 1) stEnviron->Tide.Format(" ");				//만조시간
			if(stEnviron->Ebbtide_Sec.GetLength() < 1) stEnviron->Ebbtide_Sec.Format(" ");	//간조시간		
			if(stEnviron->Tide_Sec.GetLength() < 1) stEnviron->Tide_Sec.Format(" ");		//만조시간		
			if(stEnviron->Sunrise.GetLength() < 1) stEnviron->Sunrise.Format(" ");			//일출시간
			if(stEnviron->Sunset.GetLength() < 1) stEnviron->Sunset.Format(" ");			//일몰시간

			strParser.Format("%s/%d/%d/%s/%s/%.2f/%s/%s/%s/%s/%.2f/%.2f/%.2f/%.2f/%s/%s/%d/%d/%d/%d/%d/%d/%d/%d/%d/%d//", 
				M_CHA02516,p->Area,p->Env_Type,p->Name,p->Point,p->Wave,p->Ebbtide,p->Ebbtide_Sec,p->Tide,p->Tide_Sec,p->EbbtideHigh,p->EbbtideHigh_Sec,p->TideHigh,p->TideHigh_Sec,p->Sunrise,p->Sunset,p->Fog,p->Rain,p->Snow,p->Wind_direct,p->Wind_speed,p->Clould_amount,p->Clould_high,p->airtemp,p->airpres,p->humidity);
			pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParser, strParser.GetLength());
			return TRUE;
		}
	}
	return FALSE;
}

// 전장환경 편집
BOOL CKNCCSControlParser::Processing_G517()
{
	return Processing_G516();
}

//기동 객체 삭제 .10.15
BOOL CKNCCSControlParser::Processing_G521()
{
	UINT Plat_ID;
	CString strName;
	CString strTmp;

	Plat_ID = m_pPacket->getValueAsInt(COrder::PLAT_ID);
	strName = m_pPacket->getValueAsStr(COrder::PAT_NAME);
	strName.Replace("/", "\\/");

	char* p0999 = NULL;
	p0999 = Parser0999(Plat_ID, (LPSTR)(LPCSTR)strName);
	strLog.Format("%d,%s\n",Plat_ID, strName);

	if(p0999 && pCHToKNCCSDlg)
	{
		CDataBase CData;

		InitXml(M_CHA35392);		//시작
		strTmp.Format("%s/%d/%s/%d/1/%d", CData.InputDateTime((long)m_pPacket->getSimTime()).Left(12), Plat_ID, strName, DELETE_UNIT, m_pPacket->getSide());
		WriteXml(strTmp);
		CloseXmL();		//종료

		if(strParsing)
		{
			if(pCHToKNCCSDlg)
				pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParsing, strParsing.GetLength());
		}

		p0999 = Parser0999(Plat_ID, (LPSTR)(LPCSTR)strName);
		pCHToKNCCSDlg->m_pQueue->Push232(p0999, strParser.GetLength());
		return TRUE;
		// 여기까지 정보 페킷
	}

	return FALSE;
}

BOOL CKNCCSControlParser::Processing_G518()			//장애물 초기화
{
	UINT nID;
	int	Env_Type;
	int	Obstalctype;
	CPoint pt;				// 좌표를 얻은 후에 넣을 변수 선언
	double lon,lat;
	CString name;

	nID = m_pPacket->getValueAsInt(COrder::PAT_ID);	
	Env_Type = m_pPacket->getValueAsInt(COrder::EQUIP_STYL);	
	Obstalctype = m_pPacket->getValueAsInt(COrder::ENV_STYL);	
	name = m_pPacket->getValueAsStr(COrder::PAT_NAME);
	name.Replace("/", "\\/");

	strParser.Format("%s/%d/%s/%d/",M_CHA02518,nID,name,Obstalctype);

	vector<vector<string>*> *pVectors;			// 좌표 얻기 위한 변수
	pVectors = m_pPacket->getValueAsGroup(COrder::GRP_COORD);
	if(pVectors)
	{
		int nSize = (int)pVectors->size();// 벡터 개수얻기

		for(int i = 0; i < nSize; ++i)// 경위도 좌표 개수만큼 돌린다...
		{
			lon = ::atof((*(*pVectors)[i])[0].c_str());			// 경도 좌표 얻기
			lat = ::atof((*(*pVectors)[i])[1].c_str());			// 위도 좌표 얻기
			if(lat > 0)	strParser.AppendFormat("%sN", CalcDegree(lat, 1));
			else		strParser.AppendFormat("%sS", CalcDegree(lat, 1));
			if(i == nSize-1)
			{
				if(lon > 0)	strParser.AppendFormat("%sE", CalcDegree(lon, 2));
				else		strParser.AppendFormat("%sW", CalcDegree(lon, 2));
			}
			else
			{
				if(lon > 0)	strParser.AppendFormat("%sE^", CalcDegree(lon, 2));
				else		strParser.AppendFormat("%sW^", CalcDegree(lon, 2));
			}
		}
		strParser.Append("//");
		if(pCHToKNCCSDlg)
			pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParser, strParser.GetLength());
		return TRUE;
	}
	return FALSE;
}


BOOL CKNCCSControlParser::Processing_G519()		//장애물 편집
{
	UINT nID;
	int	Env_Type;
	int	Obstalctype;
	CPoint pt;				// 좌표를 얻은 후에 넣을 변수 선언
	CString name;

	nID = m_pPacket->getValueAsInt(COrder::PAT_ID);	
	Env_Type = m_pPacket->getValueAsInt(COrder::EQUIP_STYL);	
	Obstalctype = m_pPacket->getValueAsInt(COrder::ENV_STYL);	
	name = m_pPacket->getValueAsStr(COrder::PAT_NAME);
	name.Replace("/", "\\/");

	if(m_pPacket->getValueAsInt(COrder::OPER_MODE) == CItemConst::ET_DELETE)
	{
		strParser.Format("%s/%d/%s/9//",M_CHA12518,nID,name);
		if(pCHToKNCCSDlg)
		{
			pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParser, strParser.GetLength());
			return TRUE;
		}
		return FALSE;
	}

	return Processing_G518();
}

BOOL CKNCCSControlParser::Processing_G520()		//구역좌표
{
	return Processing_G516();
}

BOOL	CKNCCSControlParser::Processing_G529()
{
	UINT Plat_ID;

	Plat_ID = m_pPacket->getValueAsInt(COrder::PLAT_ID);

	if(m_pPacket->exist(COrder::PLAT_PWR))
	{
	}

	if(m_pPacket->exist(COrder::SPEED))
	{
		double maxSpeed =  m_pPacket->getValueAsDouble(COrder::SPEED);
	}

	vector<vector<string>* > *pVector = m_pPacket->getValueAsGroup(COrder::GRP_DAMAGERATE);
	///////////////////////////   위의 벡터를 아래와 같이  바꾼다.. 년 8월 23일
	if(pVector)
	{
		UINT nSize = (UINT) pVector->size();

		for(UINT j = 0; j < nSize; ++j)
		{
			int PlatPower = ::atoi((*(*pVector)[j])[2].c_str());			//운용능력
			int nStyle = ::atoi((*(*pVector)[j])[1].c_str());				//유형
			int DamagePart = ::atoi((*(*pVector)[j])[0].c_str());		//id

			if(nStyle == CItemConst::DP_SENSOR)
			{
			}
			if(nStyle == CItemConst::DP_WEAPON)
			{
			}
		}
	}
	return FALSE;
}

// 수급 플랫폼의 물품 보급 수량 체크 
void CKNCCSControlParser::TakeSupplyGoods(UINT ID, UINT GRP, char* pstr, char *now,UINT Pat_Type)
{
}
void CKNCCSControlParser::WriteErr_Log(CString Msg)
{
	//에러 로그를 남기기 시작.
	FILE* file = fopen(DEV_ERRLOG,"at+");

	char pData[10000];
	memset(pData,0,sizeof(pData));
	m_pPacket->buildPacket(pData);

	fprintf(file,"%s",pData);

	fprintf(file,"\r\n%s\r\n",((LPSTR)(LPCTSTR)Msg));
	fclose(file);
}
// 카운트 초기화함수
void CKNCCSControlParser::SetInitCount(void)
{
	G514 = 0;
	G515 = 0;
	G516 = 0;
	G517 = 0;
	G518 = 0;
	G519 = 0;
	G520 = 0;
	G521 = 0;
	G522 = 0;
	G529 = 0;
}
