#include "StdAfx.h"
#include ".\cobjectmanager.h"
#include ".\cdatabasemanager.h"

CObjectManager::CObjectManager(void)
{
	m_pQry = new CQuery;

	m_pQry->Connect(1,DEV_DBPATH);
}

CObjectManager::CObjectManager(CString strFile)
{
	m_pQry = new CQuery;

	m_pQry->Connect(1, (LPSTR)(LPCSTR)strFile);
}

CObjectManager::~CObjectManager(void)
{
	delete m_pQry;
}

// 현재 로컬DB에 정의가 되어져 있는 모든 KNTDS 이름을 불러온다.
BOOL CObjectManager::GetKntdsNameList(vector<CString>* pvtstring)
{
	CString tmp;
	char temp[255];
	vector<CString>::iterator str_it;
	
	if(!m_pQry->Exec("select SYMBOLNAME from TStrObjectName"))
	{
		m_pQry->Clear();
		return 0;	
	}
	
	while (m_pQry->Fetch()!=SQL_NO_DATA)
	{
		m_pQry->GetStr("SYMBOLNAME",temp);
		tmp.Format("%s",temp);
		memset(temp,0,255);
		str_it = ::find(pvtstring->begin(),pvtstring->end(),tmp);
		if(str_it == pvtstring->end())
            pvtstring->push_back(tmp);
	}
	m_pQry->Clear();
	return 0;
}


CString CObjectManager::GetKntdsName(UINT nSide, UINT nCategory, UINT nType, UINT nSubType,UINT nDamage,UINT nChartColor)
{
	CString Sql;
	m_strResult = "";

	Sql.Format("Select SYMBOLNAME from TStrObjectName where SIDE = %d and CATE = %d and TYPE = %d and DAMAGE = %d and CHARTCOLOR = %d"
		,nSide,nCategory,nSubType,nDamage,nChartColor);

	if(!m_pQry->Exec(Sql))
	{
		m_pQry->Clear();
		return "";	
	}

	m_pQry->Fetch();

	char tmp[255];

	m_pQry->GetStr("SYMBOLNAME",tmp);

	m_strResult.Format("%s",tmp);
	
	m_pQry->Clear();
	
	return m_strResult;
}

CString CObjectManager::Get2525BName(UINT nSide, UINT nCategory,UINT nSubType,UINT nDamage,UINT nChartColor)
{
	CString Sql;
	m_strResult = "";

	Sql.Format("Select NAME2525B from TStrObjectName where SIDE = %d and CATE = %d and TYPE = %d "
		,nSide,nCategory,nSubType);

	if(!m_pQry->Exec(Sql))
	{
		m_pQry->Clear();
		return "GFOPEP---------";			//아군 생존자 심볼이면 오류!!
	}

	//혹 2개 이상의 값이 있더라도 1개만 있으면 된다..
	if( m_pQry->Fetch() == SQL_NO_DATA)
	{
		m_pQry->Clear();
		return "GFOPEP---------";			//아군 생존자 심볼이면 오류!!
	}

	char tmp[255];

	m_pQry->GetStr("NAME2525B",tmp);

	m_strResult.Format("%s",tmp);
	
	m_pQry->Clear();
	
	return m_strResult;
}

USHORT* CObjectManager::GetAll2525Data(int *pSide, int *pCategory, int *pType)
{
	CString Sql;
	int iSide, iCategory, iType;
	int iCSide, iCCategory, iCType;
	UINT uiSzie;
	USHORT *p2525Name;

	Sql.Format("SELECT Max(SIDE), Max(CATE), Max(TYPE) FROM TStrObjectName");
	if(!m_pQry->Exec(Sql))
	{
		m_pQry->Clear();
		return NULL;
	}
	m_pQry->Fetch();
	iSide = m_pQry->GetInt(1) + 1;
	iCategory = m_pQry->GetInt(2) + 1;
	iType = m_pQry->GetInt(3) + 1;
	m_pQry->Clear();

	uiSzie = iSide * iCategory * iType;
	*pSide = iSide;
	*pCategory = iCategory;
	*pType = iType;
	p2525Name = (USHORT*)GlobalAlloc(GMEM_FIXED|GMEM_ZEROINIT, uiSzie*sizeof(USHORT));

	if(p2525Name == NULL) return NULL;

	Sql.Format("SELECT SIDE, CATE, TYPE, NAME2525B FROM TStrObjectName GROUP BY SIDE, CATE, TYPE, NAME2525B");
	if(!m_pQry->Exec(Sql))
	{
		m_pQry->Clear();
		return NULL;
	}

	int i = 1;
	while(m_pQry->Fetch()!=SQL_NO_DATA)
	{
		iCSide = m_pQry->GetInt("SIDE");
		iCCategory = m_pQry->GetInt("CATE");
		iCType = m_pQry->GetInt("TYPE");
		*(p2525Name + iCSide*iCategory*iType + iCCategory*iType + iCType) = i++;
	}
	m_pQry->Clear();

	return p2525Name;
}

char* CObjectManager::GetAll2525Name()
{
	CString Sql;
	char *p2525Name;
	char tmp[255];
	int i = 1;

	Sql.Format("SELECT SIDE, CATE, TYPE, NAME2525B FROM TStrObjectName GROUP BY SIDE, CATE, TYPE, NAME2525B");
	if(!m_pQry->Exec(Sql))
	{
		m_pQry->Clear();
		return NULL;
	}

	while(m_pQry->Fetch()!=SQL_NO_DATA)
	{
		i++;
	}
	m_pQry->Clear();

	Sql.Format("SELECT SIDE, CATE, TYPE, NAME2525B FROM TStrObjectName GROUP BY SIDE, CATE, TYPE, NAME2525B");
	if(!m_pQry->Exec(Sql))
	{
		m_pQry->Clear();
		return NULL;
	}

	p2525Name = (char*)GlobalAlloc(GMEM_FIXED|GMEM_ZEROINIT, i*sizeof(char)*15);
	if(p2525Name == NULL)
		return NULL;

	i = 1;
	int j, k;
	while(m_pQry->Fetch()!=SQL_NO_DATA)
	{
		k = i*15;
		m_pQry->GetStr("NAME2525B", tmp);
		memcpy(p2525Name + k, tmp, 15);
		for(j=10; j<15; j++)
			if(*(p2525Name + k+j) == '_')
				*(p2525Name + k+j) = '-'; // KNCCS 심볼 규칙에 의해 '-'을 '_'로 수정 -> 빌드1에만 적용 빌드 2에선 수정 없어짐
		i++;
	}
	m_pQry->Clear();

	return p2525Name;
}

// RoleName 얻기
CString CObjectManager::GetRole(CString strRole)
{
	return CString();
}

// 부대크기 얻기
CString CObjectManager::GetUnitSize(CString strUnitSize)
{
	return CString();
}

