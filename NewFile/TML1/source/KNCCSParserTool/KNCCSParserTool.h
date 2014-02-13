#pragma once
// 
// 작성자		:	현진철
// 설  명			:	탐지 GT 파싱 클래스
// 수정날짜		:	
// 수정내용		:	
//
#include <vector>
#include <string>
#include ".\baseparser.h"

class CCHToKNCCSDlg;
class CKNCCSMoveParser;
class CKNCCSSearchParser;
class CKNCCSCombatParser;
class CKNCCSControlParser;
class CKNCCSMunitionParser;
class CKNCCSoperationsParser;
class CObjectManager;

using namespace std;

// 탐지 클래스
class CKNCCSParserTool : public CBaseParser
{
public:
	CKNCCSParserTool(void);								// 생성자
	~CKNCCSParserTool(void);								// 소멸자

	void	InitializeCmd(void);
	BOOL OnReceiveCommunicateMessage(CPacket* pPack);
	BOOL Get2525NameArr(char* pName, int iSide, int iCategory, int iType);
	void SetWsIdNSide(CCHToKNCCSDlg *pCHToKNCCSDlg);
	
	CCHToKNCCSDlg	 *m_pCHToKNCCSDlg;		// 메인 대화상자 클래스 변수	
	CKNCCSMoveParser *m_pMoveParser;
	CKNCCSSearchParser *m_pSearchParser;
	CKNCCSCombatParser *m_pCombatParser;
	CKNCCSControlParser *m_pControlPaser;
	CKNCCSMunitionParser *m_pMunitionParser;
	CKNCCSoperationsParser *m_pOperationParser;
	CObjectManager *m_pDBManager;

	char* m_ch2525BName;
	int m_iSide;
	int m_iCategory;
	int m_iType;
	USHORT* m_i2525BIndex;
private:
	
protected:

public:

private:

public:

};
