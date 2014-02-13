#include "StdAfx.h"
#include ".\baseparser.h"
#include ".\..\CHToKNCCS\ch232data.h"
#include ".\..\CHWarGamePacket\Packet.h"


CBaseParser::CBaseParser(void)
{
	strParsing = "";
}

CBaseParser::~CBaseParser(void)
{
	strParsing = "";
}

char* CBaseParser::Parser1001(	int pid,				//int		PLAT_ID			;	        // 플랫폼 식별자 인덱스 번호(플랫폼별 유니큐한 식별자)	0~99999		
								int cl,					//char		CLASS;   
								int pt,					//char		PLAT_TYPE;
								int pc,					//int	    PLAT_CLASS;
								int pca,				//int	    PLAT_CATE;
								int ps,					//int	    PLAT_STYL;
								double sp,				//float		SPEED			;	        // 속력	34.557235	단위 m/s	
								double co,				//float		COURSE			;	        // 침로(도)진북기준	316.399994		
								double lo,				//float		LONGITUDE	 	;	        // 기동 목표 좌표 (경도)	127.38282		
								double la,				//float		LATITUDE	 	;	        // 기동 목표 좌표 (위도)	37.068008		
								int pb,					//int	    PLAT_BEHV	 	;	        // 플랫폼 태세		코드, 코드명 추가	
								int pp,					//int	    PLAT_PWR	  	;	        // 전투력(%)	0~100		
								int ev,					//int	    ENV_VALUE	 	;	        // MOPP 단계	0~4단계	코드, 코드명 추가	
								double al,				//float		ALTITUDE	 	;	        // 심도(도)(feet) -> m(미터로 변환)	"함정:없음, 잠수함 :심도, 항공기 : 고도"	단뒤 m(미터)	
								int bcr,				//int	    BAT_CHRG_RATE	;	        // 유류량(%)	"함정: 유류잔량(L), 잠수함 : 베터리 충전량(%), 항공기: 유류잔량(L)"		
								char ds[15],			//char		DDDS_Symbol	[15];		    // 군대부호 심볼		
								int nl,					//int		iNameLen;
								char* pa)				//char		*PAT_NAME;
{
//////////////////////////////////////////////////// 미사일을 비행기처럼 처리하기 위한 꽁수 /////////////////////////////////////////////////////////////////
	if(pt == 17) 
		pt = 3;
//////////////////////////////////////////////////// 2009.04.14 정광호 /////////////////////////////////////////////////////////////////

	sp = NotToMeter(sp);
	if(pt==2 || pt == 3)
		al = FeetToMeter(al);

	CDataBase CData;
	char dscopy[16];
	memcpy(dscopy, ds, 15); dscopy[15] = '\0';
	long lsimtime = (long)m_pPacket->getSimTime();
	strParser.Format("%s/%s/%s/%d/%s/%d/%d/%d/%d/%d/%f/%f/%f/%f/%d/%d/%d/%f/%d/%s//", M_CHA00001, M_CHA00001, CData.InputDateTime(lsimtime, TRUE), pid, pa, cl, pt, pc, pca, ps, sp, co, lo, la, pb, pp, ev, al, bcr, dscopy);
	return (LPSTR)(LPCSTR)strParser;
}

char* CBaseParser::Parser0999(int pid, char* pa)
{
	CDataBase CData;
	strParser.Format("%s/%s/%s/%d/%s//", M_CHA00999, M_CHA00999, CData.InputDateTime((long)m_pPacket->getSimTime()), pid, pa);

	return (LPSTR)(LPCSTR)strParser;
}

char* CBaseParser::Parser0005(char cs)
{
	CDataBase CData;
	strParser.Format("%s/%s/%s/%d/%c//", M_CHA00005, M_CHA00005, CData.InputDateTime(), cs);

	return (LPSTR)(LPCSTR)strParser;
}

CString CBaseParser::GetTime(void)
{
	CString strTime;
	strTime.Format("%04d-%02d-%02d   %02d:%02d:%02d",m_strTime.GetYear(),m_strTime.GetMonth(),m_strTime.GetDay(),m_strTime.GetHour(),m_strTime.GetMinute(),m_strTime.GetSecond());
	return strTime;
}

// 위도 또는 경도 하나씩 넣는다.
CString CBaseParser::CalcDegree(double dLat_dLon, int iao)
{
	CString Degree;
	int Deg,Min,Sec;// 도 , 분 , 초;

	Deg = (int)dLat_dLon;
	Min = (int)((dLat_dLon-Deg)*60);
	Sec = (int)((((dLat_dLon-Deg)*60) - Min)*60);
	
	if(iao == 3)
		Degree.Format("%2d-%02d-%02d",Deg,Min,Sec);
	else
	{
		if(iao == 1)	Degree.Format("%02d%02d%02d",Deg,Min,Sec);
		else			Degree.Format("%03d%02d%02d",Deg,Min,Sec);
	}
	return Degree;
}

void CBaseParser::WriteErr_Log(CString Msg)
{
	//에러 로그를 남기기 시작.
	FILE* file = fopen(".\\log\\Err_Log.txt","a+");

	char pData[10000];
	memset(pData,0,sizeof(pData));
	m_pPacket->buildPacket(pData);

	fprintf(file,"%s",pData);

	fprintf(file,"\r\n%s\r\n",((LPSTR)(LPCTSTR)Msg));
	AfxMessageBox(Msg);
	fclose(file);
}

double CBaseParser::NotToMeter(double fNot)
{
//	stC1001.stC001.SPEED = float(fNot * 1852.);
	return (fNot * 1.852) / 3.6;
}

double CBaseParser::FeetToMeter(double fFeet)
{
//	stC1001.stC001.ALTITUDE = float(fFeet * 0.3048);
	return double(fFeet * 0.3048);
}

void CBaseParser::InitXml(char* m_nIdx)
{
	int iOder = 0;
	char cOder[6];
	memcpy(cOder, m_nIdx+3, 5); cOder[5] = '\0';
	iOder = atoi(cOder);

	if(iOder < 10000)
		strParsing.Format("%s/%d/", m_nIdx,iOder);
	else
		strParsing.Format("%s/", m_nIdx);
}

void CBaseParser::CloseXmL()
{
	strParsing.Append("//");
}

//	줄바꿈 문자 추가
void CBaseParser::AddReportBr()
{
	strParsing.Append(NEWLINECHAR);
	strParsing.Append(NEWLINECHAR);
}
//	선 추가
void CBaseParser::AddReportHr()
{
	strParsing.Append("----------------------------------");
	strParsing.Append(NEWLINECHAR);
}
//	"ConFidenCial" 추가
void CBaseParser::AddReportHead()
{
	strParsing.Append(NEWLINECHAR);
}
//	시간 추가
void CBaseParser::AddReportDate(CString value)
{
	CString Tmp;
	Tmp.Format("%s", value);
	Tmp.Append(NEWLINECHAR);
	strParsing.Append(Tmp);
}
//	보고서 제목 추가
void CBaseParser::AddReportTitle(CString value)
{
	CString Tmp;
	Tmp.Format("%s", value);
	Tmp.Append(NEWLINECHAR);
	strParsing.Append(Tmp);
}
//	중간 제목 추가..
void CBaseParser::AddContentTitle(CString value)
{
	CString Tmp;
	Tmp.Format("  %s", value);
	Tmp.Append(NEWLINECHAR);
	strParsing.Append(Tmp);
}
//  보고서 내용 추가
void CBaseParser::AddContent(CString value)
{
	CString Tmp;
	Tmp.Format("%s", value);
	Tmp.Append(NEWLINECHAR);
	strParsing.Append(Tmp);
}
//  보고서 내용 추가
void CBaseParser::AddSubContent(CString value)
{
	CString Tmp;
	Tmp.Format("  %s", value);
	Tmp.Append(NEWLINECHAR);
	strParsing.Append(Tmp);
}

void CBaseParser::WriteXml(CString value)
{
	strParsing.Append(value);
}

// 영문명으로 받은 이름을 한글/영문 으로 반환한다.
CString CBaseParser::FindBaseName(const char *value)
{
	CString strReturn;

	strReturn.Format("%s", value);
	strReturn.Replace("/", "\\/");
    return strReturn;
}