#include "StdAfx.h"
#include ".\ch232data.h"

CDataBase::CDataBase(void)
{
}

CDataBase::~CDataBase(void)
{
}

void CDataBase::InputDateTime(char *chTime)
{
	char cTime[16];
    struct    tm *tblock;
	__time64_t long_time;
	_time64(&long_time);                /* Get time as long integer. */

	/* converts date/time to a structure */
    tblock = _localtime64(&long_time);
	sprintf(cTime, "%04d%02d%02d%02d%02d%02d",	tblock->tm_year + 1900, 
												tblock->tm_mon  + 1,
												tblock->tm_mday,
												tblock->tm_hour,
												tblock->tm_min,
												tblock->tm_sec);
	memcpy(chTime, cTime, 14);
}

CString CDataBase::InputDateTime(void)
{
	CString cTime;
    struct    tm *tblock;
	__time64_t long_time;
	_time64(&long_time);                /* Get time as long integer. */

	/* converts date/time to a structure */
    tblock = _localtime64(&long_time);
	cTime.Format("%04d%02d%02d%02d%02d%02d",	tblock->tm_year + 1900, 
												tblock->tm_mon  + 1,
												tblock->tm_mday,
												tblock->tm_hour,
												tblock->tm_min,
												tblock->tm_sec);
	return cTime;
}

CString CDataBase::InputDateTime(long v_simtime, BOOL bRealTime)
{
	CString cTime;
    struct    tm *tblock;

	/* converts date/time to a structure */
	tblock = localtime((const time_t*)&v_simtime);

	if(v_simtime == 0 || tblock == NULL)
	{
		if(bRealTime)
		{
			cTime = "00000000000000";
		}
		else
		{
			__time64_t long_time64;
			_time64(&long_time64);                /* Get time as long integer. */
			tblock = _localtime64(&long_time64);

			cTime.Format("%04d%02d%02d%02d%02d%02d",	tblock->tm_year + 1900, 
														tblock->tm_mon  + 1,
														tblock->tm_mday,
														tblock->tm_hour,
														tblock->tm_min,
														tblock->tm_sec);
		}
	}
	else
	{
		cTime.Format("%04d%02d%02d%02d%02d%02d",	tblock->tm_year + 1900, 
													tblock->tm_mon  + 1,
													tblock->tm_mday,
													tblock->tm_hour,
													tblock->tm_min,
													tblock->tm_sec);
	}
	return cTime;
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
