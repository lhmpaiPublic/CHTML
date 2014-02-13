#pragma once
// 
// 작성자		:	현진철
// 설  명			:	심볼 생성
// 수정날짜		:	
// 수정내용		:	
//

#ifdef	AFX_EXT_CLASS
	#undef	AFX_EXT_CLASS
	#ifdef	CHWARDBMANAGER_IMPL
	#define	AFX_EXT_CLASS	AFX_CLASS_EXPORT
	#else
		#define	AFX_EXT_CLASS	AFX_CLASS_IMPORT
	#endif
#endif


class CQuery;

//  DB에서 2525B 심볼값 설정을 위한 클래스
class AFX_EXT_CLASS CObjectManager
{
protected:
	CQuery *m_pQry;						// 쿼리 컨트롤 변수
	CString	m_strResult;				// 쿼리 결과 저장용
		
public:
	CObjectManager(void);				// 생성자
	~CObjectManager(void);				// 소멸자
	CObjectManager(CString strFile);	// 생성자

	// 현재 로컬DB에 정의가 되어져 있는 모든 심볼 이름을 불러온다.
	BOOL GetKntdsNameList(vector<CString>* pvtstring);
	// 선택된 KNTDS 심볼파일이름 얻기
	CString GetKntdsName(UINT nSide, UINT nCategory, UINT nType, UINT nSubType,UINT nDamage = 0,UINT nChartColor = 1);
	// 선택된 2525B 심볼 파일 이름 얻기
	CString Get2525BName(UINT nSide, UINT nCategory,UINT nSubType,UINT nDamage = 0,UINT nChartColor = 1);
	// RoleName 얻기
	CString GetRole(CString strRole);
	// 부대크기 얻기
	CString GetUnitSize(CString strUnitSize);
	// 모든 2525 심볼 이름을 배열에 저장하기
	char* GetAll2525Name();
	// 모든 2525 심볼 이름의 인덱스를 배열에 저장하기
	USHORT* GetAll2525Data(int *iSide, int *iCategory, int *iType);
};
