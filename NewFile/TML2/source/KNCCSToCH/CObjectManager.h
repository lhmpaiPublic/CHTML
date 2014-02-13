#ifndef COBJECTMANAGER_H
#define COBJECTMANAGER_H

#pragma once
// 
// 작성자		:	현진철
// 설  명			:	심볼 생성
// 수정날짜		:	
// 수정내용		:	
//

class CSpreadSheet;

//  엑셀에서 값 참조를 위한 클래스
class CObjectManager
{
protected:
	// 엑셀 컨트롤 클래스 변수
	CSpreadSheet	*m_pCSS;
	// 청해 유닛 이름 저장
	CStringArray	m_strCHName;
	// KNCCS 유닛 이름 저장
	CStringArray	m_strKNCCSName;
	// 유닛의 종류를 저장
	int				*m_piUnitType;
	// 총 유닛 갯수
	int				m_iItemNum;
		
public:
	// 생성자
	CObjectManager(void);
	// 소멸자
	~CObjectManager(void);

	// 엑셀 파일 오픈
	void Open(CString File, CString SheetOrSeparator, bool Backup = true);
	// 엑셀 파일 닫기
	void Close(void);

	// 청해 유닛 이름 얻기
	void GetCHNameList(CStringArray &pvtstring);
	// 특정 종류의 청해 유닛 이름 얻기
	BOOL GetCHName(int iType, const char* chCHName, char* chName);
	// 특정 종류의 KNCCS 유닛 이름 얻기
	BOOL GetKNCCSName(int iType, const char* chKNCCSName, char* chName);
	// KNCCS 유닛 이름 설정
	void SetKNCCSNameList(void);
	// KNCCS 유닛 종류 설정
	void SetUnitTypeList(void);
};

#endif