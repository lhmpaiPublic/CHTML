#include "stdafx.h"
#include "Packet.h"
//
//#ifdef _LINUX
//	#include <time.h>
//#else
//	#include <sys/time.h>
//#endif


// 생성자.
CPacket::CPacket()
{
	// 2008.11.11 정광호 추가
	m_bSaveFile = false;

	// initialize Packet.
	memset(&m_pktHdr, 0x00, sizeof(TPacketHdr));

	// Initialize Class.
	m_pktHdr.m_src_class.m_class = (unsigned int)NOP;
	m_pktHdr.m_dest_class.m_class = (unsigned int)NOP;

	// Initialize WSID.
	strcpy(m_pktHdr.m_src_wsid, NO_WSID);
	strcpy(m_pktHdr.m_dest_wsid, NO_WSID);
	m_pktHdr.m_simtime = NO_SIMTIME;

	// Initialize Order Code.
	setSide(CItemConst::GREEN);

	// Mode Initialization.
	m_mode = ORDERED;

	// Initialize ETC.
	memset((void*)m_purepacket, 0x00, PKTSIZE_MAX);
	memset((void*)&m_size, 0x00, sizeof(TSize));
}


// 파괴자.
CPacket::~CPacket()
{
	clear();
}

void
CPacket::clear()
{
	// Parsing을 위해서 생성된 임시 데이터 삭제.
	for(int v_index=0; v_index<(int)m_items.size(); v_index++) 
		delete m_items[v_index];

	// Parsing을 위해서 생성된 임시 데이터 삭제.
	for(int v_index=0; v_index<(int)m_group_items.size(); v_index++) {
		clearTStringVectors(m_group_items[v_index]->m_value);
		delete m_group_items[v_index];
	}

	m_items.clear();
	m_group_items.clear();
	m_packet.clear();

	return;
}

// TStringVector의 내용을 지운다.	//이석용 일부 순환 로직 => CPacket::clear() 호출
void
CPacket::clearTStringVectors(TStringVectors &v_sv)
{
	int tmp = (int)v_sv.size();
	for(int v_index=0; v_index<(int)v_sv.size(); v_index++) {
		v_sv[v_index]->clear();
		delete v_sv[v_index];
	}
	v_sv.clear();

	return;
}

// Packet을 Broadcast Packet으로 설정한다.
void
CPacket::setBroadcast(CItemConst::TSide c_side, int c_ordercode, double c_simtime)
{
	// Packet Header 설정.
	setSrcClass((unsigned int)NOP);
	setSrcWSID((char*)NO_WSID);
	setDestClass((unsigned int)ALL);
	setDestWSID((char*)NO_WSID);

	// AAR을 위한 모의시간 설정.
	setSimTime(c_simtime);
	
	// 명령코드부 설정.
	setSide(c_side);
	setOrderCode(c_ordercode);

	return;
}

// Packet을 지정한 WSID로 전송하게 설정한다.
void
CPacket::setPktToWSID(CItemConst::TSide c_side, int c_ordercode, unsigned int c_DClass, char *c_WSID, double c_simtime)
{
    // Packet Header 설정.
    setSrcClass((unsigned int)NOP);
    setSrcWSID((char*)NO_WSID);
    setDestClass(c_DClass);
    setDestWSID(c_WSID);

    // AAR을 위한 모의시간 설정.
    setSimTime(c_simtime);

    // 명령코드부 설정.
    setSide(c_side);
    setOrderCode(c_ordercode);

    return;
}

// Packet을 지정한 WSID와 통제관 으로도  전송하게 설정한다.
void
CPacket::setPktWithCmd(CItemConst::TSide c_side, int c_ordercode, char *c_WSID,double c_simtime)
{
    // Packet Header 설정.
    setSrcClass((unsigned int)NOP);
    setSrcWSID((char*)NO_WSID);
    setDestClass(WITH_CMD);
    setDestWSID(c_WSID);

    // AAR을 위한 모의시간 설정.
    setSimTime(c_simtime);

    // 명령코드부 설정.
    setSide(c_side);
    setOrderCode(c_ordercode);

    return;
}


// BigEndian & Little Endian 결정.
char
CPacket::isEndian()
{
	// 시험 데이터 설정.
	TSize	v_size;
	memset(&v_size, 0x00, sizeof(TSize));
	v_size.m_size = 0x0102;

	char v_return = BIG;

	if (v_size.m_buffer[0]==0x02 && 
		v_size.m_buffer[1]==0x01)
			v_return = LITTLE;

	return v_return;
}


// 문자열로 전달된 Packet을 Vector로 저장.	//이석용 순환 로직
void
CPacket::parseLine(char *c_line)
{
	m_packet.clear();
	istringstream is(c_line);
	copy(string_input(is), string_input(), back_inserter(m_packet));
	return;
}


// 특수문자로 인식되는 ASCII를 안전한 ASCII로 변환.
void
CPacket::encode(unsigned char *c_src, int c_from, int c_to)
{
	for(int v_index=c_from; v_index<c_to; v_index++) {
		if(c_src[v_index]>=0x09 && c_src[v_index]<=0x0D) 
			c_src[v_index]=c_src[v_index]+0x78;
	}
	return;
}

void
CPacket::encode(unsigned char *c_src, int c_to)
{
	encode(c_src, 0, c_to);
}

void
CPacket::encode(unsigned char *c_src)
{
	encode(c_src, 0, (int)strlen((char*)c_src));
}


// Encode된 ASCII를 다시 원래대로 복원.
void
CPacket::decode(unsigned char *c_src, int c_from, int c_to)
{
	for(int v_index=c_from; v_index<c_to; v_index++) {
		if(c_src[v_index]>=0x81 && c_src[v_index]<=0x85) 
			c_src[v_index]=c_src[v_index]-0x78;
	}
	return;
}

void
CPacket::decode(unsigned char *c_src, int c_to)
{
	decode(c_src, 0, c_to);
}

void
CPacket::decode(unsigned char *c_src)
{
	decode(c_src, 0,(int) strlen((char*)c_src));
}


// 문자열16진수로 된 데이터를 unsigned int로 변환.
unsigned int
CPacket::convertStrToInt(char *c_class)
{
	if(strlen(c_class)<(sizeof(TClass)*2)) return 0x80808080;

	TClass v_class;
	memset(&v_class, 0x00, sizeof(TClass));

	char v_temp[sizeof(TClass)+1];
	for(int v_index=0; v_index<sizeof(TClass); v_index++) {
		memset(v_temp, 0x00, sizeof(TClass)+1);
		memcpy(v_temp, &c_class[v_index*2], 2);
		v_class.m_buffer[sizeof(TClass)-1-v_index] = (unsigned char)strtol(v_temp, (char **)NULL, 16);
	}

	return v_class.m_class;
}


// Parsing결과를 통해 올바른 Packet인가의 여부를 결정.
bool
CPacket::isPacket()
{
	return true;
}


// 문자열로 된 Packet을 Pakcet Object로 분석/저장 (Parsing).//이석용 순환 로직
bool
CPacket::parsePacket(char *c_packet)	
{
	// Parsing Vector의 초기화.
	clear();

//cout << "[CPacket::DEBUG] #1" << endl;

	// encode Packet.
	// encode((unsigned char*)c_packet, 27);

	// parse Packet.
	parseLine(c_packet);

//cout << "[CPacket::DEBUG] #2" << endl;

	// 올바른 Packet인가의 여부를 판단.
	//if(!isPacket()) return false;

	// Packet의 Header Part를 분석.
	memset(&m_pktHdr, 0x00, sizeof(TPacketHdr));

//cout << "[CPacket::DEBUG] #3" << endl;

	// Packet을 분석하기 위해 DECODE함.
	unsigned char v_hdr[PKTSIZE_MAX];
	memset(v_hdr, 0x00, PKTSIZE_MAX);

//cout << "[CPacket::DEBUG] #4" << endl;
	strcpy((char*)v_hdr, (char*)m_packet[0].c_str());

//cout << "[CPacket::DEBUG] #4-1" << endl;
	//decode(v_hdr);   <----- WITH_CMD 만들면서 주석처리 했다.
	//encode((unsigned char*)c_packet, 20);
//cout << "[CPacket::DEBUG] #4-2" << endl;

	// Source의 Class Code, WSID.
	memcpy(m_pktHdr.m_src_class.m_buffer, &v_hdr[0], sizeof(unsigned int));
	int v_index = sizeof(unsigned int);
	memcpy(m_pktHdr.m_src_wsid, &m_packet[0][v_index], PKT_WS_MAX);

//cout << "[CPacket::DEBUG] #5 v_index : " << v_index << endl;

	// Destination의 Class Code, WSID.
	v_index += PKT_WS_MAX;
	memcpy(m_pktHdr.m_dest_class.m_buffer, &v_hdr[v_index], sizeof(unsigned int));
//cout << "[CPacket::DEBUG] #6 v_index : " << v_index << endl;

	v_index += sizeof(unsigned int);
	memcpy(m_pktHdr.m_dest_wsid, &m_packet[0][v_index], PKT_WS_MAX);
//cout << "[CPacket::DEBUG] #7 v_index : " << v_index << endl;

	// Simulation Time, Order Code.
	m_pktHdr.m_simtime = atof(m_packet[1].c_str());
	strcpy(m_pktHdr.m_ord_code, m_packet[2].c_str());

	// 실질적으로 데이터가 시작되는 위치.
	for(int v_index=(int)PKT_OFFSET; v_index<(int)m_packet.size();  ) {
	
		// 항목코드, 데이터 여부를 판단.
		switch(m_packet[v_index].c_str()[0]) {
		
		case ITEM_FLAG :	// 일반 데이터.
			{
				TItem *v_new = new TItem;
				v_new->m_key = atoi(&m_packet[v_index++].c_str()[1]);
				v_new->m_value = m_packet[v_index];

				// Storage에 추가.
				m_items.push_back(v_new);

				break;
			}

		case GROUP_FLAG :	// 그룹데이터.
			{
				TGroupItem *v_new = new TGroupItem; 
				v_new->m_key = atoi(&m_packet[v_index++].c_str()[1]);
				int v_num_of_data = atoi(m_packet[v_index++].c_str());
				int pklen = (int)m_packet.size();

				// 그룹데이터 추가.
				for(int v_ix=0; v_ix<v_num_of_data; v_ix++) {
					TStringVector *v_coord = new TStringVector;
	         		int v_num_of_item = atoi(m_packet[v_index++].c_str());
					for(int v_iz=0; v_iz<v_num_of_item; v_iz++)
					{
//						TRACE("pklen = %d, v_index=%d, m_packet=%s\n", pklen, v_index, m_packet[v_index].c_str());
//						if(pklen > v_index)
							v_coord->push_back(m_packet[v_index++]);
//						else
//							v_index++;
					}

					// Storage추가.
					v_new->m_value.push_back(v_coord);
				}
				m_group_items.push_back(v_new);

				break;
			}

		default :	// 기본.
			{
				v_index++;
				break;
			}
		}

	}

//cout << "[CPacket::DEBUG] #8";

	// 원천 Packet을 저장.
	strcpy(m_purepacket, c_packet);
	m_size.m_size = (UINT)strlen(m_purepacket);

//cout << "[CPacket::DEBUG] #9";

	// 2008.11.11 정광호 추가
//	if(m_bSaveFile)	print();

	return true;
}

bool
CPacket::parseHeader(char *c_packet)
{
	// parseLine 하지 않으므로 m_packet 벡터에 space를 기준으로 나눈 값들은 저장되지 않고 헤더정보를 파싱한다.
 
 	// Source의 Class Code.
	int v_index = sizeof(unsigned int);
	memcpy(m_pktHdr.m_src_class.m_buffer, &c_packet[0], v_index);

	//Source WSID.
	memcpy(m_pktHdr.m_src_wsid, &c_packet[v_index], PKT_WS_MAX);

	// Destination의 Class Code.
	v_index += PKT_WS_MAX;
	memcpy(m_pktHdr.m_dest_class.m_buffer, &c_packet[v_index], sizeof(unsigned int));

	// Destination의 WSID
	v_index += sizeof(unsigned int);
	memcpy(m_pktHdr.m_dest_wsid, &c_packet[v_index], PKT_WS_MAX);

	v_index += PKT_WS_MAX+1; // +1은 space때문

	int simtimeSize =0;
	if( c_packet[ v_index + 17 ] == ' ' )                                                     //   ]]]] ...... ]]]] ...... ? 39431 d.dddddd { !1234 #@{
	{
		simtimeSize = 17;   // 모의시간이 dddddddddd.dddddd 일때 
	}
	else if( c_packet[ v_index + 8 ] == ' ' )
	{
		simtimeSize =  8;  // 모의시간 0.000000 일때
	}
	else
	{
		int v_i =0;
		while(1)
		{
			if( c_packet[ v_index + v_i ] == ' ' )
			{
			  simtimeSize = v_i; 	// 모의시간이 위쪽 두개와 자리수가 틀릴경우 하나씩 탐색.
              break;
			}
			v_i++;
		}

	}

	char tempTime[30];
	memset(tempTime,0x00,30);
	memcpy(tempTime, &c_packet[v_index], simtimeSize);
	// Simulation Time, Order Code.
	m_pktHdr.m_simtime = atof(tempTime);

	v_index += simtimeSize + 1;
	strncpy(m_pktHdr.m_ord_code, &c_packet[v_index], 5);  // ordercode 5자리

	return true;
}

// 객체내용을 이용하여 Packet의 Header를 문자열로 생성.
int
CPacket::buildPacketHeader(char *c_pkt)
{
	//////////////////////////////////////////////////////////
	//	Build Packet Header. 
	//
	//	[SourceClass_SourceWS_DestinationClass_DestinationWS]
	//	[Simulation_Time]
	//	[Order_Code]
	//////////////////////////////////////////////////////////

	// Class Part.
	memcpy(c_pkt, m_pktHdr.m_src_class.m_buffer, sizeof(TClass));
//cout << "* m_pktHdr.m_src_class.m_buffer : " << m_pktHdr.m_src_class.m_buffer << endl;

	int v_index = sizeof(TClass);
	memcpy(&c_pkt[v_index], getSrcWSID(), PKT_WS_MAX);

//cout << "* v_index : " << v_index << endl;

	v_index += PKT_WS_MAX;
	memcpy(&c_pkt[v_index], m_pktHdr.m_dest_class.m_buffer, sizeof(TClass));

//cout << "* m_pktHdr.m_dest_class.m_buffer : " << m_pktHdr.m_dest_class.m_buffer << endl;
//cout << "* v_index : " << v_index << endl;
	v_index += sizeof(TClass);
	memcpy(&c_pkt[v_index], getDestWSID(), PKT_WS_MAX);

//cout << "* v_index : " << v_index << endl;

	// Order Part.
	char v_ord_part[PKTSIZE_MAX];
	memset(v_ord_part, 0x00, PKTSIZE_MAX);
	sprintf(v_ord_part, " %f %d%04d", getSimTime(), (int)getSide(), getOrderCode());

	// 최종조합.
	v_index += PKT_WS_MAX;
	memcpy(&c_pkt[v_index], v_ord_part, strlen(v_ord_part));

//cout << "* v_ord_part : " << v_ord_part << endl;

//cout << "* b c_pkt : " << c_pkt << endl;
	// 엔코드.
	encode((unsigned char*)c_pkt, v_index+(int)strlen(v_ord_part)); 

//cout << "* a c_pkt : " << c_pkt << endl;
	// Header의 길이 반환.
	return v_index+(int)strlen(v_ord_part);
}


// 객체내용을 이용하여 문자열 Packet을 생성.
int
CPacket::buildPacket(char *c_packet)
{
	int isize = (int)m_items.size();
	// Body 만들기.
	char v_body[PKTSIZE_MAX];
	memset(v_body, 0x00, PKTSIZE_MAX);

	// Packet 시작부.
	strcpy(v_body, " { ");

	// 일반 항목.
	for(int v_index=0; v_index<isize; v_index++) {
		char v_item[PKTSIZE_MAX];
		memset(v_item, 0x00, PKTSIZE_MAX);
		sprintf(v_item, "%c%d %s ", ITEM_FLAG, m_items[v_index]->m_key, m_items[v_index]->m_value.c_str());
		strcat(v_body, v_item);
	}

	// 그룹 항목.
	for(int v_index=0; v_index<(int)m_group_items.size(); v_index++) {

		// 데이터가 없는 그룹값이 있을경우 스킵.
		if(m_group_items[v_index]->m_value.size()==0) continue;

		char v_item[PKTSIZE_MAX];
		memset(v_item, 0, PKTSIZE_MAX);
		sprintf(v_item, "%c%d %d ", 
				GROUP_FLAG, m_group_items[v_index]->m_key, 
				m_group_items[v_index]->m_value.size());

		for(int v_ix=0; v_ix<(int)m_group_items[v_index]->m_value.size(); v_ix++) {
            if( m_group_items[v_index]->m_value[v_ix]->size() != 0 )
            {
                char v_tempForSize[4];
                sprintf( v_tempForSize, "%d", m_group_items[v_index]->m_value[v_ix]->size());
                strcat(v_item, v_tempForSize);
                strcat(v_item, " ");
            }

			isize = (int)m_group_items[v_index]->m_value[v_ix]->size();
			for(int v_iz=0; v_iz<isize; v_iz++) { 
				strcat(v_item, (*(m_group_items[v_index]->m_value[v_ix]))[v_iz].c_str());
				strcat(v_item, " ");
			}
		}

		strcat(v_body, v_item);
	}
	strcat(v_body, "}");


	// Packet Header 만들기.
	char v_header[PKTSIZE_MAX];
	memset(v_header, 0x00, PKTSIZE_MAX);
	int v_length_of_header = buildPacketHeader(v_header);

//cout << "* Header : " << v_header << endl;

	// Length.
	int v_length_of_body = (int) strlen(v_body);
	m_size.m_size = (unsigned short)(v_length_of_header+v_length_of_body);

	//decode((unsigned char*)v_header);
	memcpy(&c_packet[0], v_header, v_length_of_header);

	// Body 반영.
	memcpy(&c_packet[v_length_of_header], v_body, v_length_of_body);

	// Packet 길이.
	return v_length_of_header+v_length_of_body;
}


// 객체내용을 이용하여 길이정보가 내포된 문자열 Packet을 생성.
int
CPacket::buildPacketWithLength(char *c_packet)
{
	// Packet Buffer.
	char v_packet[PKTSIZE_MAX];
	memset(v_packet, 0x00, PKTSIZE_MAX);

	// Build Packet.
	m_size.m_size = (unsigned short)buildPacket(v_packet);

	// 데이터방식 설정.
	c_packet[0] = isEndian();

	// 데이터길이 설정.
	memcpy(&c_packet[1], m_size.m_buffer, sizeof(TSize));

	// 데이터 설정.
	memcpy(&c_packet[sizeof(TSize)+1], v_packet, (int)m_size.m_size);
	
	// 최종길이 반환.
	return (int)(m_size.m_size+sizeof(TSize)+1);
}


// PayLoad 조회.
void
CPacket::getPayload(char *c_payload)
{
	int isize = (int)(m_packet.size()-1);
	for(int v_index=(PKT_OFFSET-1); v_index<isize; v_index++) {
		strcat(c_payload, m_packet[v_index].c_str());
		strcat(c_payload, " ");
	}

	return;
}


//void
//CPacket::print()
//{
	// 2008.11.11 정광호 추가
/*	FILE *fp = NULL;
	fp = fopen("..\\save.txt", "at+");

	fprintf(fp, "#########################################\n");
	fprintf(fp, "# Contents Of %d\n", getOrderCode());
	fprintf(fp, "#########################################\n");
	fprintf(fp, "# source class      : %x %x %x %x\n",
			  m_pktHdr.m_src_class.m_buffer[0], 
			  m_pktHdr.m_src_class.m_buffer[1], 
			  m_pktHdr.m_src_class.m_buffer[2], 
			  m_pktHdr.m_src_class.m_buffer[3]); 
	fprintf(fp, "# source wsid       : %s\n", getSrcWSID());
	fprintf(fp, "# source class      : %x %x %x %x\n",
			  m_pktHdr.m_dest_class.m_buffer[0], 
			  m_pktHdr.m_dest_class.m_buffer[1], 
			  m_pktHdr.m_dest_class.m_buffer[2], 
			  m_pktHdr.m_dest_class.m_buffer[3]); 
	fprintf(fp, "# destination wsid  : %s\n", getDestWSID());

	fprintf(fp, "# simulation time   : %f\n", getSimTime());
	fprintf(fp, "# order code        : %d\n", getOrderCode());
	fprintf(fp, "#---------------------------------------#\n");
	fprintf(fp, "# General Data                          #\n");
	fprintf(fp, "#---------------------------------------#\n");

	// 일반 항목.
	for(int v_index=0; v_index<m_items.size(); v_index++) {
		fprintf(fp, "# Items Code       : %d\n", m_items[v_index]->m_key);
		fprintf(fp, "# Value            : %s\n", m_items[v_index]->m_value);
		fprintf(fp, "#***************************************#\n");
	}

	fprintf(fp, "#---------------------------------------#\n");
	fprintf(fp, "# Group Data                            #\n");
	fprintf(fp, "#---------------------------------------#\n");
	// 그룹 항목.
	for(int v_index=0; v_index<m_group_items.size(); v_index++) {
		fprintf(fp, "# Group Items Code : %d\n", m_group_items[v_index]->m_key);

		for(int v_ix=0; v_ix<m_group_items[v_index]->m_value.size(); v_ix++) {
			fprintf(fp, "# Group Value (%d) :", m_group_items[v_index]->m_value[v_ix]->size());
			for(int v_iz=0; v_iz<m_group_items[v_index]->m_value[v_ix]->size(); v_iz++)
				fprintf(fp, " %d ", (*(m_group_items[v_index]->m_value[v_ix]))[v_iz]);
			fprintf(fp, "\n");

		}
		fprintf(fp, "#---------------------------------------#\n");
	}
	fclose(fp);
	// 2008.11.11 정광호 추가 END

	//cout << "#########################################" << endl;
	//cout << "# Contents Of " << getOrderCode() << " Command."<< endl;
	//cout << "#########################################" << endl;
	//printf("# source class      : %x %x %x %x\n",
	//		  m_pktHdr.m_src_class.m_buffer[0], 
	//		  m_pktHdr.m_src_class.m_buffer[1], 
	//		  m_pktHdr.m_src_class.m_buffer[2], 
	//		  m_pktHdr.m_src_class.m_buffer[3]); 
	//cout << "# source wsid       : " << getSrcWSID() << endl;
	//printf("# source class      : %x %x %x %x\n",
	//		  m_pktHdr.m_dest_class.m_buffer[0], 
	//		  m_pktHdr.m_dest_class.m_buffer[1], 
	//		  m_pktHdr.m_dest_class.m_buffer[2], 
	//		  m_pktHdr.m_dest_class.m_buffer[3]); 
	//cout << "# destination wsid  : " << getDestWSID() << endl;

	//cout << "# simulation time   : " << getSimTime() << endl;
	//cout << "# order code        : " << getOrderCode() << endl;
	//cout << "#---------------------------------------#" << endl;
	//cout << "# General Data                          #" << endl;
	//cout << "#---------------------------------------#" << endl;

	//// 일반 항목.
	//for(int v_index=0; v_index<m_items.size(); v_index++) {
	//	cout << "# Items Code       : " << m_items[v_index]->m_key << endl;
	//	cout << "# Value            : " << m_items[v_index]->m_value << endl;
	//	cout << "#***************************************#" << endl;
	//}

	//cout << "#---------------------------------------#" << endl;
	//cout << "# Group Data                            #" << endl;
	//cout << "#---------------------------------------#" << endl;
	//// 그룹 항목.
	//for(int v_index=0; v_index<m_group_items.size(); v_index++) {
	//	cout << "# Group Items Code : " << m_group_items[v_index]->m_key << endl; 

	//	for(int v_ix=0; v_ix<m_group_items[v_index]->m_value.size(); v_ix++) {
	//		cout << "# Group Value (" << m_group_items[v_index]->m_value[v_ix]->size() << ") : ";
	//		for(int v_iz=0; v_iz<m_group_items[v_index]->m_value[v_ix]->size(); v_iz++)  
	//			cout << (*(m_group_items[v_index]->m_value[v_ix]))[v_iz] << " ";
	//		cout << endl;

	//	}
	//	cout << "#---------------------------------------#" << endl;
	//}
*/

//	return;
//}


// 데이터 복제.
CPacket*
CPacket::duplicate()
{
	char v_buffer[PKTSIZE_MAX];
	memset(v_buffer, 0x00, PKTSIZE_MAX);
	buildPacket(v_buffer);

	CPacket *v_packet = new CPacket();
	v_packet->parsePacket(v_buffer);
	v_packet->setMode(getMode());

	return v_packet;
}


// 데이터 유무 판단.
bool
CPacket::exist(COrder::TItemCode c_key)
{
    bool v_result=false;
	int isize = (int)m_items.size();

    for(int v_index=0; v_index<isize; v_index++) {
        if(m_items[v_index]->m_key==c_key) {
            v_result = true;
            return v_result;
        }
    }

	isize = (int)m_group_items.size();
    for(int v_index=0; v_index<isize; v_index++) {
        if(m_group_items[v_index]->m_key==c_key) {
            v_result = true;
            break;
        }
    }

    return v_result;
}


// 파싱결과 조회.	//이석용 순환 로직
char*
CPacket::getValueAsStr(COrder::TItemCode c_key)
{
	char *v_result=NULL;
	int isize = (int)m_items.size();

	for(int v_index=0; v_index<isize; v_index++) {
		if(m_items[v_index]->m_key==c_key) { 
			v_result = (char*)m_items[v_index]->m_value.c_str();
			break;
		}
	}

	return v_result;
}

long
CPacket::getValueAsLong(COrder::TItemCode c_key)
{
	char *v_result = getValueAsStr(c_key);
	if(v_result==NULL) {
#ifdef _DEBUG
//	cout << "[CPacket::Warning] 주어진 Key(" << c_key << ")의 값을 찾을수 없어 다른값으로 대체합니다." << endl;
#endif
		v_result = (char*)"0";
	}
	return atol(v_result);
}

int
CPacket::getValueAsInt(COrder::TItemCode c_key)
{
	char *v_result = getValueAsStr(c_key);
	if(v_result==NULL) {
#ifdef _DEBUG
//	cout << "[CPacket::Warning] 주어진 Key(" << c_key << ")의 값을 찾을수 없어 다른값으로 대체합니다." << endl;
#endif
		v_result = (char*)"0";
	}
	return atoi(v_result);
}

double
CPacket::getValueAsDouble(COrder::TItemCode c_key)
{
	char *v_result = getValueAsStr(c_key);
	if(v_result==NULL) {
#ifdef _DEBUG
//	cout << "[CPacket::Warning] 주어진 Key(" << c_key << ")의 값을 찾을수 없어 다른값으로 대체합니다." << endl;
#endif
		v_result = (char*)"0";
	}
	return (double)atof(v_result);
}

float
CPacket::getValueAsFloat(COrder::TItemCode c_key)
{
	char *v_result = getValueAsStr(c_key);
	if(v_result==NULL) {
#ifdef _DEBUG
//	cout << "[CPacket::Warning] 주어진 Key(" << c_key << ")의 값을 찾을수 없어 다른값으로 대체합니다." << endl;
#endif
		v_result = (char*)"0";
	}
	return (float)atof(v_result);
}

CPacket::TStringVectors*
CPacket::getValueAsGroup(COrder::TItemCode c_key)
{
	TStringVectors *v_result = NULL;
	int isize = (int)m_group_items.size();

	for(int v_index=0; v_index<isize; v_index++) {
		if(m_group_items[v_index]->m_key==c_key) { 
			v_result = &(m_group_items[v_index]->m_value);
			break;
		}
	}

	if(v_result==NULL) {
#ifdef _DEBUG
//		cout << endl << "[CPacket::Warning] 주어진 ItemCode(" << c_key << ")를 찾지 못했습니다." << endl;
#endif
	}

	return v_result;
}


// Packet에 데이터 추가.
void
CPacket::setValue(COrder::TItemCode c_key, char *c_value)
{
//cout << "* c_key   : " << c_key << endl;
//cout << "* c_value : " << c_value << endl;

	CString tmp;
	tmp.Format("%s",c_value);
	tmp.Replace(" ","_");

	TItem *v_new = new TItem;

	v_new->m_key = c_key;
	v_new->m_value = string((LPSTR)(LPCTSTR)tmp);

	// 저장. 
	m_items.push_back(v_new);

	return;
}

void
CPacket::setValue(COrder::TItemCode c_key, int c_value)
{
	char v_value[PKTSIZE_MAX];
	memset(v_value, 0x00, PKTSIZE_MAX);
	sprintf(v_value, "%d", c_value);
	setValue(c_key, v_value);
	return;
}

void
CPacket::setValue(COrder::TItemCode c_key, long c_value)
{
	char v_value[PKTSIZE_MAX];
	memset(v_value, 0x00, PKTSIZE_MAX);
	sprintf(v_value, "%ld", c_value);
	setValue(c_key, v_value);
	return;
}

void
CPacket::setValue(COrder::TItemCode c_key, float c_value)
{
	char v_value[PKTSIZE_MAX];
	memset(v_value, 0x00, PKTSIZE_MAX);
	sprintf(v_value, "%f", c_value);
	setValue(c_key, v_value);
	return;
}

void
CPacket::setValue(COrder::TItemCode c_key, double c_value)
{
	char v_value[PKTSIZE_MAX];
	memset(v_value, 0x00, PKTSIZE_MAX);
	sprintf(v_value, "%lf", c_value);
	setValue(c_key, v_value);
	return;
}

void
CPacket::setValue(COrder::TItemCode c_key, TStringVectors &c_value)
{
	TGroupItem *v_new = new TGroupItem;
	v_new->m_key=c_key;
	copy(c_value.begin(), c_value.end(), back_inserter(v_new->m_value)); 
	m_group_items.push_back(v_new);
	return;
}


// 세력조회 및 설정.
CItemConst::TSide 
CPacket::getSide()
{
	char v_side[5];
	sprintf(v_side, "%c", m_pktHdr.m_ord_code[0]);
	return (CItemConst::TSide)atoi(v_side);
}

void
CPacket::setSide(CItemConst::TSide c_side)
{
	char v_side[5];
	sprintf(v_side, "%d", (int)c_side);
	m_pktHdr.m_ord_code[0] = v_side[0];
}

void
CPacket::getSimTime(char *c_time)
{
	long v_simtime = (long)m_pktHdr.m_simtime;
	struct tm *v_time = localtime((const time_t*)&v_simtime);

	if(v_time!=NULL) 
		sprintf(c_time, "%d/%02d/%02d-%02d:%02d:%02d",
			v_time->tm_year+1900,
			v_time->tm_mon+1,
			v_time->tm_mday,
			v_time->tm_hour,
			v_time->tm_min,
			v_time->tm_sec);
	else 
		cout << "[CPacket::Warning] localtime Error." << endl;
	

	return;
}

bool
CPacket::isCMD(char *c_wsid)
{
  bool v_result=false;
  if( c_wsid[0] == CMD_ID)
    {
      v_result=true;
     }
  return v_result;
}


void
CPacket::getCurDir(char *c_dir)
{
    //    // c_dir ==> 2048
    //DIR *dp;
    //struct dirent *d;
    //char *p;
    //char filename[FILENAME_MAX];
    //char curdir[2048];

    //dp = opendir((char *)"./");
    //  while((d=readdir(dp)) != NULL)
    //     {
    //       sprintf(filename,"%s&",d->d_name);

    //       if(p=strstr(filename,(char *)".sav"))
    //         {
    //           strcat(curdir,filename);
    //          }
    //      }
    //memcpy(c_dir,curdir,2048);
    //closedir(dp);
    //return;

}


