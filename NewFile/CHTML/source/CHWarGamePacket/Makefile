#
#	Republic Of Korea, Naval Wargame System.
#	Library Makefile 
#	T.S Hwang
#

#
#	Target Directory and library filename.
#
NETLIB		= libchpkt.a
LIB		= libchpkt.o

INC = -I../include/ 

DEFINITIONS	= -DSOLARIS -D_DEBUG

CFLAGS		= -g ${INC} -c ${DEFINITIONS} -O3 
LDFLAGS		= -r -o
CC		= g++
AR		= ar


#
#	Setup Macro to Compile source.
#
OBJS =	Packet.o \
	PacketFactory.o \
	EmptyPacket.o \
	SNReqPacket.o \
	SNAckPacket.o \
	MsgReqPacket.o \
	ConnectReqPacket.o \
	AllUMQryAckPacket.o \
	SelUMQryAckPacket.o \
	UMAddReqPacket.o \
	PktQryAckPacket.o \
	ResQryAckPacket.o \
	OrdPacket.o \
	OrdSally.o \
	OrdFireStop.o \
	OrdFireStart.o \
	OrdFireMiss.o \
	OrdFireTorp.o \
	OrdMoveRoute.o \
	OrdMakeRoute.o \
	OrdMoveCoordinate.o \
	OrdMoveCourse.o \
	OrdRadarOnOff.o \
	GTInitPlatform.o \
	GTInitEmbPlatform.o \
	GTInitSensor.o \
	GTInitWeapon.o \
	GTMoveNormal.o \
	GTRadarResult.o \
	GTDamage.o \
	RptPacket.o \
	RptDontMove.o \
	RptMakeRoute.o \
	RptFireStop.o \
	RptFireStart.o \
	RptFireFail.o \
	RptDamage.o \
	RptRadarOnOff.o

HS =	Packet.h \
	PacketFactory.h \
	EmptyPacket.h \
	SNReqPacket.h \
	SNAckPacket.h \
	MsgReqPacket.h \
	ConnectReqPacket.h \
	AllUMQryAckPacket.h \
	SelUMQryAckPacket.h \
	UMAddReqPacket.h \
	PktQryAckPacket.h \
	ResQryAckPacket.h \
	CommonPacket.h \
	OrdPacket.h \
	OrdSally.h \
	OrdFireStop.h \
	OrdFireStart.h \
	OrdFireMiss.h \
	OrdFireTorp.h \
	OrdMoveRoute.h \
	OrdMakeRoute.h \
	OrdMoveCoordinate.h \
	OrdMoveCourse.h \
	OrdRadarOnOff.h \
	GTInitPlatform.h \
	GTInitEmbPlatform.h \
	GTInitSensor.h \
	GTInitWeapon.h \
	GTMoveNormal.h \
	GTRadarResult.h \
	GTDamage.h \
	RptPacket.h \
	RptDontMove.h \
	RptMakeRoute.h \
	RptFireStop.h \
	RptFireStart.h \
	RptFireFail.h \
	RptDamage.h \
	RptRadarOnOff.h


all :	${NETLIB} 

${NETLIB} :	${LIB}
		${AR} rcv $@ ${LIB}
		chmod -x $@
		mv $@ ../lib

${LIB} :	${OBJS}
		ld ${LDFLAGS} $@ ${OBJS}

.cpp.o :	${HS}
		${CC} ${CFLAGS} $<

clean :
		\rm -f *.o
