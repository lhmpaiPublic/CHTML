// stdafx.h : 잘 변경되지 않고 자주 사용하는
// 표준 시스템 포함 파일 및 프로젝트 관련 포함 파일이 
// 들어 있는 포함 파일입니다.

#pragma once

//#define _AFXDLL

#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN		// Windows 헤더에서 거의 사용되지 않는 내용을 제외시킵니다.
#endif

// 아래 지정된 플랫폼보다 우선하는 플랫폼을 대상으로 하는 경우 다음 정의를 수정하십시오.
// 다른 플랫폼에 사용되는 해당 값의 최신 정보는 MSDN을 참조하십시오.
#ifndef WINVER				// Windows 95 및 Windows NT 4 이후 버전에서만 기능을 사용할 수 있습니다.
#define WINVER 0x0400		// Windows 98과 Windows 2000 이후 버전에 맞도록 적합한 값으로 변경해 주십시오.
#endif

#ifndef _WIN32_WINNT		// Windows NT 4 이후 버전에서만 기능을 사용할 수 있습니다.
#define _WIN32_WINNT 0x0400		// Windows 98과 Windows 2000 이후 버전에 맞도록 적합한 값으로 변경해 주십시오.
#endif						

#ifndef _WIN32_WINDOWS		// Windows 98 이후 버전에서만 기능을 사용할 수 있습니다.
#define _WIN32_WINDOWS 0x0410 // Windows Me 이후 버전에 맞도록 적합한 값으로 변경해 주십시오.
#endif

#ifndef _WIN32_IE			// IE 4.0 이후 버전에서만 기능을 사용할 수 있습니다.
#define _WIN32_IE 0x0400	// IE 5.0 이후 버전에 맞도록 적합한 값으로 변경해 주십시오.
#endif

#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS	// 일부 CString 생성자는 명시적으로 선언됩니다.

// MFC의 공통 부분과 무시 가능한 경고 메시지에 대한 숨기기를 해제합니다.
#define _AFX_ALL_WARNINGS

#include <afxwin.h>         // MFC 핵심 및 표준 구성 요소
#include <afxext.h>         // MFC 익스텐션
#include <afxdisp.h>        // MFC 자동화 클래스

#include <afxdtctl.h>		// Internet Explorer 4 공용 컨트롤에 대한 MFC 지원
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// Windows 공용 컨트롤에 대한 MFC 지원
#endif // _AFX_NO_AFXCMN_SUPPORT

#include <afxsock.h>		// MFC 소켓 익스텐션

#include <vector>
#include <string>
#include <list>
#include <sstream>
#include <iterator>
#include <algorithm>
#include <map>
#include <afxdhtml.h>

#include ".\..\KNCCSToCH\CommDef.h"
#include ".\include\ItemConst.h"
#include ".\include\Order.h"

using namespace std;

// rs232모아서 보내기
#define _ADDSENDMODE
// 활성시 유닛 리스트 보내기
#define B_LIST_SEND
// 활성시 로그 남기기
#define B_LOG_WRITE
// EDX모아 보내기
#define B_EDX_ADDSENDMODE

// 유닛 리스트 클리어 테스트
//#define B_LIST_CLEAR_TEST

#define	NULL_LIST		9

#define ID_CHECK_TCP		ID_CUSTOM+1
#define ID_CHECK_232		ID_CUSTOM+2
#define ID_COMMUNICATE		32789
#define ID_COMMUNICATE232	ID_COMMUNICATE+1
#define ID_TIMER			ID_CUSTOM+10

#define EXCEL_NAME			".\\청해이름.xls"
#define MAX_UNITNUM			4
#define UNIT_SHIP			0
#define UNIT_SUBMARINE		1
#define UNIT_AIRCRAFT		2
#define UNIT_MISSILE		3

#define BUTTON_TCP		0
#define BUTTON_232		1
#define STATE_OFF		0
#define STATE_CONN		1
#define STATE_ON		2

#define DEG_NOR		(((double)0x7fffffff + 1) / 180)
