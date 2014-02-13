#include "StdAfx.h"
#include ".\CSpreadSheet.h"
#include ".\cobjectmanager.h"
#include ".\XLEzAutomation.h"

CObjectManager::CObjectManager(void)
{
	m_piUnitType = NULL;
	m_pCSS = new CSpreadSheet;
	m_iItemNum = 0;
}

CObjectManager::~CObjectManager(void)
{
	if(m_pCSS) delete m_pCSS;
	if(m_piUnitType) delete [] m_piUnitType;
	if(m_strCHName.GetSize() > 0) m_strCHName.RemoveAll();
	if(m_strKNCCSName.GetSize() > 0) m_strKNCCSName.RemoveAll();
}

void CObjectManager::Open(CString File, CString SheetOrSeparator, bool Backup)
{
	if(m_pCSS)
		m_pCSS->Connect(File, SheetOrSeparator, Backup);
}

void CObjectManager::Close(void)
{
	delete m_pCSS;
	m_pCSS = NULL;
}

// 엑셀의 Column정보를 읽어 온다.
void CObjectManager::GetCHNameList(CStringArray &pvtstring)
{
	m_pCSS->ReadColumn(pvtstring, "B");
}

BOOL CObjectManager::GetKNCCSName(int iType, const char* chCHName, char* chName)
{
	BOOL bFind = FALSE;
	if(iType !=0)
	{
		for(int i=0; i<m_iItemNum; i++)
		{
			if(m_piUnitType[i] == iType)
			{
				if(strcmp(chCHName, (LPSTR)(LPCSTR)m_strCHName[i]) == 0)
				{
					strcpy_s(chName, 7, (LPSTR)(LPCSTR)m_strKNCCSName[i]);
					bFind = TRUE;
					break;
				}
			}
		}
	}
	else
	{
		for(int i=0; i<m_iItemNum; i++)
		{
			if(strcmp(chCHName, (LPSTR)(LPCSTR)m_strCHName[i]) == 0)
			{
				strcpy_s(chName, 7, (LPSTR)(LPCSTR)m_strKNCCSName[i]);
				bFind = TRUE;
				break;
			}
		}
	}
	return bFind;
}

BOOL CObjectManager::GetCHName(int iType, const char* chKNCCSName, char* chName)
{
	BOOL bFind = FALSE;
	for(int i=0; i<m_iItemNum; i++)
	{
		if(m_piUnitType[i] == iType)
		{
			if(strcmp(chKNCCSName, (LPSTR)(LPCSTR)m_strKNCCSName[i]) == 0)
			{
				strcpy_s(chName, m_strCHName[i].GetLength(), (LPSTR)(LPCSTR)m_strCHName[i]);
				bFind = TRUE;
				break;
			}
		}
	}
	return bFind;
}

void CObjectManager::SetKNCCSNameList(void)
{
	m_pCSS->ReadColumn(m_strCHName, "A");
	m_pCSS->ReadColumn(m_strKNCCSName, "F");

	CString strTmp, strTmp2;
	m_pCSS->ReadCell(strTmp, "A");
	m_pCSS->ReadCell(strTmp2, "F");
	if(strTmp.CompareNoCase("장비명") == -1 || strTmp2.CompareNoCase("KNCCS NAME") == -1)
	{
		AfxMessageBox("엑셀 파일내 자료가 정확하지 않습니다.\n확인 후 재 실행 해 주세요.", MB_ICONINFORMATION);
		return;
	}
}

void CObjectManager::SetUnitTypeList(void)
{
	CStringArray string;

	m_pCSS->ReadColumn(string, "D");

	m_iItemNum = (int)string.GetSize();
	if(m_iItemNum > 0)
	{
		m_piUnitType = new int[m_iItemNum];
		for(int i=0; i<m_iItemNum; i++)
			m_piUnitType[i] = atoi(string[i]);
	}
}


