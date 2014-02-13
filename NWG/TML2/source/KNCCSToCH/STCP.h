
/*
  STCP send client for win32

  2009.3.20, kyung, init for TJOS & CHUNGHAE.

*/

#ifndef _STCPLIB_H_
#define _STCPLIB_H_

#ifdef __cplusplus
extern "C"
{
#endif

int STCPSend(const char* szKMTFFileName, const char* szIP, const int nPort );		// 파일 내용 EDX 데이터 전송
int STCPSendBuffer(const char *pKMTF, const char *szIP, const int nPort );			// 버퍼 EDX 데이터 전송

#ifdef __cplusplus
}
#endif

#endif	/* _STCPLIB_H_ */
