#include "StdAfx.h"
#include ".\knccsparsertool.h"

#include ".\..\CHWarGamePacket\Packet.h"
#include ".\..\CHWarDBManager\cobjectmanager.h"
#include ".\..\CHWarDBManager\CDataBaseManager.h"
#include ".\..\CHToKNCCS\CHToKNCCSDlg.h"

#include "CKNCCSMoveParser.h"
#include "CKNCCSSearchParser.h"
#include "CKNCCSCombatParser.h"
#include "CKNCCSControlParser.h"
#include "CKNCCSMunitionParser.h"
#include "CKNCCSoperationsParser.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CKNCCSParserTool::CKNCCSParserTool(void)
{
	m_pCHToKNCCSDlg = NULL;
	m_pMoveParser = NULL;
	m_pSearchParser = NULL;
	m_pCombatParser = NULL;
	m_pControlPaser = NULL;
	m_pMunitionParser = NULL;
	m_pOperationParser = NULL;

	m_pDBManager = NULL;
	m_ch2525BName = NULL;
	m_iSide = 0;
	m_iCategory = 0;
	m_iType = 0;
}

CKNCCSParserTool::~CKNCCSParserTool(void)
{
	if(m_pMoveParser)
		delete m_pMoveParser;
	if(m_pSearchParser)
		delete m_pSearchParser;
	if(m_pCombatParser)
		delete m_pCombatParser;
	if(m_pControlPaser)
		delete m_pControlPaser;
	if(m_pMunitionParser)
		delete m_pMunitionParser;
	if(m_pOperationParser)
		delete m_pOperationParser;

	if(m_pDBManager)
		delete m_pDBManager;
	if(m_DbManager)
		delete m_DbManager;

	if(m_i2525BIndex)
		GlobalFree(m_i2525BIndex);
	if(m_ch2525BName)
		GlobalFree(m_ch2525BName);
}

void CKNCCSParserTool::InitializeCmd(void)
{
	m_DbManager		= new CDataBaseManager;

	if(m_pMoveParser == NULL)
	{
		m_pMoveParser = new CKNCCSMoveParser;
		m_pMoveParser->m_DbManager = m_DbManager;
	}
	if(m_pSearchParser == NULL)
	{
		m_pSearchParser = new CKNCCSSearchParser;
		m_pSearchParser->m_DbManager = m_DbManager;
	}
	if(m_pCombatParser == NULL)
	{
		m_pCombatParser = new CKNCCSCombatParser;
		m_pCombatParser->m_DbManager = m_DbManager;
	}
	if(m_pControlPaser == NULL)
	{
		m_pControlPaser = new CKNCCSControlParser;
		m_pControlPaser->m_DbManager = m_DbManager;
	}
	if(m_pMunitionParser == NULL)
	{
		m_pMunitionParser = new CKNCCSMunitionParser;
		m_pMunitionParser->m_DbManager = m_DbManager;
	}
	if(m_pOperationParser == NULL)
	{
		m_pOperationParser = new CKNCCSoperationsParser;
		m_pOperationParser->m_DbManager = m_DbManager;
	}

	if(m_pDBManager == NULL)
		m_pDBManager = new CObjectManager;

	if(m_ch2525BName == NULL)
	{
		m_i2525BIndex = m_pDBManager->GetAll2525Data(&m_iSide, &m_iCategory, &m_iType);
		m_ch2525BName = m_pDBManager->GetAll2525Name();
	}
}

BOOL CKNCCSParserTool::OnReceiveCommunicateMessage(CPacket* pPack)
{
	BOOL bParsing = FALSE;
	switch(pPack->getLarge())
	{
	case '1':		// 기동 데이터
		bParsing = m_pMoveParser->SetParsingData(pPack);
		break;
	case '2':		// 탐지 데이터
		bParsing = m_pSearchParser->SetParsingData(pPack);
		break;
	case '3':		// 교전 데이터	// 피해 평가
		bParsing = m_pCombatParser->SetParsingData(pPack);
		break;
	case '4':		// 전근지
		bParsing = m_pMunitionParser->SetParsingData(pPack);
		break;
	case '5':		// 지휘통제
		bParsing = m_pControlPaser->SetParsingData(pPack);
		break;
	case '6':		// 성분 및 임무형작전
		bParsing = m_pOperationParser->SetParsingData(pPack);
		break;
	default:
		TRACE("CKNCCSParserTool::OnReceiveCommunicateMessage --> 알수 없는 데이터..");
		return bParsing;
	}
	return bParsing;
}

BOOL CKNCCSParserTool::Get2525NameArr(char* pName, int iSide, int iCategory, int iType)
{
	if(m_i2525BIndex == NULL || m_ch2525BName == NULL) return FALSE;

	int iIndex = *(m_i2525BIndex + iSide*m_iCategory*m_iType + iCategory*m_iType + iType);
	if(iIndex > 0)
		memcpy(pName, m_ch2525BName + iIndex * 15, 15);
	else
	{
		if(iSide == 3)
		{
			switch(iCategory)
			{
			case 1:
				memcpy(pName, "SNSP-----------", 15);
				break;
			case 2:
				memcpy(pName, "SNUP-----------", 15);
				break;
			case 3:
				memcpy(pName, "SNAP-----------", 15);
				break;
			case 17:
				memcpy(pName, "SNAPW----------", 15);
				break;
			}
		}
		else if(iSide == 2)
		{
			switch(iCategory)
			{
			case 1:
				memcpy(pName, "SHSP-----------", 15);
				break;
			case 2:
				memcpy(pName, "SHUP-----------", 15);
				break;
			case 3:
				memcpy(pName, "SHAP-----------", 15);
				break;
			case 17:
				memcpy(pName, "SHAPW----------", 15);
				break;
			}
			
		}
	}
	return TRUE;
}

void CKNCCSParserTool::SetWsIdNSide(CCHToKNCCSDlg *pCHToKNCCSDlg)
{
	m_pCHToKNCCSDlg = pCHToKNCCSDlg;

	if(m_pMoveParser) 
	{
		m_pMoveParser->SetCCHToKNCCSDlg(pCHToKNCCSDlg);
		m_pMoveParser->SetWsIdNSide(pCHToKNCCSDlg->GetWSId(), pCHToKNCCSDlg->GetSide(), pCHToKNCCSDlg->GetType());
	}
	if(m_pSearchParser) 
	{
		m_pSearchParser->SetCCHToKNCCSDlg(pCHToKNCCSDlg);
		m_pSearchParser->SetWsIdNSide(pCHToKNCCSDlg->GetWSId(), pCHToKNCCSDlg->GetSide(), pCHToKNCCSDlg->GetType());
	}
	if(m_pCombatParser) 
	{
		m_pCombatParser->SetCCHToKNCCSDlg(pCHToKNCCSDlg);
		m_pCombatParser->SetWsIdNSide(pCHToKNCCSDlg->GetWSId(), pCHToKNCCSDlg->GetSide(), pCHToKNCCSDlg->GetType());
	}
	if(m_pControlPaser) 
	{
		m_pControlPaser->SetCCHToKNCCSDlg(pCHToKNCCSDlg);
		m_pControlPaser->SetWsIdNSide(pCHToKNCCSDlg->GetWSId(), pCHToKNCCSDlg->GetSide(), pCHToKNCCSDlg->GetType());
	}
	if(m_pMunitionParser) 
	{
		m_pMunitionParser->SetCCHToKNCCSDlg(pCHToKNCCSDlg);
		m_pMunitionParser->SetWsIdNSide(pCHToKNCCSDlg->GetWSId(), pCHToKNCCSDlg->GetSide(), pCHToKNCCSDlg->GetType());
	}
	if(m_pOperationParser) 
	{
		m_pOperationParser->SetCCHToKNCCSDlg(pCHToKNCCSDlg);
		m_pOperationParser->SetWsIdNSide(pCHToKNCCSDlg->GetWSId(), pCHToKNCCSDlg->GetSide(), pCHToKNCCSDlg->GetType());// 6월2일 추가
	}
}