#include "StdAfx.h"
#include ".\ch232data.h"

CDataBase::CDataBase(void)
{
}

CDataBase::~CDataBase(void)
{
	ClearVecStr();
}

void CDataBase::ClearVecStr()
{
	if(m_stdStr.size() > 0)
		m_stdStr.clear();
}

void CDataBase::InputDateTime(char *chTime)
{
	char cTime[16];
    struct    tm tblock;
	__time64_t long_time;
	_time64(&long_time);                /* Get time as long integer. */

	/* converts date/time to a structure */
    _localtime64_s(&tblock, &long_time);
	sprintf_s(cTime, 16, "%04d%02d%02d%02d%02d%02d",	tblock.tm_year + 1900, 
														tblock.tm_mon  + 1,
														tblock.tm_mday,
														tblock.tm_hour,
														tblock.tm_min,
														tblock.tm_sec);
	memcpy(chTime, cTime, 14);
}

CString CDataBase::InputDateTime(void)
{
	CString cTime;
    struct    tm tblock;
	__time64_t long_time;
	_time64(&long_time);                /* Get time as long integer. */

	/* converts date/time to a structure */
    _localtime64_s(&tblock, &long_time);
	cTime.Format("%04d%02d%02d%02d%02d%02d",	tblock.tm_year + 1900, 
												tblock.tm_mon  + 1,
												tblock.tm_mday,
												tblock.tm_hour,
												tblock.tm_min,
												tblock.tm_sec);
	return cTime;
}

void CDataBase::split(std::string& text, std::string separators)
{
	m_stdStr.clear();

	size_t n = text.length();
	size_t start, stop;

	start = text.find_first_not_of(separators);
	while((start >= 0) && (start < n))
	{
		stop = text.find_first_of(separators, start);
		if ((stop < 0) || (stop > n)) stop = n;
		m_stdStr.push_back(text.substr(start, stop - start));
		start = text.find_first_not_of(separators, stop+1);
	}
}

void CDataBase::split(char* text, CString separators)
{
	std::string stdtext = text;
	std::string stdseparators = separators.GetBuffer(0);

	split(stdtext, stdseparators);
}

void CDataBase::replacetext(std::string& strSamiHtml, LPCSTR szsrc, LPCSTR szdest)
{
	std::string strsrc(szsrc);
	UINT upos = strSamiHtml.find_first_of(strsrc);
	while (upos != std::string::npos)
	{
		strSamiHtml.erase( upos, strsrc.size() );
		strSamiHtml.insert( upos, szdest);
		upos = strSamiHtml.find_first_of(strsrc);
	} 
}

CCH232Data1001::CCH232Data1001(void)
{
	memcpy(stC1001.MessgegID, "CHA01001", 8);
}

CCH232Data1001::~CCH232Data1001(void)
{
}

float CCH232Data1001::NotToMeter(float fNot)
{
	return float(fNot * 1852.);
}

float CCH232Data1001::FeetToMeter(float fFeet)
{
	return float(fFeet * 0.3048);
}

CCH232Data0999::CCH232Data0999(void)
{
	memcpy(stC0999.MessgegID, "CHA00999", 8);
}

CCH232Data0999::~CCH232Data0999(void)
{
}


CCH232Data0005::CCH232Data0005(void)
{
	memcpy(stC0005.MessgegID, "CHA00005", 8);
}

CCH232Data0005::~CCH232Data0005(void)
{
}
