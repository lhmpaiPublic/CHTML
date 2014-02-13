#include "stdafx.h"
#include ".\..\CHWarGamePacket\Packet.h"
#include "CKNCCSSearchParser.h"
#include ".\cknccssearchparser.h"
#include ".\..\KNCCSParserTool\knccsparsertool.h"
#include ".\..\CHToKNCCS\CHToKNCCSDlg.h"

CKNCCSSearchParser::CKNCCSSearchParser(void)
: m_nInitCount(0)
{
	pCHToKNCCSDlg = NULL;
	SetInitCount();
}

CKNCCSSearchParser::~CKNCCSSearchParser(void)
{
}

void CKNCCSSearchParser::SetWsIdNSide(CString strId, UINT pSide,UINT nGameType)
{
	m_strWSId = strId;
	m_nSide = pSide;
	m_uGameType = nGameType;
}

BOOL CKNCCSSearchParser::SetParsingData(CPacket *pPacket)
{
	m_pPacket = pPacket;
	return Processing();
}

BOOL CKNCCSSearchParser::Processing()
{
	CString strRpt;
	UINT OrderCode = m_pPacket->getOrderCode();	// Order Type ==> (Idx =2)

	CString strWSId;
	strWSId.Format("%s",m_pPacket->getValueAsStr(COrder::CMD_WS_ID));

	UINT	nSide = m_pPacket->getSide();

	BOOL Result = (strWSId == m_strWSId || m_nSide == CItemConst::GREEN);

	switch(OrderCode)
	{
	case COrder::GT_BROADCAST_RESULT:		// 전파내용
		if(nSide != 2)
		{
			if(Processing_G231())
			{
				G231++;
				return TRUE;
			}
		}
		break;
	case COrder::GT_REMOVE_BROADCAST:		// 전파 삭제
//		if(strWSId == m_strWSId)
		if(nSide != 2)
		{
			if(Processing_G241())
			{
				G241++;		
				return TRUE;
			}
		}
		break;
	default:
		break;
	}
	return FALSE;
}

// 전파내용
BOOL CKNCCSSearchParser::Processing_G231(void)
{
	// 통제관은 이메세지가 필요없다...
	UINT Plat_ID,AliasIdent;//,PlatformID;//,,Higher;
	CString  strAlias;

	int	nSide = m_pPacket->getSide();

	vector<vector<string>*> *pVectors;
	
	//.8.29	 추가 수정 (0 이면 모두 클리어 0 이아니면 이어서 받기 ////////////////////
	strParser = "";

	//////////   이부분은 잠수함 게임어에 해당됨 .06.05 이종호//(모두 잠항시 = YES, 한 척이라도 부상시 = NO)
	m_nSubMode = m_pPacket->getValueAsInt(COrder::OPER_MODE);				//CItemConst::YES 또는 NO
	////////////////////////////////////////////////////
	pVectors = m_pPacket->getValueAsGroup(COrder::GRP_PLATID);
	if(pVectors)
	{
		int ngSize = (int) pVectors->size();// 벡터 개수얻기

		strParser.Format("%s/%s/0/%d/", M_CHA02231, M_CHA02231, ngSize);

		for( int ig = 0; ig< ngSize;++ig)// 개수만큼 돌린다...
		{
			Plat_ID = ::atoi((*(*pVectors)[ig])[0].c_str());
			strAlias.Format("%s",(*(*pVectors)[ig])[1].c_str());
			strAlias.Replace("/", "\\/");
			AliasIdent = ::atoi((*(*pVectors)[ig])[2].c_str());
			strParser.AppendFormat("%d/%d/%s/", Plat_ID,AliasIdent,strAlias);
		}
		strParser.Append("/");

	}
	else
	{
		if(nSide == CItemConst::BLUE)
		{
			strParser.Format("%s/%s/0/0//", M_CHA02231, M_CHA02231);
		}
		else if(nSide == CItemConst::RED)
		{
		}
	}

	if(strParser.GetLength() > 1)
	{
		if(pCHToKNCCSDlg)
			pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParser, strParser.GetLength());
		return TRUE;
	}
	return FALSE;
}

// 전파 삭제 내용
BOOL CKNCCSSearchParser::Processing_G241(void)
{
	// 통제관은 이메세지가 필요없다...

	int	nSide = m_pPacket->getSide();
	strParser = "";

	if(nSide == CItemConst::BLUE)
	{
		strParser.Format("%s/%s/0/0//", M_CHA02231, M_CHA02231);
	}
	else if(nSide == CItemConst::RED)
	{
	}

	if(strParser.GetLength() > 1)
	{
		if(pCHToKNCCSDlg)
			pCHToKNCCSDlg->m_pQueue->Push232((LPSTR)(LPCSTR)strParser, strParser.GetLength());

		return TRUE;
	}
	return FALSE;
}

// 초기화 GT 총 개수 얻기 함수
UINT CKNCCSSearchParser::GetInitCount(void)
{
	return m_nInitCount;
}
// 초기화 GT 카운트 값 초기화
void CKNCCSSearchParser::SetInitCount(void)
{
	m_nInitCount = 0;
	
	G231 = 0;	//전파내용
	G241 = 0;	//전파삭제내용
}

void CKNCCSSearchParser::WriteErr_Log(CString Msg)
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
