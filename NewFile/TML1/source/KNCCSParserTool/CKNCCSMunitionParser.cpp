#include "stdafx.h"
#include ".\..\CHWarGamePacket\Packet.h"
#include ".\cknccsmunitionparser.h"
#include ".\..\KNCCSParserTool\knccsparsertool.h"
#include ".\..\CHToKNCCS\CHToKNCCSDlg.h"

CKNCCSMunitionParser::CKNCCSMunitionParser(void)
: m_nInitCount(0)
{
	pCHToKNCCSDlg = NULL;
	SetInitCount();
}

CKNCCSMunitionParser::~CKNCCSMunitionParser(void)
{
}

void CKNCCSMunitionParser::SetWsIdNSide(CString strId, UINT pSide,UINT nGameType)
{
	m_strWSId = strId;
	m_nSide = pSide;
	m_uGameType = nGameType;
}

BOOL CKNCCSMunitionParser::SetParsingData(CPacket *pPacket)
{
	m_pPacket = pPacket;
	return Processing();
}

// 총 GT 개수를 얻는 함수....
UINT CKNCCSMunitionParser::GetInitCount(void)
{
	return m_nInitCount;
}

// 초기화 GT 카운트 값 초기화
void CKNCCSMunitionParser::SetInitCount(void)
{
	m_nInitCount = 0;

	G400=0;		//군수품초기화
	G401=0;		//인원공급
	G402=0;		//인원수급
	G403=0;		//인원객체 삭제
	G405=0;		//인원초기화
	G452=0;		//공급플랫폼군수물자정보
	G459=0;		//수급플랫폼군수물자정보
}

BOOL CKNCCSMunitionParser::Processing()
{
	CString strRpt;
	UINT OrderCode = m_pPacket->getOrderCode();
	UINT nSide = m_pPacket->getSide();

	if(nSide == m_nSide || m_nSide == CItemConst::GREEN)
	{
		switch(OrderCode)
		{
		case COrder::GT_INIT_MMUN:							//군수품초기화
			if(Processing_G400())
			{
				G400++;
				return TRUE;
			}
			break;
		case COrder::GT_PERSON_SUPPORT :			//인원공급
			if(Processing_G401())
			{
				G401++;
				return TRUE;
			}
			break;
		case COrder::GT_PERSON_MUNITION:				//인원수급
			if(Processing_G402())
			{
				G402++;
				return TRUE;
			}
			break;
		case COrder::GT_INIT_PERSON:					//인원초기화
			if(Processing_G405())
			{
				G405++;
				return TRUE;
			}
			break;
		case COrder::GT_EMB_MMUN:						//공급 플랫폼 군수 물자(유류, 탄약, 수리부속) 정보
			if(Processing_G452())
			{
				G452++;		
				return TRUE;
			}
			break;
		case COrder::GT_SURVIVOR_ERASE:				//인원객체 삭제
			if(Processing_G403())
			{
				G403++;
				return TRUE;
			}
			break;
		case COrder::GT_DEMAND_MMUN:				//수급플랫폼군수물자정보
			if(Processing_G459())
			{
				G459++;						
				return TRUE;
			}
			break;
		default:
			break;
		}
	}
	return FALSE;
}

// 군수 초기화
BOOL CKNCCSMunitionParser::Processing_G400()
{
	UINT PlatCate;
	PlatCate = m_pPacket->getValueAsInt(COrder::PLAT_TYPE);		// 2
	if(PlatCate != CItemConst::SHIP && PlatCate != CItemConst::AIRCRAFT && PlatCate != CItemConst::SUBMARINE)
		return FALSE;

	UINT Plat_ID,Pat_Type;

	Plat_ID = m_pPacket->getValueAsInt(COrder::PLAT_ID);
	Pat_Type = m_pPacket->getValueAsInt(COrder::MUNITION_TYPE);//물품 종류

	int nOrdNum = 701;

	int nSize;
	CString strId;
	BOOL bSavePack = FALSE;

	int MaxCount = 0;		//최초보유량
	int NowCount = 0;		//현재량
	int GiveCount = 0;		//공급량
	int TakeCount = 0;		//수급량
	int Type = 0;			//유형
	const char* pWType = 0;			//유형
	int StorageNum = 0;		//인가저장량

	vector<vector<string>*> *pVector;

	for(int i = 0; i < 19 ; ++i)
	{
		pVector = m_pPacket->getValueAsGroup((COrder::TItemCode)(nOrdNum + i));

		if(pVector == NULL)
		{
			continue;
		}

		MaxCount = 0;		//최초보유량
		NowCount = 0;		//현재량
		GiveCount = 0;	//공급량
		TakeCount = 0;	//수급량
		Type = 0;			//유형
		StorageNum = 0;	//인가저장량

		nSize = (int)pVector->size();
		bSavePack = FALSE;

		int j;

		switch(nOrdNum + i)
		{
		// 탄약
		case COrder::TItemCode::GRP_AMMUNITION:					//탄약 그룹코드
		case COrder::TItemCode::GRP_TORPEDO:					//어뢰 그룹코드		`
		case COrder::TItemCode::GRP_DEPTHCHARGE:				//폭뢰 그룹코드		`
		case COrder::TItemCode::GRP_MINE:						//기뢰 그룹코드		`
		case COrder::TItemCode::GRP_MISSILE:					//유도탄 그룹코드	`
		case COrder::TItemCode::GRP_BOMB:						//폭탄 그룹코드		`
		case COrder::TItemCode::GRP_ROCKET:						//로켓 그룹코드		`
		case COrder::TItemCode::GRP_CHAFF:						//채프 그룹코드		`
		case COrder::TItemCode::GRP_DECOY:						//Decoy 그룹코드	`
		case COrder::TItemCode::GRP_CIWS:						// CIWS 그룹 코드
			strParser.Format("%s/%d/%d/%d/", M_CHCSS010,Plat_ID,nSize,i);

			for(j = 0; j < nSize; ++j)
			{
				pWType			=	(*(*pVector)[j])[0].c_str();					//무장명
				GiveCount		=	::atoi((*(*pVector)[j])[2].c_str());			//수급량
				TakeCount		=	::atoi((*(*pVector)[j])[3].c_str());			//공급량
				NowCount		=	::atoi((*(*pVector)[j])[4].c_str());			//현재량
				MaxCount		=	::atoi((*(*pVector)[j])[5].c_str());			//최초수량
				StorageNum		=	::atoi((*(*pVector)[j])[6].c_str());			//인가저장량

				strParser.AppendFormat("%s/%d/%d/%d/%d/%d/", pWType, StorageNum, MaxCount, GiveCount, TakeCount, NowCount);
			}
			strParser.Append("/");
			bSavePack = TRUE;

			if(pCHToKNCCSDlg)
				pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParser, strParser.GetLength());
			break;

		// 유류
		case COrder::TItemCode::GRP_OIL:						//유류 그룹코드
			strParser.Format("%s/%d/%d/", M_CHCSS020,Plat_ID, nSize);
			for(j = 0; j < nSize; ++j)
			{
				Type			=	::atoi((*(*pVector)[j])[1].c_str());			//유형
				GiveCount		=	::atoi((*(*pVector)[j])[2].c_str());			//수급량
				TakeCount		=	::atoi((*(*pVector)[j])[3].c_str());			//공급량
				NowCount		=	::atoi((*(*pVector)[j])[4].c_str());			//현재량
				MaxCount		=	::atoi((*(*pVector)[j])[5].c_str());			//최초수량
				StorageNum		=	::atoi((*(*pVector)[j])[6].c_str());			//인가저장량

				strParser.AppendFormat("%d/%d/%d/%d/%d/%d/", Type,StorageNum,MaxCount,GiveCount,TakeCount,NowCount);
			}
			strParser.Append("/");

			if(pCHToKNCCSDlg)
				pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParser, strParser.GetLength());
			break;
		case COrder::TItemCode::GRP_CREWMAN:					//인원 그룹코드
			WriteErr_Log("G400 에 오면 안됨..");
			continue;
			break;
		}
	}

	m_nInitCount++;// 초기화 GT 카운트
	return TRUE;
}

// 군수 초기화(인원)
BOOL CKNCCSMunitionParser::Processing_G405()
{
	UINT PlatCate;
	PlatCate = m_pPacket->getValueAsInt(COrder::PLAT_TYPE);		// 2
	if(PlatCate != CItemConst::SHIP && PlatCate != CItemConst::AIRCRAFT && PlatCate != CItemConst::SUBMARINE)
		return FALSE;

	UINT Plat_ID;

	Plat_ID = m_pPacket->getValueAsInt(COrder::PLAT_ID);

	int nId,nSize;

	int MaxCount = 0;		//최초보유량
	int NowCount = 0;		//현재량

	vector<vector<string>*> *pVector;

	pVector = m_pPacket->getValueAsGroup(COrder::GRP_CREWMAN);

	if(pVector != NULL)
	{
		nSize = (int)pVector->size();

		strParser.Format("%s/%d/", M_CHCSS030, Plat_ID);
		for(int j = 0; j < nSize; ++j)
		{
			nId				 = ::atoi((*(*pVector)[j])[0].c_str());				//아이디		
			NowCount		=	::atoi((*(*pVector)[j])[4].c_str());			//현재량
			MaxCount		=	::atoi((*(*pVector)[j])[5].c_str());			//최초수량

			strParser.AppendFormat("%d/%d/%d/", nId,NowCount,MaxCount);
		}
		strParser.Append("/");
		if(pCHToKNCCSDlg)
			pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParser, strParser.GetLength());
	}

	int nOrdNum = 731;
	for(int i = 731; i < 740 ; ++i)
	{
		pVector = m_pPacket->getValueAsGroup((COrder::TItemCode)(i));

		if(pVector == NULL)
			continue;

		nSize = (int)pVector->size();

		strParser.Format("%s%d/%d/", M_CHCSS03S, i-730, Plat_ID);
		for(int j = 0; j < nSize; ++j)
		{
			nId				=	::atoi((*(*pVector)[j])[0].c_str());			//아이디
			NowCount		=	::atoi((*(*pVector)[j])[4].c_str());			//현재량
			MaxCount		=	::atoi((*(*pVector)[j])[5].c_str());			//최초수량

			strParser.AppendFormat("%d/%d/%d/", nId,NowCount,MaxCount);
		}
		strParser.Append("/");
		if(pCHToKNCCSDlg)
			pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParser, strParser.GetLength());
	}
	m_nInitCount++;							// 초기화 GT 카운트
	return TRUE;
}

// 전근지(인원수급 플랫폼)		
BOOL CKNCCSMunitionParser::Processing_G402()
{
	return Processing_G401();
}
// 전근지(인원공급 플랫폼)		
BOOL CKNCCSMunitionParser::Processing_G401()
{
	int i, j;
	UINT Plat_ID;
	Plat_ID = m_pPacket->getValueAsInt(COrder::PLAT_ID);

	vector<vector<string>* > *pVector;

	//현재 인원 다시 설정..
	pVector = m_pPacket->getValueAsGroup(COrder::GRP_CREWMAN);
	if(pVector)
	{
		strParser.Format("%s/%d/", M_CHCSS030, Plat_ID);

		for(j=0; j<5; j++)
		{
			strParser.AppendFormat("%d/%d/%d/", j, ::atoi((*(*pVector)[j])[0].c_str()), ::atoi((*(*pVector)[j])[1].c_str()));
		}
		strParser.Append("/");
		if(pCHToKNCCSDlg)
			pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParser, strParser.GetLength());
	}

	for(i = 731; i < 740 ; ++i)
	{
		pVector = m_pPacket->getValueAsGroup((COrder::TItemCode)(i));
		if(pVector)
		{
			strParser.Format("%s%d/%d/", M_CHCSS03S, i-730, Plat_ID);
			for(j=0; j<5; j++)
			{
				strParser.AppendFormat("%d/%d/%d/", j, ::atoi((*(*pVector)[j])[0].c_str()), ::atoi((*(*pVector)[j])[1].c_str()));
			}
			strParser.Append("/");
			if(pCHToKNCCSDlg)
				pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParser, strParser.GetLength());
		}
	}

	return TRUE;
}

//인원객체 삭제
BOOL CKNCCSMunitionParser::Processing_G403()
{
	// khpark 수정 시작, 2007_08_17, 객체 삭제시 crash 현상 수정
	// 인원 삭제 GT중에 ????------判判------ 1183377712.881005 22403 { !2 0 !5 16502 !15 ?? } 와 같이 잘못된 GT가 존재
	UINT CateID;
	CateID = m_pPacket->getValueAsInt(COrder::PLAT_TYPE);
	
	if(CateID == CItemConst::SURVIVOR)
	{
		strParser.Format("%s/%d//", M_CHCSS03A, m_pPacket->getValueAsInt(COrder::PLAT_ID));
		if(pCHToKNCCSDlg)
			pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParser, strParser.GetLength());
		return TRUE;
	}
	return FALSE;
}

//공급 플랫폼 군수 물자(유류, 탄약, 수리부속) 정보
BOOL CKNCCSMunitionParser::Processing_G452()
{
	UINT Plat_ID,Pat_Type;
	int NowCount = 0;		//현재량
	int GiveCount = 0;		//공급량
	int TakeCount = 0;		//수급량
	const char* pWType = 0;			//유형

	Plat_ID = m_pPacket->getValueAsInt(COrder::PLAT_ID);					// 공급 플랫폼
	Pat_Type = m_pPacket->getValueAsInt(COrder::MUNITION_TYPE);		//군수물자 타입(1.자체용, 2 군수용)

	int nOrdNum = 701;
	int nSize;
	vector<vector<string>*> *pVector;

	if(Pat_Type == 0)
	{
		WriteErr_Log("G452 물품 종류 없음 MUNITION_TYPE");
		return FALSE;
	}

	for(int i = 0; i < 19 ; ++i)
	{
		pVector = m_pPacket->getValueAsGroup((COrder::TItemCode)(nOrdNum + i));

		if(pVector == NULL)
			continue;

		NowCount = 0;		//현재량
		GiveCount = 0;		//공급량
		TakeCount = 0;		//수급량

		nSize = (UINT)pVector->size();

		try
		{
			int j;
			switch(nOrdNum + i)
			{
			// 탄약
			case COrder::TItemCode::GRP_AMMUNITION:					//탄약 그룹코드
			case COrder::TItemCode::GRP_TORPEDO:					//어뢰 그룹코드
			case COrder::TItemCode::GRP_DEPTHCHARGE:				//폭뢰 그룹코드
			case COrder::TItemCode::GRP_MINE:						//기뢰 그룹코드
			case COrder::TItemCode::GRP_MISSILE:					//유도탄 그룹코드
			case COrder::TItemCode::GRP_BOMB:						//폭탄 그룹코드	
			case COrder::TItemCode::GRP_ROCKET:						//로켓 그룹코드
			case COrder::TItemCode::GRP_CHAFF:						//채프 그룹코드
			case COrder::TItemCode::GRP_DECOY:						//Decoy 그룹코드
			case COrder::TItemCode::GRP_CIWS:						// CIWS 그룹 코드
				strParser.Format("%s/%d/%d/%d/", M_CHCSS011, Plat_ID, nSize, i);

				for(j = 0; j < nSize; ++j)
				{
					NowCount		= ::atoi((*(*pVector)[j])[3].c_str());		//갯수
					TakeCount		= ::atoi((*(*pVector)[j])[2].c_str());		//공급
					GiveCount		= ::atoi((*(*pVector)[j])[1].c_str());		//수급
					pWType			= (char *)(*(*pVector)[j])[0].c_str();		//아이디(무장명)

					strParser.AppendFormat("%s/%d/%d/%d/", pWType, GiveCount, TakeCount, NowCount);
				}
				strParser.Append("/");

				if(pCHToKNCCSDlg)
					pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParser, strParser.GetLength());
				break;

			// 유류
			case COrder::TItemCode::GRP_OIL:						//유류 그룹코드
				strParser.Format("%s/%d/%d/", M_CHCSS021,Plat_ID, nSize);
				for(j = 0; j < nSize; ++j)
				{
					NowCount		= ::atoi((*(*pVector)[j])[3].c_str());		//갯수
					TakeCount		= ::atoi((*(*pVector)[j])[2].c_str());		//공급
					GiveCount		= ::atoi((*(*pVector)[j])[1].c_str());		//수급
					pWType			= (char *)(*(*pVector)[j])[0].c_str();		//아이디

					strParser.AppendFormat("%s/%d/%d/%d/", pWType, GiveCount, TakeCount, NowCount);
				}
				strParser.Append("/");

				if(pCHToKNCCSDlg)
					pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParser, strParser.GetLength());
				break;
			case COrder::TItemCode::GRP_CREWMAN:					//인원 그룹코드
				WriteErr_Log("G452 에 오면 안됨..");
				continue;
				break;
			}
		}
		catch(...)
		{
			WriteErr_Log("G452 그룹 데이타 파싱중 오류 발생!");
			return FALSE;
		}
	}
	return TRUE;
}

//수급플랫폼군수물자정보
BOOL CKNCCSMunitionParser::Processing_G459()
{
	return Processing_G452();
}

// 물품 보급함수 플랫폼 아이디, 오더 번호,타입,수량,물품종류
void CKNCCSMunitionParser::_SupplyGoods(
									   UINT Platf_ID,		//플랫폼 아이디
									   UINT GRP,			//그릅코드
									   CString strId,		//이름
									   UINT Type,			//타입
									   UINT TakeCount,	//수급
									   UINT GiveCount,	//공급
									   UINT NowCount,	//현재량
									   UINT MaxCount,	//최초수량
									   UINT StorageNum,	//인가저장량
									   UINT Pat_Type	)		//군수품 종류
{
}

// 플랫폼 아이디, 기지구역(총원은 0),아이디,수량,총 수량),군수용 구분자
void CKNCCSMunitionParser::_SupplyPerson(UINT OrderID,UINT ID, UINT BaseSector, UINT pstr,UINT nCount,UINT nMaxCount,UINT Pat_Type)
{
}

// 공급 플랫폼의 물품 보급 수량 체크 
void CKNCCSMunitionParser::GiveSupplyGoods(UINT ID, UINT GRP, char* strId, char *now,char *take,char *give,UINT Pat_Type)
{
}
void CKNCCSMunitionParser::TakeSupplyGoods(UINT ID, UINT GRP, CString strId,  int now,int take,int give,UINT Pat_Type)
{
}
//에러 로그
void CKNCCSMunitionParser::WriteErr_Log(CString Msg)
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
