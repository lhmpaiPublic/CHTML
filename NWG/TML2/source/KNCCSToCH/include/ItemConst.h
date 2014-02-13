#ifndef _CITEMCONST_H_
#define _CITEMCONST_H_

class CItemConst {

public :

	// 객체타입.
	enum TObjectType {

		// 기동 및 탑제 객체.
		SHIP=0,
		BASE=1,

		// 탐지장비.
		RADAR=10,

		// 무장장비.
		GUN=20,

		// 발사체.
		MISSILE=30,
		DUMBTORPEDO=31

	};


	// 기동구분.
	enum TMoveType {

		MT_STOP=0,					// 기동중지.

		MT_SALLY=1,					// 출항.
		MT_RETURN=2,				// 귀환.

		MT_MOVE=3,					// 기동.
		MT_COURSE=4,				// 침로기동.
		
		MT_ROUTE=5,					// 경로기동.
		MT_AREA=6,					// 구역기동.

		MT_ALIGN=7,					// 동조기동.

		MT_COLLISION=8,				// 충돌기동.
		MT_TOW=9,					// 예인기동.
		MT_TOWED=10,				// 피예인기동.
		
		MT_FORM=11,					// 진형성.
		MT_FORMMOVE=12,				// 진형기동.
		
		MT_RECHARGE=13,				// 충전.

		MT_ORBIT=14,				// 선회기동.
		MT_HOVER=15,				// 하버링.

		MT_SINK=16,					// 침몰중.

		MT_SUPPLY=17,				// 보급.
		MT_RECOVER=18,				// 복구.

		MT_MAGIC=19					// 매직.

	};


	// 세력구분.
	enum TSide { WHITE=0, BLUE=1, RED=2 };

	// 장비 ON/OFF
	enum TOnOff { ON=1, OFF=0 };

};

#endif
