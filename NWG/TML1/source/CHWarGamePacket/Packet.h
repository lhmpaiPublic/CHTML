#ifndef _CP_PACKET_H_
#define _CP_PACKET_H_


#ifdef	AFX_EXT_CLASS
	#undef	AFX_EXT_CLASS
	#ifdef	CHWARGAME_PACKET_IMPL
	#define	AFX_EXT_CLASS	AFX_CLASS_EXPORT
	#else
		#define	AFX_EXT_CLASS	AFX_CLASS_IMPORT
	#endif
#endif

#include <vector>
#include <string>
#include <sstream>
#include <iterator>
#include <algorithm>
#include <iostream>

using namespace std;

#include "Order.h"
#include "ItemConst.h"


// 각종 사이즈정의.
#define PKTSIZE_MAX     10240
#define PKT_WS_MAX      6
#define PKT_ORD_MAX     5
#define PKT_TIME_MAX    20
#define PKT_NAMESIZE_MAX 50


// Packet 파싱을 위한 Offset.
#define PKT_OFFSET	4


// 항복번호의 FLAG.
#define ITEM_FLAG	'!'
#define GROUP_FLAG	'^'

// 데이터저장방식.
#define BIG		0x05
#define LITTLE		0x06

// 통제관 구분 코드.
#define CMD_ID          '3'

#define ALL		0xF7F7F7F7	// Broadcast.
#define NOP		0x80808080	// No Use.

//	CLASS IDs.
#define GAME_ENGINE	(0x01000000|NOP)	// Game Engine.
#define AAR_COLT	(0x00000100|NOP)	// 사후분석.
#define CMD_GAME	(0x00000001|NOP)	// 통제관.
#define BLUE_GAME	(0x00000002|NOP)	// 청군.
#define RED_GAME	(0x00000004|NOP)	// 홍군.
#define CTL_GAME	(0x00000008|NOP)	// Game 통제.
#define NMS_SMS		(0x00000010|NOP)	// NMS/SMS. 
#define WITH_CMD    (0x00000200|NOP)    // with 통제관.

//	DEFAULT VALUE.
#define NO_WSID		"------"
#define NO_SIMTIME	0

///////////////////////////////
//	Packet 분석 Class.
///////////////////////////////
class AFX_EXT_CLASS CPacket {

public :
	// 2008.11.11 정광호 추가
	// 파일에 저장을 하는지 여부
	BOOL m_bSaveFile;

	// Packet Mode.
	enum TMode { ORDERED, TIMESTAMPED };

	// Packet Size 적용 및 변환을 위한 공용체.
	typedef union _size_u {
		unsigned short  m_size;
		unsigned char	m_buffer[sizeof(unsigned short)];
	} TSize;

	// Parsing을 위한 Stream Object 정의.
	typedef istream_iterator<string> string_input;


	// 기본 문자열 백터.
	typedef vector<string> TStringVector;
	typedef vector<TStringVector*> TStringVectors;

	// Parsing결과를 항목 별로 저장하기 위한 자료형.
	typedef struct _packet_item_t {
		int			m_key;
		string		m_value;
	} TItem;

	// Group형자료를 저장하기 위한 자료형.
	typedef struct _packet_group_item_t {
		int				m_key;
		TStringVectors	m_value;
	} TGroupItem;


	// class 적용 및 변환을 위한 공용체.
	typedef union _class_u {
		unsigned int	m_class;
		unsigned char	m_buffer[sizeof(unsigned int)];
	} TClass;

	// The Common Header Of The Packet.
	typedef struct _packetHdr {
		TClass			m_src_class;
		char			m_src_wsid[PKT_WS_MAX+1];
		TClass			m_dest_class;
		char			m_dest_wsid[PKT_WS_MAX+1];
		double			m_simtime;
		char			m_ord_code[PKT_ORD_MAX+1];
	} TPacketHdr;


private :

	// 문자열 파싱을 위한 백터.
	vector<string>		m_packet;

	// 파싱된 데이터를 항목별로 저장하기 위한 백터.
	vector<TItem*>		m_items;
	vector<TGroupItem*>	m_group_items;

	// Packet Mode.
	TMode	m_mode;

	// Original Packet.
	char	m_purepacket[PKTSIZE_MAX];

	// Packet Size.
	TSize		m_size;

	// Packet Header.
	TPacketHdr	m_pktHdr;

	// Check Packet.
	bool isPacket();

	// Parse Char String.
	void parseLine(char*);

public :

	// Little & Bing Endian여부 판정.
	static char isEndian();

	// Packet Object안의 관련변수를 초기화 한다.
	void clear();

	// TStringVector를 지운다.
	static void clearTStringVectors(TStringVectors&);

	// Packet을 Broadcast Packet으로 설정한다.
	void setBroadcast(CItemConst::TSide, int, double);

    // Packet을 지정한 WSID로 가게끔 설정한다.
    void setPktToWSID(CItemConst::TSide, int, unsigned int, char*, double);

    // Packet을 지정한 WSID와 함께 통제관으로도 보내게 설정한다.
    void setPktWithCmd(CItemConst::TSide, int, char*, double);



	// 문자열16진수로 된 데이터를 unsigned int로 변환.
	static unsigned int CPacket::convertStrToInt(char*);

protected :

	// 특수 ASCII를 변환.
	void encode(unsigned char*, int, int);
	void encode(unsigned char*, int);
	void encode(unsigned char*);
	
	// 변환된 ASCII를 원래대로 복구.
	void decode(unsigned char*, int, int);
	void decode(unsigned char*, int);
	void decode(unsigned char*);

	// Class의 정보를 이용하여 문자열message의 Header생성.
	int buildPacketHeader(char*);

public :

	// 생성자.
	CPacket();
	// 소멸자
	~CPacket();


	// Source Class 반환.
	unsigned int getSrcClass() { return m_pktHdr.m_src_class.m_class; }
	// Source Class 설정.
	void setSrcClass(unsigned int c_class) { m_pktHdr.m_src_class.m_class = c_class; }

	// Source W/S 반환.
	char *getSrcWSID() { return m_pktHdr.m_src_wsid; }
	// Source W/S 설정.
	void setSrcWSID(char *c_wsid) { strcpy(m_pktHdr.m_src_wsid, c_wsid); }


	// Destination Class 반환.
	unsigned int getDestClass() { return m_pktHdr.m_dest_class.m_class; }
	// Destination Class 설정.
	void setDestClass(unsigned int c_class) { m_pktHdr.m_dest_class.m_class = c_class; }

	// Destination W/S 반환.
	char *getDestWSID() { return m_pktHdr.m_dest_wsid; }
	// Destination W/S 설정.
	void setDestWSID(char *c_wsid) { strcpy(m_pktHdr.m_dest_wsid, c_wsid); }


	// 모의시간 반환.
	void getSimTime(char*);
	double getSimTime() { return m_pktHdr.m_simtime; }
	// 모의시간 설정.
	void setSimTime(double c_simtime) { m_pktHdr.m_simtime=c_simtime; }

	// Packet의 Order Code 반환.
	char* getOrderCodeAsStr() { return &m_pktHdr.m_ord_code[1]; }
	// Packet의 Order Code 설정.
	void setOrderCodeAsStr(char * c_ord) { strcpy(&m_pktHdr.m_ord_code[1], c_ord); }

	// Packet의 Order Code 반환(int).
	int getOrderCode() { return atoi(&m_pktHdr.m_ord_code[1]); }
	// Packet의 Order Code 설정(int).
	void setOrderCode(int c_ord) { sprintf(&m_pktHdr.m_ord_code[1], "%04d", c_ord); }

	// Packet의 Order Code 반환(char).
	char getOrder() { return m_pktHdr.m_ord_code[1]; }
	// Packet의 Order Code 설정(char).
	void setOrder(char c_ord) { m_pktHdr.m_ord_code[1] = c_ord; }


	// Order Code 관련 세분화 조회.
	char getSideAsChar() { return m_pktHdr.m_ord_code[0]; }
	// Order Code 관련 세분화 설정.
	void setSideAsChar(char c_side) { m_pktHdr.m_ord_code[0] = c_side; }

	// 세력구분 반환
	CItemConst::TSide getSide();
	// 세력구분 설정
	void setSide(CItemConst::TSide);

	// Order 반환
	char* getFull() { return &m_pktHdr.m_ord_code[2]; }
	// Order 설정
	void setFull(char *c_full) { strcpy(&m_pktHdr.m_ord_code[2], c_full); }

	// Order 대분류 반환
	char getLarge() { return m_pktHdr.m_ord_code[2]; }
	// Order 대분류 설정
	void setLarge(char c_large) { m_pktHdr.m_ord_code[2] = c_large; }

	// Order 소분류 반환
	char* getSmall() { return &m_pktHdr.m_ord_code[3]; }
	// Order 소분류 설정
	void setSmall(char *c_small) { strcpy(&m_pktHdr.m_ord_code[3], c_small); }

	// Payload조회.
	void getPayload(char*);

	// 전송된 Char.
	char *getPurePacketString() { return m_purepacket; }

	// Packet의 길이.
	int getLength() { return (int)m_size.m_size; }

	// Mode 설정.
	void setMode(TMode c_mode) { m_mode=c_mode; }
	// Mode 반환.
	TMode getMode() { return m_mode; }


	// 파싱결과 조회.
	char *getValueAsStr(COrder::TItemCode);
	long getValueAsLong(COrder::TItemCode);
	int getValueAsInt(COrder::TItemCode);
	double getValueAsDouble(COrder::TItemCode);
	float getValueAsFloat(COrder::TItemCode);
	TStringVectors *getValueAsGroup(COrder::TItemCode);


	// 데이터 추가.
	void setValue(COrder::TItemCode, char*);
	void setValue(COrder::TItemCode, int);
	void setValue(COrder::TItemCode, long);
	void setValue(COrder::TItemCode, float);
	void setValue(COrder::TItemCode, double);
	void setValue(COrder::TItemCode, TStringVectors&);


	// 데이터의 유무판단.
	bool exist(COrder::TItemCode);


	// 문자열Message를 Class안에 파싱처리.
	bool parsePacket(char*);
	bool parseHeader(char*);


	// Packet Object의 정보를 이용하여 문자열 message 생성.
	int buildPacket(char*);
	// Packet Object의 정보를 이용하여 길이 지정 문자열 message 생성.
	int buildPacketWithLength(char*);


	// Message수신할 모듈의 Class ID가 현 Packet의 Class에 속하는가 여부.
	bool inClass(unsigned int c_class) 
	{ return (m_pktHdr.m_dest_class.m_class&c_class)!=(unsigned int)0x00000000; }

    // WSID가 통제관에 속해 있는지 여부.
    bool isCMD(char*);

	// 내용의 화면 출력.
//	virtual void print();

	// Packet 복제.
	CPacket* duplicate();

    // .sav 화일을 읽어서 통제도구로 보냄
    void getCurDir(char*);
};

#endif

