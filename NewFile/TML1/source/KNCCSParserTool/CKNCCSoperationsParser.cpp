#include "stdafx.h"
#include ".\..\CHToKNCCS\CHToKNCCSDlg.h"
#include ".\..\CHWarGamePacket\Packet.h"
#include ".\..\CHWarDBManager\CDataBaseManager.h"
#include ".\cknccsoperationsparser.h"
#include ".\..\KNCCSParserTool\knccsparsertool.h"

CKNCCSoperationsParser::CKNCCSoperationsParser(void)
{
	pCHToKNCCSDlg = NULL;
	SetInitCount();
}

CKNCCSoperationsParser::~CKNCCSoperationsParser(void)
{
}

void CKNCCSoperationsParser::SetWsIdNSide(CString strId, UINT pSide,UINT nGameType)
{
	m_strWSId = strId;
	m_nSide = pSide;
	m_uGameType = nGameType;
}
BOOL CKNCCSoperationsParser::SetParsingData(CPacket *pPacket)
{
	m_pPacket = pPacket;
	return Processing();
}

BOOL CKNCCSoperationsParser::Processing()
{
	CString strRpt;
	//  적군 아군 통제관에 따라 파싱을 다르게 해야 한다...(5월 3일 )
	UINT OrderCode = m_pPacket->getOrderCode();	// Order Type ==> (Idx =2)
	UINT nSide = m_pPacket->getSide();

	if(nSide == m_nSide || m_nSide == CItemConst::GREEN)
	{
		switch(OrderCode)
		{
		case COrder::	RPT_RANGER_INFT :
			if(Processing_3625())	//특수부대침투완료보고서	0		
			{
				C3625++;
				return TRUE;
			}
			break;
		case COrder::	RPT_LND_ATTACK :
			if(Processing_3645())	//상륙작전 돌격완료 보고서	1
			{
				C3645++;
				return TRUE;
			}
			break;
		case COrder::HOT_AIR_ASS_EXECUTE:	//항공강습완료보고서
			if(Processing_5601())
			{
				C5601++;
				return TRUE;
			}
			break;
		case COrder::	HOT_ENEMY_DETECT :	//특수부대정찰결과보고서			
			if(Processing_5621())
			{
				C5621++;
				return TRUE;
			}
			break;
		case COrder::	HOT_OBSTACLE_DETECT :	//특수부대장애물접촉보고서
			if(Processing_5622())
			{
				C5622++;
				return TRUE;
			}
			break;
		case COrder::	HOT_RANGER_OBSTACLE :	//특수부대장애물제거완료보고서			
			if(Processing_5623())
			{
				C5623++;
				return TRUE;
			}
			break;
		case COrder::	HOT_PLATFORM_DETECT :	//특수부대 수상표적 정찰보고서	
			if(Processing_5625())
			{
				C5625++;
				return TRUE;
			}
			break;
		case COrder::HOT_UNIT_IMPOSSIBLE:	//특수부대 임무실패보고서
			if(Processing_5626())
			{
				C5626++;
				return TRUE;	
			}
			break;
		case COrder::	HOT_INSTALL_MINE_END :
			if(Processing_5682())	//기뢰부설완료보고서	
			{
				C5682++;
				return TRUE;
			}
			break; 
		case COrder::	HOT_SEARCH_MINE_END :
			if(Processing_5686())	//기뢰 발견 보고서	
			{
				C5686++;
				return TRUE;
			}
		case COrder::	HOT_SEARCH_END:
			if(Processing_5687())	//기뢰원 탐색기동 완료
			{
				C5687++;
				return TRUE;
			}
			break;
		case COrder::	HOT_MINE_SWEEPED_END :
			if(Processing_5688())	//완료보고서		.5.21
			{
				C5688++;
				return TRUE;
			}
			break;
		default:
			strRpt.Format("성분작전 => Report Code %d 구현 중",OrderCode);
			WriteErr_Log(strRpt);
			break; 
		}
	}
	return FALSE;
}

//특수부대침투완료보고서		
BOOL CKNCCSoperationsParser::Processing_3625()
{
	/////변수들/////
	CString strTmp;
	int	nTmpValue;
	int nTmpValue2;
	/////////////////
	CTime Time(0);
	m_strTime = Time + (int)( m_pPacket->getSimTime());

	CString Title;
	Title = "특수부대 침투 완료 보고서";

	InitXml(M_CHA03625);		//시작

	AddReportHead();

	CString time;
	time.Format("[요약 : %s]", GetTime());

	AddReportDate(time);
	AddReportHr();
	AddReportTitle(Title);

	AddContentTitle("1.일반 정보");

	/////////////////////
	//여기서 입력한다.
	strTmp.Format("가. 부대명 : %s",FindBaseName(m_pPacket->getValueAsStr(COrder::PAT_NAME)));
	AddContent(strTmp);	

	strTmp.Format("나. 전투력 : %d %%",(int)m_pPacket->getValueAsDouble(COrder::PLAT_PWR));
	AddContent(strTmp);	

	nTmpValue = m_pPacket->getValueAsInt(COrder::PLAT_BEHV);		//작전태세
	nTmpValue2 = m_pPacket->getValueAsInt(COrder::MIS_ATTITUDE);	//임무태세

	strTmp.Format("다. 태세 : %s - %s",m_DbManager->GetAttitude(nTmpValue),m_DbManager->GetMisAttitude(nTmpValue2));
	AddContent(strTmp);

	if(m_pPacket->exist(COrder::LONGITUDE) && m_pPacket->exist(COrder::LATITUDE))
	{
		double dLon = m_pPacket->getValueAsDouble(COrder::LONGITUDE);
		double dLat = m_pPacket->getValueAsDouble(COrder::LATITUDE);
		strTmp.Format("라. 위 치 : %s E \\/ %s N", CalcDegree(dLon), CalcDegree(dLat));
		AddContent(strTmp);	
	}
	else
		AddContent("라. 위 치:  없음 ");	
	//////////////////////
	//요약 보고서 공통 부분 끝///
	AddContentTitle("2.지시 내용");

	//여기서 패킷의 내용을 넣는다..
	/////////////////////
	//여기서 입력한다.
	int cnt = 0;		//	내용이 추가 될때마다 Cnt 증가.

	vector<vector<string>* > *pVector ;
	if(m_pPacket->exist(COrder::GRP_PLATID))
	{
		pVector = m_pPacket->getValueAsGroup(COrder::GRP_PLATID);
		if(pVector != NULL)
		{
			strTmp.Format("가. 작전명 : %s",FindBaseName((*(*pVector)[0])[0].c_str()));//임무명
			AddContent(strTmp);	
			strTmp.Format("나. 표적명 : %s",FindBaseName((*(*pVector)[1])[0].c_str()));//표적명
			AddContent(strTmp);	
		}
	}

	AddContent("다. 휴대 장비 명:");
	if(m_pPacket->exist(COrder::GRP_WEAPON))
	{
		pVector = m_pPacket->getValueAsGroup(COrder::GRP_WEAPON);

		if(pVector != NULL)
		{
			strTmp.Format("개인화기 : %s 정",FindBaseName((*(*pVector)[0])[0].c_str()));//개인화기
			AddSubContent(strTmp);	
			strTmp.Format("CW : %s 개",FindBaseName((*(*pVector)[0])[1].c_str()));//CW
			AddSubContent(strTmp);	
			strTmp.Format("야시장비 : %s 개",FindBaseName((*(*pVector)[0])[2].c_str()));//야시장비
			AddSubContent(strTmp);	
			strTmp.Format("TNT : %s 파운드",FindBaseName((*(*pVector)[0])[3].c_str()));//TNT
			AddSubContent(strTmp);	
		}
	}

	AddContent("라. 부대구성");
	if(m_pPacket->exist(COrder::GRP_CREWMAN))
	{
		pVector = m_pPacket->getValueAsGroup(COrder::GRP_CREWMAN);

		if(pVector != NULL)
		{
			strTmp.Format(" : 장교 (%s 명), 부사관 (%s 명), 병 (%s 명)"
				,(*(*pVector)[0])[0].c_str(),(*(*pVector)[1])[0].c_str(),(*(*pVector)[2])[0].c_str());
			AddSubContent(strTmp);	
		}
	}
	//////////////////////
	//////////////////////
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
		return TRUE;
	}

	return FALSE;
}

CString	CKNCCSoperationsParser::ConversionString(CString value)
{
	value.Replace("_","");
	value.Replace("/", "\\/");

	return value;
}

//상륙작전 돌격완료 보고서		
BOOL	CKNCCSoperationsParser::Processing_3645()
{
	/////변수들/////
	CString strTmp;
	/////////////////
	CTime Time(0);
	m_strTime = Time + (int)( m_pPacket->getSimTime());

	CString Title;
	Title = "상륙 부대 돌격 완료";

	InitXml(M_CHA03645);		//시작

	AddReportHead();

	CString time;
	time.Format("[요약 : %s]", GetTime());

	AddReportDate(time);
	AddReportHr();
	AddReportTitle(Title);

	AddContentTitle("1.일반 정보");

	/////////////////////
	//여기서 입력한다.
	strTmp.Format("가. 임무명 : %s",FindBaseName(m_pPacket->getValueAsStr(COrder::PAT_NAME)));
	AddContent(strTmp);	

	vector<vector<string>* > *pVector ;
	if(m_pPacket->exist(COrder::GRP_TIMECOORD))
	{
		pVector = m_pPacket->getValueAsGroup(COrder::GRP_TIMECOORD);

		strTmp.Format("나. 상륙시간: D-Day %s , H-hour %s ", (*(*pVector)[0])[0].c_str(),(*(*pVector)[0])[1].c_str());

		AddContent(strTmp);	

		double dLon =atof((*(*pVector)[0])[2].c_str());
		double dLat = atof((*(*pVector)[0])[3].c_str());

		strTmp.Format("다. 상륙 좌표 : %s E \\/ %s N", CalcDegree(dLon), CalcDegree(dLat));;

		AddContent(strTmp);	
	}
	//////////////////////
	//요약 보고서 공통 부분 끝///
	AddContentTitle("2.지시 내용");
	//여기서 패킷의 내용을 넣는다..
	/////////////////////
	//여기서 입력한다.
	int cnt = 0;		//	내용이 추가 될때마다 Cnt 증가.

	if(m_pPacket->exist(COrder::LONGITUDE) && m_pPacket->exist(COrder::LATITUDE))
	{
		double dLon = m_pPacket->getValueAsDouble(COrder::LONGITUDE);
		double dLat = m_pPacket->getValueAsDouble(COrder::LATITUDE);
		strTmp.Format("가. 상륙좌표 : %s E \\/ %s N", CalcDegree(dLon), CalcDegree(dLat));
		AddContent(strTmp);	
	}
	else
		AddContent("가. 상륙좌표:  없음 ");	

	AddSubContent("나. 주파 정보");	

	////////////////////////
	//주파 정보 표
	int nVectorSize,nVectorAllSize ;
	int i,j;
	if(m_pPacket->exist(COrder::GRP_CYCLE))
	{
		WriteXml(NEWLINECHAR);
		pVector = m_pPacket->getValueAsGroup(COrder::GRP_CYCLE);
		nVectorAllSize = (int)(*pVector).size();
		nVectorSize = (int)(*(*pVector)[0]).size();// 벡터 개수얻기

		for(j = 0 ; j < nVectorAllSize ; ++j)
		{
			WriteXml("<LIST>");
			WriteXml(NEWLINECHAR);
			for( i = 0; i< nVectorSize/11;++i)// 개수만큼 돌린다...
			{
				strTmp.Format("<AA> %s ",FindBaseName((*(*pVector)[j])[i*11].c_str())) ;			//부대
				WriteXml(strTmp);
				WriteXml(NEWLINECHAR);
				strTmp.Format("<BB>%s  %s  %s  %s  %s  %s  %s  %s  %s  %s"
					,ConversionString((*(*pVector)[j])[i*11+1].c_str())
					,ConversionString((*(*pVector)[j])[i*11+2].c_str())
					,ConversionString((*(*pVector)[j])[i*11+3].c_str())
					,ConversionString((*(*pVector)[j])[i*11+4].c_str())
					,ConversionString((*(*pVector)[j])[i*11+5].c_str())
					,ConversionString((*(*pVector)[j])[i*11+6].c_str())
					,ConversionString((*(*pVector)[j])[i*11+7].c_str())
					,ConversionString((*(*pVector)[j])[i*11+8].c_str())
					,ConversionString((*(*pVector)[j])[i*11+9].c_str())
					,ConversionString((*(*pVector)[j])[i*11+10].c_str()));
				WriteXml(strTmp);
				WriteXml(NEWLINECHAR);
			}
			WriteXml(NEWLINECHAR);
		}
		WriteXml(NEWLINECHAR);
	}
	//주파 정보 표 끝
	///////////////////////

	strTmp.Format("다. 상륙 정보 : %s",m_pPacket->getValueAsStr(COrder::RPT_CONTENTS));
	AddContent(strTmp);	
	////////////////////////////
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
		return TRUE;
	}

	return FALSE;
}

//항공강습완료보고서			
BOOL	CKNCCSoperationsParser::Processing_5601()
{
	/////변수들/////
	CString strTmp;
	int	nTmpValue;
	int nTmpValue2;
	/////////////////
	CString Title;
	Title = "항공 강습 종료 보고서";

	InitXml(M_CHA05601);		//시작

	AddReportHead();

	CTime Time(0);
	m_strTime = Time + (int)(m_pPacket->getSimTime());

	CString time;
	time.Format("[요약 : %s]", GetTime());

	AddReportDate(time);
	AddReportHr();
	AddReportTitle(Title);

	AddContentTitle("1.일반 정보");

	/////////////////////
	//여기서 입력한다
	strTmp.Format("가. 강습명 : %s",FindBaseName(m_pPacket->getValueAsStr(COrder::PAT_NAME)));	
	AddContent(strTmp);	

	strTmp.Format("나. 편대명 : %s",FindBaseName(m_pPacket->getValueAsStr(COrder::SECOND_NAME)));	
	AddContent(strTmp);	

	nTmpValue = m_pPacket->getValueAsInt(COrder::PLAT_BEHV);		//작전태세
	nTmpValue2 = m_pPacket->getValueAsInt(COrder::MIS_ATTITUDE);	//임무태세

	strTmp.Format("다. 태세 : %s - %s", m_DbManager->GetAttitude(nTmpValue), m_DbManager->GetMisAttitude(nTmpValue2));
	AddContent(strTmp);	

	//요약 보고서 공통 부분 끝///
	AddContentTitle("2.긴급 정보");

	//여기서 패킷의 내용을 넣는다..
	int cnt = 0;		//	내용이 추가 될때마다 Cnt 증가.
	/////////////////////

	strTmp.Format("가. 표적명 : %s", FindBaseName(FindBaseName(m_pPacket->getValueAsStr(COrder::FORM_MODE))));	
	AddContent(strTmp);	

	AddContent("나. 참가세력 \\/ 표적 구역 \\/ 무장 \\/ 발수 ");	

	vector<vector<string>* > *pVector ;
	if(m_pPacket->exist(COrder::GRP_AIRATTACKLIST))
	{
		pVector = m_pPacket->getValueAsGroup(COrder::GRP_AIRATTACKLIST);
		int nVectorAllSize = (int)(*pVector).size();
		int nSize = (int)(*(*pVector)[0]).size();// 벡터 개수얻기
		CString SectorName;

		for(int i = 0; i < nVectorAllSize;++i)// 경위도 좌표 개수만큼 돌린다...
		{
			SectorName  = m_DbManager->GetBaseSector(::atoi((*(*pVector)[i])[1].c_str()));
			strTmp.Format("%s \\/ %s \\/ %s \\/ %s",
				FindBaseName((*(*pVector)[i])[6].c_str()),SectorName,FindBaseName((*(*pVector)[i])[7].c_str()),FindBaseName((*(*pVector)[i])[5].c_str()));

			AddSubContent(strTmp);
		}
	}

	//////////////////////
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
		return TRUE;
	}
	return FALSE;
}
//특수부대정찰결과보고서			
BOOL	CKNCCSoperationsParser::Processing_5621()
{
	/////변수들/////
	CString strTmp;
	int	nTmpValue;
	int nTmpValue2;
	/////////////////
	CTime Time(0);
	m_strTime = Time + (int)( m_pPacket->getSimTime());

	CString Title;
	Title = "특수부대 정찰 보고서";

	InitXml(M_CHA05621);		//시작

	AddReportHead();

	CString time;
	time.Format("[긴급 : %s]", GetTime());

	AddReportDate(time);
	AddReportHr(); 
	AddReportTitle(Title);

	AddContentTitle("1.일반 정보");

	/////////////////////
	//여기서 입력한다.
	strTmp.Format("가. 부대명 : %s",m_pPacket->getValueAsStr(COrder::PAT_NAME));
	AddContent(strTmp);	

	strTmp.Format("나. 전투력 : %d %%",(int)m_pPacket->getValueAsDouble(COrder::PLAT_PWR));
	AddContent(strTmp);	

	nTmpValue = m_pPacket->getValueAsInt(COrder::PLAT_BEHV);		//작전태세
	nTmpValue2 = m_pPacket->getValueAsInt(COrder::MIS_ATTITUDE);	//임무태세

	strTmp.Format("다. 태세 : %s - %s",m_DbManager->GetAttitude(nTmpValue),m_DbManager->GetMisAttitude(nTmpValue2));
	AddContent(strTmp);

	if(m_pPacket->exist(COrder::LONGITUDE) && m_pPacket->exist(COrder::LATITUDE))
	{
		double dLon = m_pPacket->getValueAsDouble(COrder::LONGITUDE);
		double dLat = m_pPacket->getValueAsDouble(COrder::LATITUDE);
		strTmp.Format("라. 위 치 : %s E \\/ %s N", CalcDegree(dLon), CalcDegree(dLat));
		AddContent(strTmp);	
	}
	else
		AddContent("라. 위 치:  없음 ");	

	//////////////////////
	//요약 보고서 공통 부분 끝///
	AddContentTitle("2.긴급 정보");
	//여기서 패킷의 내용을 넣는다..
	/////////////////////
	//여기서 입력한다.
	int cnt = 0;		//	내용이 추가 될때마다 Cnt 증가.

	strTmp.Format("가. 임무명 : %s",FindBaseName(m_pPacket->getValueAsStr(COrder::SECOND_NAME)));//임무명
	AddContent(strTmp);	

	double dtime;
	dtime = m_pPacket->getValueAsDouble(COrder::TIME_LIMIT);

	CTime ctime(0);

	ctime = ctime + (int)dtime;

	strTmp.Format("나. 정찰 시간: %d-%0.2d-%0.2d   %0.2d:%0.2d:%0.2d",
		ctime.GetYear(),ctime.GetMonth(),ctime.GetDay(),ctime.GetHour(),ctime.GetMinute(),ctime.GetSecond());

	AddContent("다. 정찰 결과");
	strTmp.Format("(1) 표적 명 %s",FindBaseName(m_pPacket->getValueAsStr(COrder::PARAM_CODE)));//표적명
	AddSubContent(strTmp);	

	if(m_pPacket->exist(COrder::TGT_LONGITUDE) && m_pPacket->exist(COrder::TGT_LATITUDE))
	{
		double dLon = m_pPacket->getValueAsDouble(COrder::TGT_LONGITUDE);
		double dLat = m_pPacket->getValueAsDouble(COrder::TGT_LATITUDE);
		strTmp.Format("(2). 표적 좌표 : %s E \\/ %s N", CalcDegree(dLon), CalcDegree(dLat));
		AddSubContent(strTmp);	
	}
	else
		AddSubContent("(2). 표적 좌표:  없음 ");	

	strTmp.Format("(3) 표적 전투력 %d  %%",(int)m_pPacket->getValueAsDouble(COrder::NUMERIC)); //표적전투력
	AddSubContent(strTmp);	

	AddSubContent("(4). 보유장비");	

	WriteXml(NEWLINECHAR);

	if(m_pPacket->exist(COrder::GRP_SENSOR))//(장비명,사용여부) 순으로 N개 없으면 안감
	{
		vector<vector<string>* > *pVector ;
		pVector = m_pPacket->getValueAsGroup(COrder::GRP_SENSOR);
		int nVectorAllSize = (int)(*pVector).size();

		for(int i = 0; i < nVectorAllSize;++i)
		{
			WriteXml("<LIST>");
			WriteXml(NEWLINECHAR);
			WriteXml(" 탐지 ");		
			WriteXml(NEWLINECHAR);
			strTmp.Format("%s",FindBaseName((*(*pVector)[i])[0].c_str()));		//탐지장비
			WriteXml(strTmp);
			WriteXml(NEWLINECHAR);
			if( (*(*pVector)[i])[1].c_str() == "1")
				strTmp.Format("사용가능");
			else
				strTmp.Format("사용불가");
			WriteXml(strTmp);
			WriteXml(NEWLINECHAR);
			WriteXml("	");	
			WriteXml(NEWLINECHAR);
		}
	}
	else
	{
		WriteXml("	<LIST>");
		WriteXml(NEWLINECHAR);
		WriteXml(" 탐지");
		WriteXml(NEWLINECHAR);
		WriteXml("　");
		WriteXml(NEWLINECHAR);
		WriteXml("　");
		WriteXml(NEWLINECHAR);
		WriteXml("	");	
		WriteXml(NEWLINECHAR);
	}

	if(m_pPacket->exist(COrder::GRP_WEAPON))//(장비명,사용여부) 순으로 N개 없으면 안감
	{
		vector<vector<string>* > *pVector ;
		pVector = m_pPacket->getValueAsGroup(COrder::GRP_WEAPON);
		int nVectorAllSize = (int)(*pVector).size();

		for(int i = 0; i < nVectorAllSize;++i)
		{
			WriteXml("	<LIST>");	
			WriteXml(NEWLINECHAR);
			WriteXml("무장");		
			WriteXml(NEWLINECHAR);
			strTmp.Format("%s",FindBaseName((*(*pVector)[i])[0].c_str()));		//탐지장비
			WriteXml(strTmp);
			WriteXml(NEWLINECHAR);
			if( (*(*pVector)[i])[1].c_str() == "1")
				strTmp.Format("사용가능");
			else
				strTmp.Format("사용불가");
			WriteXml(strTmp);
			WriteXml(NEWLINECHAR);

			WriteXml("	");	
			WriteXml(NEWLINECHAR);
		}

	}
	else
	{
		WriteXml("	<LIST>");
		WriteXml(NEWLINECHAR);
		WriteXml(" 무장");
		WriteXml(NEWLINECHAR);
		WriteXml("　");
		WriteXml(NEWLINECHAR);
		WriteXml("　");
		WriteXml(NEWLINECHAR);
		WriteXml("	");	
		WriteXml(NEWLINECHAR);
	}

	if(m_pPacket->exist(COrder::GRP_COMMREPAIR))//(장비명,사용여부) 순으로 N개 없으면 안감
	{
		vector<vector<string>* > *pVector ;
		pVector = m_pPacket->getValueAsGroup(COrder::GRP_COMMREPAIR);
		int nVectorAllSize = (int)(*pVector).size();

		for(int i = 0; i < nVectorAllSize;++i)
		{
			WriteXml("	<LIST>");
			WriteXml(NEWLINECHAR);
			WriteXml(" 통신 ");		
			WriteXml(NEWLINECHAR);
			strTmp.Format("%s",FindBaseName((*(*pVector)[i])[0].c_str()));		//탐지장비
			WriteXml(strTmp);
			WriteXml(NEWLINECHAR);

			if( (*(*pVector)[i])[1].c_str() == "1")
				strTmp.Format("사용가능");
			else
				strTmp.Format("사용불가");

			WriteXml(strTmp);
			WriteXml(NEWLINECHAR);
			WriteXml("	");	
			WriteXml(NEWLINECHAR);
		}
	}
	else
	{
		WriteXml("	<LIST>");
		WriteXml(NEWLINECHAR);
		WriteXml(" 통신 ");
		WriteXml(NEWLINECHAR);
		WriteXml("　");
		WriteXml(NEWLINECHAR);
		WriteXml("　");
		WriteXml(NEWLINECHAR);
		WriteXml("	");	
		WriteXml(NEWLINECHAR);
	}
	WriteXml(NEWLINECHAR);

	AddSubContent("(5). 탑재플랫폼");	

	if(m_pPacket->exist(COrder::GRP_PLATID))
	{
		WriteXml(NEWLINECHAR);
		vector<vector<string>* > *pVector ;
		pVector = m_pPacket->getValueAsGroup(COrder::GRP_PLATID);

		WriteXml("<LIST>");
		WriteXml(NEWLINECHAR);
		WriteXml("항공기");
		WriteXml(NEWLINECHAR);
		strTmp.Format("%s",FindBaseName((*(*pVector)[0])[0].c_str()));		//탐지장비
		WriteXml(strTmp);
		WriteXml(NEWLINECHAR);
		WriteXml(NEWLINECHAR);

		WriteXml("<LIST>");
		WriteXml(NEWLINECHAR);
		WriteXml("수상함");
		WriteXml(NEWLINECHAR);
		strTmp.Format("%s",FindBaseName((*(*pVector)[1])[0].c_str()));	//무장장비
		WriteXml(strTmp);
		WriteXml(NEWLINECHAR);
		WriteXml(NEWLINECHAR);	

		WriteXml("<LIST>");
		WriteXml(NEWLINECHAR);
		WriteXml("잠수함");
		WriteXml(NEWLINECHAR);
		strTmp.Format("%s",FindBaseName((*(*pVector)[2])[0].c_str()));	//통신장비
		WriteXml(strTmp);
		WriteXml(NEWLINECHAR);
		WriteXml(NEWLINECHAR);	

		WriteXml("<LIST>");
		WriteXml(NEWLINECHAR);
		WriteXml("육상차량");
		WriteXml(NEWLINECHAR);
		strTmp.Format("%s",FindBaseName((*(*pVector)[3])[0].c_str()));		//항공기
		WriteXml(strTmp);
		WriteXml(NEWLINECHAR);
		WriteXml(NEWLINECHAR);	

		WriteXml("<LIST>");
		WriteXml(NEWLINECHAR);
		WriteXml(NEWLINECHAR);
		WriteXml("부대");
		WriteXml(NEWLINECHAR);
		WriteXml(NEWLINECHAR);
		strTmp.Format("%s",FindBaseName((*(*pVector)[4])[0].c_str()));	//수상함
		WriteXml(strTmp);
		WriteXml(NEWLINECHAR);
		WriteXml(NEWLINECHAR);	

		WriteXml(NEWLINECHAR);
	}
	////////////////////
	////////////////////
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
		return TRUE;
	}

	return FALSE;
}
//특수부대장애물접촉보고서			
BOOL	CKNCCSoperationsParser::Processing_5622()
{
	/////변수들/////
	CString strTmp;
	/////////////////
	CTime Time(0);
	m_strTime = Time + (int)( m_pPacket->getSimTime());

	CString Title;
	Title = "특수부대 장애물 접촉 보고서";

	InitXml(M_CHA05622);		//시작

	AddReportHead();

	CString time;
	time.Format("[긴급 : %s]", GetTime());

	AddReportDate(time);
	AddReportHr();
	AddReportTitle(Title);

	AddContentTitle("1.일반 정보");

	/////////////////////
	//여기서 입력한다.
	strTmp.Format("가. 부대명 : %s",FindBaseName(m_pPacket->getValueAsStr(COrder::PAT_NAME)));//부대명
	AddContent(strTmp);	
	strTmp.Format("나. 임무명 : %s",FindBaseName(m_pPacket->getValueAsStr(COrder::SECOND_NAME)));//임무명
	AddContent(strTmp);	
	//////////////////////
	//요약 보고서 공통 부분 끝///
	AddContentTitle("2.긴급정보");
	//여기서 패킷의 내용을 넣는다..
	/////////////////////
	//여기서 입력한다.
	int cnt = 0;		//	내용이 추가 될때마다 Cnt 증가.

	strTmp.Format("가. 장애물 종류 : %s ",FindBaseName(m_pPacket->getValueAsStr(COrder::PARAM_CODE)));		//장애물 종류
	AddContent(strTmp);

	if(m_pPacket->exist(COrder::LONGITUDE) && m_pPacket->exist(COrder::LATITUDE))
	{
		double dLon = m_pPacket->getValueAsDouble(COrder::LONGITUDE);
		double dLat = m_pPacket->getValueAsDouble(COrder::LATITUDE);
		strTmp.Format("나. 장애물 접촉 위치 : %s E \\/ %s N", CalcDegree(dLon), CalcDegree(dLat));
		AddContent(strTmp);	
	}
	else
		AddContent("나. 장애물 접촉 위치 : 없음");	

	strTmp.Format("다. 제거완료 소요 시간: %d 시간",(int)m_pPacket->getValueAsInt(COrder::TIME_LIMIT))	;
	AddContent(strTmp);	

	//////////////////////
	//////////////////////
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
		return TRUE;
	}

	return FALSE;
}

//특수부대장애물제거완료보고서			
BOOL	CKNCCSoperationsParser::Processing_5623()
{
	/////변수들/////
	CString strTmp;
	/////////////////
	CTime Time(0);
	m_strTime = Time + (int)( m_pPacket->getSimTime());

	CString Title;
	Title = "특수부대 장애물 제거 완료 보고서";

	InitXml(M_CHA05623);		//시작

	AddReportHead();

	CString time;
	time.Format("[긴급 : %s]", GetTime());

	AddReportDate(time);
	AddReportHr();
	AddReportTitle(Title);

	AddContentTitle("1.일반 정보");
	/////////////////////
	//여기서 입력한다.
	strTmp.Format("가. 부대명 : %s",m_pPacket->getValueAsStr(COrder::PAT_NAME));//부대명
	AddContent(strTmp);	
	strTmp.Format("나. 임무명 : %s",m_pPacket->getValueAsStr(COrder::SECOND_NAME));//임무명
	AddContent(strTmp);	
	//////////////////////
	//요약 보고서 공통 부분 끝///
	AddContentTitle("2.긴급정보");
	//여기서 패킷의 내용을 넣는다..
	/////////////////////
	//여기서 입력한다.
	int cnt = 0;		//	내용이 추가 될때마다 Cnt 증가.

	strTmp.Format("가. 장애물 종류 : %s ",m_pPacket->getValueAsStr(COrder::PARAM_CODE));		//장애물 종류
	AddContent(strTmp);

	strTmp.Format("다. 제거완료 소요 시간: %d 시간",m_pPacket->getValueAsInt(COrder::TIME_LIMIT))	;
	AddContent(strTmp);	
	//////////////////////
	//////////////////////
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
		return TRUE;
	}

	return FALSE;
}

//특수부대 수상표적 정찰보고서	
BOOL	CKNCCSoperationsParser::Processing_5625()
{
	/////변수들/////
	CString strTmp;
	int	nTmpValue;
	int nTmpValue2;
	/////////////////
	CTime Time(0);
	m_strTime = Time + (int)( m_pPacket->getSimTime());

	CString Title;
	Title = "특수부대 수상표적 정찰 보고서";

	InitXml(M_CHA05625);		//시작

	AddReportHead();

	CString time;
	time.Format("[긴급 : %s]", GetTime());

	AddReportDate(time);
	AddReportHr();
	AddReportTitle(Title);

	AddContentTitle("1.일반 정보");
	/////////////////////
	//여기서 입력한다.
	strTmp.Format("가. 부대명 : %s",FindBaseName(m_pPacket->getValueAsStr(COrder::PAT_NAME)));
	AddContent(strTmp);	

	strTmp.Format("나. 전투력 : %d %%",(int)m_pPacket->getValueAsDouble(COrder::PLAT_PWR));
	AddContent(strTmp);	

	nTmpValue = m_pPacket->getValueAsInt(COrder::PLAT_BEHV);		//작전태세
	nTmpValue2 = m_pPacket->getValueAsInt(COrder::MIS_ATTITUDE);	//임무태세

	strTmp.Format("다. 태세 : %s - %s",m_DbManager->GetAttitude(nTmpValue),m_DbManager->GetMisAttitude(nTmpValue2));
	AddContent(strTmp);

	if(m_pPacket->exist(COrder::LONGITUDE) && m_pPacket->exist(COrder::LATITUDE))
	{
		double dLon = m_pPacket->getValueAsDouble(COrder::LONGITUDE);
		double dLat = m_pPacket->getValueAsDouble(COrder::LATITUDE);
		strTmp.Format("라. 위 치 : %s E \\/ %s N", CalcDegree(dLon), CalcDegree(dLat));
		AddContent(strTmp);	
	}
	else
		AddContent("라. 위 치:  없음 ");	
	//////////////////////
	//요약 보고서 공통 부분 끝///
	AddContentTitle("2.긴급 정보");
	//여기서 패킷의 내용을 넣는다..
	/////////////////////
	//여기서 입력한다.
	int cnt = 0;		//	내용이 추가 될때마다 Cnt 증가.

	strTmp.Format("가. 임무명 : %s",FindBaseName(m_pPacket->getValueAsStr(COrder::SECOND_NAME)));//임무명
	AddContent(strTmp);	

	double dtime;
	dtime = m_pPacket->getValueAsDouble(COrder::TIME_LIMIT);

	CTime ctime(0);

	ctime = ctime + (int)dtime;

	strTmp.Format("나. 정찰 시간: %d-%0.2d-%0.2d   %0.2d:%0.2d:%0.2d",
		ctime.GetYear(),ctime.GetMonth(),ctime.GetDay(),ctime.GetHour(),ctime.GetMinute(),ctime.GetSecond());

	AddContent("다. 정찰 결과");

	WriteXml(NEWLINECHAR);
	vector<vector<string>* > *pVector ;
	int nVectorAllSize ;

	if(m_pPacket->exist(COrder::GRP_SHIP))
	{
		int Category;
		CString UnitName;		//정찰 부대명
		CString TargetName;	// 표적 명
		double lon,lat;			//위도, 경도
		int Course;		//침로 
		int Speed;			//속력
		int pow;					//손상률
		int type;			//타입
		pVector = m_pPacket->getValueAsGroup(COrder::GRP_SHIP);
		nVectorAllSize = (int)(*pVector).size();

		for(int  i = 0 ; i < nVectorAllSize ; ++i)
		{
			WriteXml("<LIST>");
			WriteXml(NEWLINECHAR);

			TargetName = FindBaseName((*(*pVector)[i])[1].c_str());	//이름
			type = ::atoi((*(*pVector)[i])[2].c_str()) ;	//타입
			pow = ::atoi((*(*pVector)[i])[3].c_str()) ;	//전투력
			Course = ::atoi((*(*pVector)[i])[4].c_str())  ;	//침로
			Speed = ::atoi((*(*pVector)[i])[5].c_str())  ;//속력
			lon= ::atof((*(*pVector)[i])[6].c_str()) ;//경도
			lat = ::atof((*(*pVector)[i])[7].c_str()) ;//위도
			Category =::atoi((*(*pVector)[i])[8].c_str())  ;	//카테고리

			strTmp.Format("<AA>%s",TargetName);		//이름
			WriteXml(strTmp);
			WriteXml(NEWLINECHAR);

			if(Category == CItemConst::SHIP)
				strTmp.Format("<BB>%s",m_DbManager->GetShipType(type));		//타입
			else
				strTmp.Format("<BB>%s",m_DbManager->GetSubType(type));		//타입

			WriteXml(strTmp);
			WriteXml(NEWLINECHAR);

			strTmp.Format("<CC>%d",pow);		//전투력
			WriteXml(strTmp);
			WriteXml(NEWLINECHAR);
			strTmp.Format("<DD>%d",Course);		//침로
			WriteXml(strTmp);
			WriteXml(NEWLINECHAR);
			strTmp.Format("<EE>%d",Speed);		//속력
			WriteXml(strTmp);
			WriteXml(NEWLINECHAR);
			strTmp.Format("<FF>%s",CalcDegree(lon));		//경도
			WriteXml(strTmp);
			WriteXml(NEWLINECHAR);
			strTmp.Format("<GG>%s",CalcDegree(lat));		//위도
			WriteXml(strTmp);
			WriteXml(NEWLINECHAR);

			WriteXml(NEWLINECHAR);
		}
	}

	WriteXml(NEWLINECHAR);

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
		return TRUE;
	}

	return FALSE;
}
//특수부대 임무실패 보고서
BOOL	CKNCCSoperationsParser::Processing_5626()
{
	/////변수들/////
	CString strTmp;
	int	nTmpValue;
	int nTmpValue2;
	/////////////////
	CTime Time(0);
	m_strTime = Time + (int)( m_pPacket->getSimTime());

	CString Title;
	Title = "특수부대 임무실패 보고서";

	InitXml(M_CHA05626);		//시작

	AddReportHead();

	CString time;
	time.Format("[긴급 : %s]", GetTime());

	AddReportDate(time);
	AddReportHr();
	AddReportTitle(Title);

	AddContentTitle("1.일반 정보");

	/////////////////////
	//여기서 입력한다.
	strTmp.Format("가. 부대명 : %s",FindBaseName(m_pPacket->getValueAsStr(COrder::PAT_NAME)));
	AddContent(strTmp);	

	strTmp.Format("나. 전투력 : %d %%",(int)m_pPacket->getValueAsDouble(COrder::PLAT_PWR));
	AddContent(strTmp);	

	nTmpValue = m_pPacket->getValueAsInt(COrder::PLAT_BEHV);		//작전태세
	nTmpValue2 = m_pPacket->getValueAsInt(COrder::MIS_ATTITUDE);	//임무태세

	strTmp.Format("다. 태세 : %s - %s",m_DbManager->GetAttitude(nTmpValue),m_DbManager->GetMisAttitude(nTmpValue2));
	AddContent(strTmp);

	if(m_pPacket->exist(COrder::LONGITUDE) && m_pPacket->exist(COrder::LATITUDE))
	{
		double dLon = m_pPacket->getValueAsDouble(COrder::LONGITUDE);
		double dLat = m_pPacket->getValueAsDouble(COrder::LATITUDE);
		strTmp.Format("라. 위 치 : %s E \\/ %s N", CalcDegree(dLon), CalcDegree(dLat));
		AddContent(strTmp);	
	}
	else
		AddContent("라. 위 치:  없음 ");	

	//////////////////////
	//요약 보고서 공통 부분 끝///
	AddContentTitle("2.긴급 정보");
	//여기서 패킷의 내용을 넣는다..
	/////////////////////
	//여기서 입력한다.
	int cnt = 0;		//	내용이 추가 될때마다 Cnt 증가.

	vector<vector<string>* > *pVector ;

	strTmp.Format("가. 실패사유 : %s ",FindBaseName(m_pPacket->getValueAsStr(COrder::PARAM_CODE)));
	AddContent(strTmp);	

	AddContent("나. 부대정보");

	if(m_pPacket->exist(COrder::GRP_CREWMAN))
	{
		pVector = m_pPacket->getValueAsGroup(COrder::GRP_CREWMAN);

		if(pVector != NULL)
		{
			strTmp.Format(" : 장교 (%s 명), 부사관 (%s 명), 병 (%s 명)"
				,(*(*pVector)[0])[0].c_str(),(*(*pVector)[1])[0].c_str(),(*(*pVector)[2])[0].c_str());
			AddSubContent(strTmp);	
		}
	}
	//////////////////////
	//////////////////////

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
		return TRUE;
	}

	return FALSE;
}

//기뢰부설완료보고서		
BOOL	CKNCCSoperationsParser::Processing_5682()
{
	CTime Time(0);
	m_strTime = Time + (int)( m_pPacket->getSimTime());

	CString Title;
	Title = "기뢰 부설 완료 보고";

	//요약 보고서 공통 부분///
	InitXml(M_CHA05682);		//시작

	AddReportHead();

	CString time;
	time.Format("[긴급 : %s]", GetTime());

	AddReportDate(time);
	AddReportHr();
	AddReportTitle(Title);

	AddContentTitle("1.일반 정보");

	Processing_CommonInfo();		//기동 공통입력 사항

	//요약 보고서 공통 부분 끝///
	AddContentTitle("2.긴급 정보");

	int cnt = 0;		//	내용이 추가 될때마다 Cnt 증가.
	////////////////////
	//여기서 패킷의 내용을 넣는다.
	//////////////////////
	CString strTmp;
	int	nTmpValue;

	strTmp.Format("가. 기뢰원 명 : %s ",FindBaseName(m_pPacket->getValueAsStr(COrder::WEAPON_ID)));
	AddContent(strTmp);

	nTmpValue = m_pPacket->getValueAsInt(COrder::WEAPON_STYL);
	strTmp.Format("나. 기뢰 유형 : %s ", m_DbManager->GetMineweaponType(nTmpValue));
	AddContent(strTmp);

	strTmp.Format("다. 기뢰 부설 수량 : %d 발",m_pPacket->getValueAsInt(COrder::NUM_OF_FIRE));
	AddContent(strTmp);

	strTmp.Format("라. 부설 간격 : %d YDS",m_pPacket->getValueAsInt(COrder::NUMERIC));
	AddContent(strTmp);

	strTmp.Format("마. 방발기 작동 시간 : %d 일",m_pPacket->getValueAsInt(COrder::PROC_TIME));
	AddContent(strTmp);

	strTmp.Format("바. 무장 지연 시간 : %d 분",m_pPacket->getValueAsInt(COrder::TIME_LIMIT));
	AddContent(strTmp);

	AddContent("사.부설 위치(좌표)");
	vector<vector<string>* > *pVectors;
	pVectors = m_pPacket->getValueAsGroup(COrder::GRP_COORD);

	if(pVectors != NULL)
	{
		int nSize = (int)pVectors->size();

		double dLon;
		double dLat;
		///////////////////////////////// .8.24 수정 한줄로 오는거 여러줄로////////////////
		for(int i = 0; i < nSize ; ++i)
		{
			dLon = ::atof( (*(*pVectors)[i])[0].c_str() );
			dLat = ::atof( (*(*pVectors)[i])[1].c_str());

			strTmp.Format(" %d) %s E \\/ %s N",i+1, CalcDegree(dLon), CalcDegree(dLat));
			AddSubContent(strTmp);
		}
	}

	int dtime;
	dtime = m_pPacket->getValueAsInt(COrder::FIRE_DELAY);

	CTime ctime(0);

	ctime = ctime + dtime;

	strTmp.Format("아. 부설 완료 시간 : %d-%0.2d-%0.2d   %0.2d:%0.2d:%0.2d",
		ctime.GetYear(),ctime.GetMonth(),ctime.GetDay(),ctime.GetHour(),ctime.GetMinute(),ctime.GetSecond());
	AddContent(strTmp);

	strTmp.Format("자. 부설 완료 후 행동 : 침로 : %d  도   속력 : %d  KTS"
		,m_pPacket->getValueAsInt(COrder::DEST_COURSE)
		,m_pPacket->getValueAsInt(COrder::AFTER_SPEED));

	AddContent(strTmp);

	////////////////////
	///////////////////
	//닫는다 ..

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
		return TRUE;
	}

	return FALSE;
}

//기뢰 발견 보고서	
BOOL	CKNCCSoperationsParser::Processing_5686()
{
	CTime Time(0);
	m_strTime = Time + (int)( m_pPacket->getSimTime());

	CString Title;
	Title = "기뢰 발견 보고";

	//요약 보고서 공통 부분///
	InitXml(M_CHA05686);		//시작

	AddReportHead();

	CString time;
	time.Format("[긴급 : %s]", GetTime());

	AddReportDate(time);
	AddReportHr();
	AddReportTitle(Title);

	AddContentTitle("1.일반 정보");

	Processing_CommonInfo();		//기동 공통입력 사항

	//요약 보고서 공통 부분 끝///
	AddContentTitle("2.긴급 정보");

	int cnt = 0;		//	내용이 추가 될때마다 Cnt 증가.
	////////////////////
	//여기서 패킷의 내용을 넣는다.
	//////////////////////
	CString strTmp;

	int dtime;
	dtime = m_pPacket->getValueAsInt(COrder::STOCK);

	CTime ctime(0);

	ctime = ctime + dtime;

	strTmp.Format("가. 기뢰 발견 시작 시간 : %d-%0.2d-%0.2d   %0.2d:%0.2d:%0.2d",
		ctime.GetYear(),ctime.GetMonth(),ctime.GetDay(),ctime.GetHour(),ctime.GetMinute(),ctime.GetSecond());
	AddContent(strTmp);

	if(m_pPacket->exist(COrder::TGT_LONGITUDE) && m_pPacket->exist(COrder::TGT_LATITUDE))
	{
		double dLon = m_pPacket->getValueAsDouble(COrder::TGT_LONGITUDE);
		double dLat = m_pPacket->getValueAsDouble(COrder::TGT_LATITUDE);
		strTmp.Format("나. 기뢰 발견 위치 : %s E \\/ %s N", CalcDegree(dLon), CalcDegree(dLat));
		AddContent(strTmp);	
	}
	else
		AddContent("나. 기뢰 발견 위치:  없음 ");	
	////////////////////
	///////////////////
	//닫는다 ..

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
		return TRUE;
	}

	return FALSE;
}

//기뢰탐색완료보고서		
BOOL	CKNCCSoperationsParser::Processing_5687()
{
	CTime Time(0);
	m_strTime = Time + (int)( m_pPacket->getSimTime());

	CString Title;
	Title = "기뢰 탐색 완료 보고";

	//요약 보고서 공통 부분///
	InitXml(M_CHA05687);		//시작

	AddReportHead();

	CString time;
	time.Format("[긴급 : %s]", GetTime());

	AddReportDate(time);
	AddReportHr();
	AddReportTitle(Title);

	AddContentTitle("1.일반 정보");

	Processing_CommonInfo();		//기동 공통입력 사항
	//요약 보고서 공통 부분 끝///

	AddContentTitle("2.긴급 정보");

	int cnt = 0;		//	내용이 추가 될때마다 Cnt 증가.
	////////////////////
	//여기서 패킷의 내용을 넣는다.
	//////////////////////
	CString strTmp;

	int dtime;
	dtime = m_pPacket->getValueAsInt(COrder::STOCK);

	CTime ctime(0);

	ctime = ctime + dtime;

	strTmp.Format("가. 기뢰 탐색 시작 시간 : %d-%0.2d-%0.2d   %0.2d:%0.2d:%0.2d",
		ctime.GetYear(),ctime.GetMonth(),ctime.GetDay(),ctime.GetHour(),ctime.GetMinute(),ctime.GetSecond());
	AddContent(strTmp);

	dtime = m_pPacket->getValueAsInt(COrder::FIRE_DELAY);

	ctime = 0;

	ctime = ctime + dtime;

	strTmp.Format("나. 기뢰 탐색 완료 시간 : %d-%0.2d-%0.2d   %0.2d:%0.2d:%0.2d",
		ctime.GetYear(),ctime.GetMonth(),ctime.GetDay(),ctime.GetHour(),ctime.GetMinute(),ctime.GetSecond());
	AddContent(strTmp);

	strTmp.Format("다. 음탐 탐색 폭 : %d YDS",m_pPacket->getValueAsInt(COrder::NUMERIC));
	AddContent(strTmp);

	strTmp.Format("라. 탐색 속력 %d KTS",m_pPacket->getValueAsInt(COrder::TGT_COURSE));
	AddContent(strTmp);

	AddContent("마. 기뢰 탐색 구역");
	vector<vector<string>* > *pVectors;
	pVectors = m_pPacket->getValueAsGroup(COrder::GRP_COORD);

	if(pVectors != NULL)
	{
		int nSize = (int)pVectors->size();

		double dLon;
		double dLat;
		///////////////////////////////// .8.24 수정 한줄로 오는거 여러줄로////////////////
		for(int i = 0; i < nSize ; ++i)
		{
			dLon = ::atof( (*(*pVectors)[i])[0].c_str() );
			dLat = ::atof( (*(*pVectors)[i])[1].c_str());

			strTmp.Format(" %d) %s E \\/ %s N",i+1, CalcDegree(dLon), CalcDegree(dLat));
			AddSubContent(strTmp);
		}
	}
	////////////////////
	///////////////////
	//닫는다 ..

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
		return TRUE;
	}

	return FALSE;
}

//기뢰소해완료
BOOL	CKNCCSoperationsParser::Processing_5688()
{
	CTime Time(0);
	m_strTime = Time + (int)( m_pPacket->getSimTime());

	CString Title;
	Title = "소해 완료 보고";

	//요약 보고서 공통 부분///
	InitXml(M_CHA05688);		//시작

	AddReportHead();

	CString time;
	time.Format("[긴급 : %s]", GetTime());

	AddReportDate(time);
	AddReportHr();
	AddReportTitle(Title);

	AddContentTitle("1.일반 정보");

	Processing_CommonInfo();		//기동 공통입력 사항
	//요약 보고서 공통 부분 끝///

	AddContentTitle("2.긴급 정보");

	int cnt = 0;		//	내용이 추가 될때마다 Cnt 증가.
	////////////////////
	//여기서 패킷의 내용을 넣는다.
	//////////////////////
	CString strTmp;

	int dtime;
	dtime = m_pPacket->getValueAsInt(COrder::STOCK);

	CTime ctime(0);

	ctime = ctime + dtime;

	strTmp.Format("가. 소해 시작 시간 : %d-%0.2d-%0.2d   %0.2d:%0.2d:%0.2d",
		ctime.GetYear(),ctime.GetMonth(),ctime.GetDay(),ctime.GetHour(),ctime.GetMinute(),ctime.GetSecond());
	AddContent(strTmp);

	strTmp.Format("나. 소해 속력 %d KTS",m_pPacket->getValueAsInt(COrder::TGT_COURSE));
	AddContent(strTmp);

	AddContent("다. 소해 구역");
	vector<vector<string>* > *pVectors;
	pVectors = m_pPacket->getValueAsGroup(COrder::GRP_COORD);

	if(pVectors != NULL)
	{
		int nSize = (int)pVectors->size();

		double dLon;
		double dLat;
		///////////////////////////////// .8.24 수정 한줄로 오는거 여러줄로////////////////
		for(int i = 0; i < nSize ; ++i)
		{

			dLon = ::atof( (*(*pVectors)[i])[0].c_str() );
			dLat = ::atof( (*(*pVectors)[i])[1].c_str());

			strTmp.Format(" %d) %s E \\/ %s N",i, CalcDegree(dLon), CalcDegree(dLat));
			AddSubContent(strTmp);
		}
	}

	dtime = m_pPacket->getValueAsInt(COrder::FIRE_DELAY);

	ctime = 0;

	ctime = ctime + dtime;

	strTmp.Format("라. 소해 완료 시간 : %d-%0.2d-%0.2d   %0.2d:%0.2d:%0.2d",
		ctime.GetYear(),ctime.GetMonth(),ctime.GetDay(),ctime.GetHour(),ctime.GetMinute(),ctime.GetSecond());
	AddContent(strTmp);

	strTmp.Format("마. 소해율 %d %%",m_pPacket->getValueAsInt(COrder::NUM_OF_FIRE));
	AddContent(strTmp);
	////////////////////
	///////////////////
	//닫는다 ..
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
		return TRUE;
	}

	return FALSE;
}

BOOL	CKNCCSoperationsParser::Processing_CommonInfo()
{
	CString strTmp;
	int	nTmpValue;
	int	nTmpValue2;

	strTmp.Format("가. 플랫폼 : %s",m_pPacket->getValueAsStr(COrder::PAT_NAME));
	AddContent(strTmp);	

	nTmpValue = (int)m_pPacket->getValueAsDouble(COrder::PLAT_PWR);
	if(nTmpValue < 0) nTmpValue = 0;
		strTmp.Format("나. 전투력 : %d %%", nTmpValue);
	AddContent(strTmp);	

	nTmpValue = m_pPacket->getValueAsInt(COrder::MOVE_TYPE);
	strTmp.Format("다. 기동유형 : %s",m_DbManager->GetMoveType(nTmpValue));
	AddContent(strTmp);	

	nTmpValue = m_pPacket->getValueAsInt(COrder::PLAT_BEHV);		//작전태세
	nTmpValue2 = m_pPacket->getValueAsInt(COrder::MIS_ATTITUDE);	//임무태세

	strTmp.Format("라. 태세 : %s - %s",m_DbManager->GetAttitude(nTmpValue),m_DbManager->GetMisAttitude(nTmpValue2));
	AddContent(strTmp);	

	if(m_pPacket->exist(COrder::COURSE))
	{
		strTmp.Format("마. 침 로 : %d 도",(int)m_pPacket->getValueAsDouble(COrder::COURSE));
		AddContent(strTmp);	
	}
	else
		AddContent("마. 침 로 :없음");	

	if(m_pPacket->exist(COrder::SPEED))
	{
		strTmp.Format("바. 속 력 : %d KTS",(int)m_pPacket->getValueAsDouble(COrder::SPEED));
		AddContent(strTmp);	
	}
	else
		AddContent("바. 속 력 :없음");	

	if(m_pPacket->exist(COrder::ALTITUDE))
	{
		strTmp.Format("사. 고도\\/심도 : %d FT",(int)m_pPacket->getValueAsDouble(COrder::ALTITUDE));
		AddContent(strTmp);	
	}
	else
		AddContent("사. 고도\\/심도 :없음 ");	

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

// 에러 로그
void CKNCCSoperationsParser::WriteErr_Log(CString Msg)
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

// 카운트 초기화 함수
void CKNCCSoperationsParser::SetInitCount(void)
{
	C3625 = 0;	//특수부대침투완료보고서	
	C3645 = 0;	//상륙작전 돌격완료 보고서		
	C5601 = 0;	//항공강습완료보고서			
	C5621 = 0;	//특수부대정찰결과보고서			
	C5622 = 0;	//특수부대장애물접촉보고서			
	C5623 = 0;	//특수부대장애물제거완료보고서			
	C5625 = 0;	//특수부대 수상표적 정찰보고서	
	C5626 = 0;	//특수부대 임무실패보고서
	C5682 = 0;	//기뢰부설완료보고서		
	C5686 = 0;	//기뢰탐색보고서		
	C5687 = 0;	//기뢰원탐색기동완료	
	C5688 = 0;	//기뢰소해완료
}
