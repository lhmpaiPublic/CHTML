#include "stdafx.h"
#include <algorithm>
#include ".\..\CHWarGamePacket\Packet.h"
#include "CKNCCSCombatParser.h"
#include ".\cknccscombatparser.h"
#include ".\..\CHWarDBManager\CDataBaseManager.h"
#include ".\..\KNCCSParserTool\knccsparsertool.h"
#include ".\..\CHToKNCCS\CHToKNCCSDlg.h"
#include ".\..\CHToKNCCS\ch232data.h"

CKNCCSCombatParser::CKNCCSCombatParser(void)
: m_nInitCount(0)
{
	m_uGameType = 0;
	pCHToKNCCSDlg = NULL;
	SetInitCount();
}

CKNCCSCombatParser::~CKNCCSCombatParser(void)
{
}

void CKNCCSCombatParser::SetWsIdNSide(CString strId, UINT pSide,UINT nGameType)
{
	m_strWSId = strId;
	m_nSide = pSide;
	m_uGameType = nGameType;
}

BOOL CKNCCSCombatParser::SetParsingData(CPacket *pPacket)
{
	m_pPacket = pPacket;
	return Processing();
}

BOOL CKNCCSCombatParser::Processing()
{
	CString strRpt;
	//  적군 아군 통제관에 따라 파싱을 다르게 해야 한다...(5월 3일 )
	UINT OrderCode = m_pPacket->getOrderCode();	// Order Type ==> (Idx =2)

	CString strWSId;

	strWSId.Format("%s",m_pPacket->getValueAsStr(COrder::CMD_WS_ID));

	UINT	nSide = m_pPacket->getSide();

	switch(OrderCode)
	{
	case COrder::GT_FIRE_WEAPON:			//무장발사(군수 때문에 추가)
		if(nSide == m_nSide || m_nSide == CItemConst::GREEN)
		{
			if(Processing_G310(nSide))
			{
				G310++;
				return TRUE;
			}
		}
		break;
	case COrder::GT_WEAPON_RECHARGE:	// 재장전(군수 때문에 추가)				// 6월16일 이보영 추가
		if(nSide == m_nSide || m_nSide == CItemConst::GREEN)		
		{
			if(Processing_G315())
			{
				G315++;
				return TRUE;
			}
		}
		break;
	case COrder::GT_DART_CREATE:			// 기동무장 생성		// 5월20일
		if(Processing_G321())
		{
			G321++;
			return TRUE;
		}
		break;
	case COrder::GT_DART_MOVE:				// 기동무장 기동		// 5월20일
		if(Processing_G322())
		{
			G322++;
			return TRUE;
		}
		break;
	case COrder::GT_DART_REMOVE:			// 기동무장 삭제		// 5월20일
		if(Processing_G323())
		{
			G323++;
			return TRUE;
		}
		break;
	default:
		if(OrderCode == COrder::HOT_DAMAGE)
		{
			if(Processing_5392())			//손상평가 보고서
			{
				C5392++;
				return TRUE;
			}
		}
		break;
	}
	return FALSE;
}

// 함포발사시작/ 중지
BOOL CKNCCSCombatParser::Processing_G310(UINT nSide)
{
	UINT ID, Weapon_ID, NUM, Category;
	CString cSECOND_NAME;

	////////////////////////////////////////////////////////  공통 입력 항목 시작 ///////////////////////////////////
	ID				= m_pPacket->getValueAsInt(COrder::PLAT_ID);					// 플랫폼 고유 아이디(5)
	Category		= m_pPacket->getValueAsInt(COrder::WEAPON_CATE);		//무장 분류 번호(46)
	NUM			= m_pPacket->getValueAsInt(COrder::STOCK);					// 보유 탄수(63)
	cSECOND_NAME = m_pPacket->getValueAsStr(COrder::SECOND_NAME);		//Other 명칭(#2)  - 무장명
	Weapon_ID = 0;
	//////////////////////////////////////////////////////// 공통 입력 항목 끝///////////////////////////////////

	cSECOND_NAME.Replace("/", "\\/");

	if(nSide == m_nSide || m_nSide == CItemConst::GREEN)		
	{
		switch(Category)
		{
		case CItemConst::DEPTHCHARGE :			// 폭뢰 투하대
			Weapon_ID = COrder::TItemCode::GRP_DEPTHCHARGE;
			break;
		case CItemConst::MISSILELAUNCHER :		// 미사일 발사대 
			Weapon_ID = COrder::TItemCode::GRP_MISSILE;
			break;
		case CItemConst::TORPEDOLAUNCHER:		// 어뢰 발사대
			Weapon_ID = COrder::TItemCode::GRP_TORPEDO;
			break;
		case CItemConst::ROCKET:				// 로켓 발사대
			Weapon_ID = COrder::TItemCode::GRP_ROCKET;
			break;
		case CItemConst::BOMB:					// 폭탄 발사대
			Weapon_ID = COrder::TItemCode::GRP_BOMB;
			break;
		case CItemConst::MINELAUNCHER:			// 기뢰발사대
			Weapon_ID = COrder::TItemCode::GRP_MINE;
			break;
		case CItemConst::DECOY:
			Weapon_ID = COrder::TItemCode::GRP_DECOY;
			break;
		}
		if(Weapon_ID)
		{
			strParser.Format("%s/%d/1/%d/%s/%d//", M_CHCSS012, ID, Weapon_ID - COrder::TItemCode::GRP_AMMUNITION, cSECOND_NAME, NUM);
			if(pCHToKNCCSDlg)
				pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParser, strParser.GetLength());

			return TRUE;
		}
	}
	return FALSE;
}


// 재장전
BOOL CKNCCSCombatParser::Processing_G315()
{
	BOOL bReturn = FALSE;
	UINT PLATID, Weapon_ID,TotalStock;

	PLATID			= m_pPacket->getValueAsInt(COrder::PLAT_ID);				// 무장 구분 번호(46)
	Weapon_ID		= m_pPacket->getValueAsInt(COrder::WEAPON_ID);		// 무장 고유 번호(48)
	TotalStock		= m_pPacket->getValueAsInt(COrder::STOCK) ;
	
	vector<vector<string>* > *pVector;

	//현재 탄약 보유량 다시 설정
	pVector = m_pPacket->getValueAsGroup(COrder::GRP_AMMUNITION);
	if(pVector)		//탄약 그룹코드
	{
		int	nSize = (int)pVector->size();

		int AmmuCnt;
		CString AmmuId;

		strParser.Format("%s/%d/%d/0/", M_CHCSS012, PLATID, nSize);
		for(int j = 0; j < nSize; ++j)
		{
			AmmuId.Format("%s",(*(*pVector)[0])[0].c_str());			//아이디
			AmmuCnt = ::atoi((*(*pVector)[0])[1].c_str());				//수량

			strParser.AppendFormat("%s/%d/", AmmuId, AmmuCnt);
		}
		strParser.Append("/");

		if(pCHToKNCCSDlg)
		{
			pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParser, strParser.GetLength());
			bReturn = TRUE;
		}
	}
	
	//CIWS 보유량 다시 설정
	pVector = m_pPacket->getValueAsGroup(COrder::GRP_CIWS);
	if(pVector)
	{
		int	nSize = (int)pVector->size();

		int AmmuCnt;
		CString AmmuId;

		strParser.Format("%s/%d/%d/18/", M_CHCSS012, PLATID, nSize);
		for(int j = 0; j < nSize; ++j)
		{
			AmmuId.Format("%s",(*(*pVector)[0])[0].c_str());			//아이디
			AmmuCnt = ::atoi((*(*pVector)[0])[1].c_str());				//수량

			strParser.Format("%s/%d/", AmmuId, AmmuCnt);
		}
		strParser.Append("/");

		if(pCHToKNCCSDlg)
		{
			pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParser, strParser.GetLength());
			bReturn = TRUE;
		}
	}
	return bReturn;
}

//미사일 또는 어뢰객체 생성
BOOL CKNCCSCombatParser::Processing_G321()
{
	CString PlatCode, strtmp;
	UINT PlatID,PlatCate,PlatClass,PlatType,PlatSubtype,Attitude,Pow;
	double lon,lat,Elevation,course, speed;
	int	Mopp,battery;

	PlatID = m_pPacket->getValueAsInt(COrder::WEAPON_ID);			// 48
	PlatCate = m_pPacket->getValueAsInt(COrder::WEAPON_CATE);		// 46
	PlatType = m_pPacket->getValueAsInt(COrder::WEAPON_STYL);		// 47
	PlatSubtype = 0; 	// 107
	lon = m_pPacket->getValueAsDouble(COrder::LONGITUDE);		// 14
	lat = m_pPacket->getValueAsDouble(COrder::LATITUDE);		// 74
	speed = m_pPacket->getValueAsDouble(COrder::SPEED);			// 9
	Elevation = m_pPacket->getValueAsDouble(COrder::ALTITUDE);	// 12
	course = m_pPacket->getValueAsDouble(COrder::COURSE);		// 11
	strtmp.Format("%s",m_pPacket->getValueAsStr(COrder::SECOND_NAME));	//	90

	PlatClass = 0; 	// 106
	Attitude = 0; // 태세값...// Op_Attitude 7
	Mopp = 0; 		//Mopp 단계 67
	Pow = 0; 	// 8

	CItemConst::TSide cId = m_pPacket->getSide();

	if(pCHToKNCCSDlg == NULL) return FALSE;

	char ds[16];
	memset(ds, 0, 16);
	char* p1001 = NULL;

	strtmp.Replace("/", "\\/");

	pCHToKNCCSDlg->GetParserTool()->Get2525NameArr(ds, cId, PlatCate, PlatSubtype);
	battery = 0; 	// 31
	p1001 = Parser1001(PlatID, cId, PlatCate, PlatClass, PlatType, PlatSubtype, speed, course, lon, lat, Attitude, Pow, Mopp, Elevation, battery, ds, strtmp.GetLength(), (LPSTR)(LPCSTR)strtmp);
	strLog.Format("%d,%d,%d,%d,%d,%d,%f,%f,%f,%f,%d,%d,%d,%f,%d,%s,%d,%s\n",PlatID, cId, PlatCate, PlatClass, PlatType, PlatSubtype, speed, course, lon, lat, Attitude, Pow, Mopp, Elevation, battery, ds, strtmp.GetLength(), strtmp);

	if(p1001)
	{
		if(pCHToKNCCSDlg)
			pCHToKNCCSDlg->m_pQueue->Push232(p1001, strParser.GetLength());
		return TRUE;
	}
	return FALSE;
}

//객체 이동
BOOL CKNCCSCombatParser::Processing_G322()
{
	CString PlatCode, strtmp;
	UINT PlatID,PlatCate,PlatClass,PlatType,PlatSubtype,Attitude,Pow;
	double lon,lat,Elevation,course, speed;
	int	Mopp,battery;

	PlatID = m_pPacket->getValueAsInt(COrder::WEAPON_ID);			// 48
	PlatCate = m_pPacket->getValueAsInt(COrder::WEAPON_CATE);		// 46
	PlatType = m_pPacket->getValueAsInt(COrder::WEAPON_STYL);		// 47
	PlatSubtype = 0; 	// 107
	lon = m_pPacket->getValueAsDouble(COrder::LONGITUDE);		// 14
	lat = m_pPacket->getValueAsDouble(COrder::LATITUDE);		// 74
	speed = m_pPacket->getValueAsDouble(COrder::SPEED);			// 9
	Elevation = m_pPacket->getValueAsDouble(COrder::ALTITUDE);	// 12
	course = m_pPacket->getValueAsDouble(COrder::COURSE);		// 11
	strtmp.Format("%s",m_pPacket->getValueAsStr(COrder::SECOND_NAME));	//	90

	PlatClass = 0; 	// 106
	Attitude = 0; // 태세값...// Op_Attitude 7
	Mopp = 0; 		//Mopp 단계 67
	Pow = 0; 	// 8

	CItemConst::TSide cId = m_pPacket->getSide();

	if(pCHToKNCCSDlg == NULL) return FALSE;

	strtmp.Replace("/", "\\/");

	char ds[16];
	memset(ds, 0, 16);
	char* p1001 = NULL;

	pCHToKNCCSDlg->GetParserTool()->Get2525NameArr(ds, cId, PlatCate, PlatSubtype);
	battery = 0; 	// 31
	p1001 = Parser1001(PlatID, cId, PlatCate, PlatClass, PlatType, PlatSubtype, speed, course, lon, lat, Attitude, Pow, Mopp, Elevation, battery, ds, strtmp.GetLength(), (LPSTR)(LPCSTR)strtmp);
	strLog.Format("%d,%d,%d,%d,%d,%d,%f,%f,%f,%f,%d,%d,%d,%f,%d,%s,%d,%s\n",PlatID, cId, PlatCate, PlatClass, PlatType, PlatSubtype, speed, course, lon, lat, Attitude, Pow, Mopp, Elevation, battery, ds, strtmp.GetLength(), strtmp);

	if(p1001)
	{
		if(pCHToKNCCSDlg)
			pCHToKNCCSDlg->m_pQueue->Push232(p1001, strParser.GetLength());
		return TRUE;
	}
	return FALSE;
}

BOOL CKNCCSCombatParser::Processing_G323()// 객체 삭제
{
	UINT Plat_ID;
	CString strName;
	CString strTmp;

	Plat_ID = m_pPacket->getValueAsInt(COrder::WEAPON_ID);
	strName = m_pPacket->getValueAsStr(COrder::SECOND_NAME);

	strName.Replace("/", "\\/");

	char* p0999 = NULL;
	p0999 = Parser0999(Plat_ID, (LPSTR)(LPCSTR)strName);
	strLog.Format("%d,%s\n",Plat_ID, strName);

	if(p0999 && pCHToKNCCSDlg)
	{
		pCHToKNCCSDlg->m_pQueue->Push232(p0999, strParser.GetLength());
		return TRUE;
		// 여기까지 정보 페킷
	}

	return FALSE;
}

//손상평가 보고서			
BOOL	CKNCCSCombatParser::Processing_5392()
{
	CString strTmp;

	if(m_pPacket->getSide() != CItemConst::RED) // 아군 세력
	{
		CTime Time(0);
		m_strTime = Time + (int)( m_pPacket->getSimTime());

		CString Title;
		Title = "손상평가 보고서";

		InitXml(M_CHA05392);		//시작

		AddReportHead();

		CString time;
		time.Format("[요약 : %s]", GetTime());

		AddReportDate(time);
		AddReportHr();
		AddReportTitle(Title);

		AddContentTitle("1.일반 정보");

		/////////////////////
		//여기서 입력한다.
		Processing_CommonInfo();
		//요약 보고서 공통 부분 끝///
		//////////////////////

		AddContentTitle("2. 긴급 정보");

		//여기서 패킷의 내용을 넣는다..
		int cnt = 0;		//	내용이 추가 될때마다 Cnt 증가.
		int	nTmpValue;

		strTmp.Format("가. 공격 플랫폼 명 : %s",FindBaseName(m_pPacket->getValueAsStr(COrder::PARAM_CODE)));		//플랫폼
		AddContent(strTmp);	

		strTmp.Format("나. 공격 무장 분류 : %s",FindBaseName(m_pPacket->getValueAsStr(COrder::WEAPON_CATE)));			//무장 분류
		AddContent(strTmp);	

		strTmp.Format("다. 공격 무장 유형 : %s",FindBaseName(m_pPacket->getValueAsStr(COrder::WEAPON_STYL)));//무장 유형
		AddContent(strTmp);	

		if(m_pPacket->exist(COrder::NUM_OF_HIT))
		{
			nTmpValue = m_pPacket->getValueAsInt(COrder::NUM_OF_HIT);

			if(nTmpValue < -9999)
			{
				strTmp = "라. 명중탄 수 : N\\/A";
			}
			else
			{
				strTmp.Format("라. 명중탄 수 : %d 발",m_pPacket->getValueAsInt(COrder::NUM_OF_HIT));		//탄수
			}
		}
		else
			strTmp.Format("라. 명중탄 수 :  - ");		//탄수
		AddContent(strTmp);	

		if(m_pPacket->exist(COrder::GRP_DAMAGERATE))
		{
			AddContent("마. 손상 세부 내용");	
			vector<vector<string>* > *pVector ;
			pVector = m_pPacket->getValueAsGroup(COrder::GRP_DAMAGERATE);
			int nVectorAllSize = (int)(*pVector).size();

			int nSize = (int)(*(*pVector)[0]).size();// 벡터 개수얻기

			CString tmp;
			for(int i = 0; i < nVectorAllSize;++i)		
			{
				strTmp.Format("(%d)  %s \\/ ",i+1,FindBaseName((*(*pVector)[i])[0].c_str()));			// 손상장비명

				nTmpValue = ::atoi( (*(*pVector)[i])[1].c_str());
				tmp = m_DbManager->GetOperMode(nTmpValue);
				//(1)손상장비명 / 상태
				strTmp += tmp;

				AddSubContent(strTmp);	
			}
		}
		else
			AddContent("마. 손상 세부 내용 : - ");	

		if(m_pPacket->exist(COrder::GRP_CREWMAN))
		{
			AddContent("바. 인원 손상 내용");	
			vector<vector<string>* > *pVector ;
			pVector = m_pPacket->getValueAsGroup(COrder::GRP_CREWMAN);
			int nVectorAllSize = (int)(*pVector).size();

			int nSize = (int)(*(*pVector)[0]).size();// 벡터 개수얻기

			for(int i = 0; i < nVectorAllSize;++i)		
			{
				strTmp.Format("(1) 사망 : 장교( %s ), 부사관( %s ), 병사( %s ), 민간인( %s ), 군무원( %s )"
					,(*(*pVector)[i])[0].c_str(),(*(*pVector)[i])[1].c_str(),(*(*pVector)[i])[2].c_str(),
					(*(*pVector)[i])[3].c_str(),(*(*pVector)[i])[4].c_str());

				AddSubContent(strTmp);	

				strTmp.Format("(2) 부상 : 장교( %s ), 부사관( %s ), 병사( %s ), 민간인( %s ), 군무원( %s )"
					,(*(*pVector)[i])[5].c_str(),(*(*pVector)[i])[6].c_str(),(*(*pVector)[i])[7].c_str(),
					(*(*pVector)[i])[8].c_str(),(*(*pVector)[i])[9].c_str());

				AddSubContent(strTmp);	

				strTmp.Format("(3) 실종 : 장교( %s ), 부사관( %s ), 병사( %s ), 민간인( %s ), 군무원( %s )"
					,(*(*pVector)[i])[10].c_str(),(*(*pVector)[i])[11].c_str(),(*(*pVector)[i])[12].c_str(),
					(*(*pVector)[i])[13].c_str(),(*(*pVector)[i])[14].c_str());

				AddSubContent(strTmp);	
			}
		}
		else
			AddContent("바. 인원 손상 내용 : - ");	
		////////////////////
		///////////////////
		//	보고서 하단에 밑줄 과 문자 넣기 위한 작업
		for(int i = cnt; i < MaxLineTwo; i++)
		{
			AddReportBr();		//줄바꿈
		}

		AddReportHr();		//밑줄

		CloseXmL();		//종료

		if(strParsing)
		{
			if(pCHToKNCCSDlg)
				pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParsing, strParsing.GetLength());
		}
		// 여기까지 작전 페킷
	}
	{
		int nTmpValue;
		CDataBase CData;

		InitXml(M_CHA25392);		//시작
		nTmpValue = (int)m_pPacket->getValueAsDouble(COrder::PLAT_PWR);
		if(nTmpValue < 20)	nTmpValue = UNUSED_UNIT;
		else				nTmpValue = USED_UNIT;

		CString strtmp;
		strtmp.Format("%s", m_pPacket->getValueAsStr(COrder::PAT_NAME));
		strtmp.Replace("/", "\\/");
		if(nTmpValue == UNUSED_UNIT)
			strTmp.Format("%s/%d/%s/%d/1/%d", CData.InputDateTime((long)m_pPacket->getSimTime()).Left(12), m_pPacket->getValueAsInt(COrder::PLAT_ID), strtmp, nTmpValue, m_pPacket->getSide());
		WriteXml(strTmp);
		CloseXmL();		//종료

		if(strParsing)
		{
			if(pCHToKNCCSDlg)
				pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParsing, strParsing.GetLength());
			return TRUE;
		}
		// 여기까지 정보 페킷
	}
	return FALSE;
}

BOOL	CKNCCSCombatParser::Processing_CommonInfo()
{
	CString strTmp;
	int	nTmpValue;
	int	nTmpValue2;

	strTmp.Format("가. 플랫폼 : %s", FindBaseName(m_pPacket->getValueAsStr(COrder::PAT_NAME)));
	AddContent(strTmp);	

	nTmpValue = (int)m_pPacket->getValueAsDouble(COrder::PLAT_PWR);
	if(nTmpValue < -9999)
		strTmp = "나. 전투력 : N\\/A";
	else
		strTmp.Format("나. 전투력 : %d %%", nTmpValue);
	AddContent(strTmp);	

	nTmpValue = m_pPacket->getValueAsInt(COrder::MOVE_TYPE);
	strTmp.Format("다. 기동유형 : %s",m_DbManager->GetMoveType(nTmpValue));
	AddContent(strTmp);	

	nTmpValue = m_pPacket->getValueAsInt(COrder::PLAT_BEHV);		//작전태세
	nTmpValue2 = m_pPacket->getValueAsInt(COrder::MIS_ATTITUDE);	//임무태세

	strTmp.Format("라. 태세 : %s - %s",m_DbManager->GetAttitude(nTmpValue),m_DbManager->GetMisAttitude(nTmpValue2));
	AddContent(strTmp);	

	nTmpValue = (int)m_pPacket->getValueAsDouble(COrder::COURSE);
	if(nTmpValue < -9999)
		strTmp = "라. 침 로 : N\\/A";
	else
		strTmp.Format("라. 침 로 : %d 도",nTmpValue);
	AddContent(strTmp);	

	nTmpValue = (int)m_pPacket->getValueAsDouble(COrder::SPEED);
	if(nTmpValue < -9999)
		strTmp = "마. 속 력 : N\\/A";
	else
		strTmp.Format("마. 속 력 : %d KTS", nTmpValue);
	AddContent(strTmp);	

	nTmpValue = (int)m_pPacket->getValueAsDouble(COrder::ALTITUDE);
	if(nTmpValue < -9999)
		strTmp = "사. 고도\\/심도 : N\\/A";
	else
		strTmp.Format("사. 고도\\/심도 : %d FT", nTmpValue);
	AddContent(strTmp);

	if(m_pPacket->exist(COrder::LONGITUDE) && m_pPacket->exist(COrder::LATITUDE))
	{
		double dLon = m_pPacket->getValueAsDouble(COrder::LONGITUDE);
		double dLat = m_pPacket->getValueAsDouble(COrder::LATITUDE);
		strTmp.Format("아. 위 치 : %s E \\/ %s N", CalcDegree(dLon), CalcDegree(dLat));
		AddContent(strTmp);	
	}
	else
		AddContent("아. 위 치:  없음 ");

	if(m_pPacket->exist(COrder::FUEL_QNTY_RATE))
	{
		strTmp.Format("자.유류\\/축전지 충전량 : %d L",(int)m_pPacket->getValueAsDouble(COrder::FUEL_QNTY_RATE));
		AddContent(strTmp);	
	}
	else	if(m_pPacket->exist(COrder::BAT_CHRG_RATE))
	{
		strTmp.Format("자. 유류\\/축전지 충전량  : %d %%",(int)m_pPacket->getValueAsDouble(COrder::BAT_CHRG_RATE));
		AddContent(strTmp);	
	}
	else
		AddContent("자. 유류\\/축전지 충전량  : -");	

	return TRUE;
}

// 현재 초기화 GT가 온 총 개수를 얻어오는 함수...
UINT CKNCCSCombatParser::GeInitCount(void)
{
	return m_nInitCount;
}

// 초기화 GT 카운트 값 초기화
void CKNCCSCombatParser::SetInitCount(void)
{
	m_nInitCount = 0;

	G310 = 0;//함포발사시작
	G315 = 0;//재장전
	G321 = 0;//객체생성
	G322 = 0;//객체이동
	G323 = 0;//객체삭제
	C5392 = 0;	//손상평가 보고서						
}

void CKNCCSCombatParser::WriteErr_Log(CString Msg)
{
	//에러 로그를 남기기 시작.
	FILE* file = fopen(DEV_ERRLOG ,"at+");

	char pData[10000];
	memset(pData,0,sizeof(pData));
	m_pPacket->buildPacket(pData);

	fprintf(file,"%s",pData);

	fprintf(file,"\r\n%s\r\n",((LPSTR)(LPCTSTR)Msg));

	fclose(file);
}

// 수급 플랫폼의 물품 보급 수량 체크 
void CKNCCSCombatParser::TakeSupplyGoods(UINT ID, UINT GRP, char* pstr, char *now,UINT Pat_Type)
{
	CString tmp;
	tmp.Format("%s",pstr);
}