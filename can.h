
//****************************************************************
//****************************************************************
//****************************************************************
//****************************************************************
//****************************************************************
//****************************************************************

#ifndef __CCS_CAN18xxx8_LIB_DEFINES__
#define __CCS_CAN18xxx8_LIB_DEFINES__

#ifndef CAN_DO_DEBUG
#define CAN_DO_DEBUG FALSE
#endif

#IFNDEF CAN_USE_EXTENDED_ID
#define CAN_USE_EXTENDED_ID TRUE
#ENDIF

#IFNDEF CAN_BRG_SYNCH_JUMP_WIDTH
#define CAN_BRG_SYNCH_JUMP_WIDTH 0 //synchronized jump width (def: 1 x Tq)
#ENDIF

#IFNDEF CAN_BRG_PRESCALAR
#define CAN_BRG_PRESCALAR 4 //baud rate generator prescalar (def: 4) ( Tq = (2 x (PRE + 1))/Fosc )
#ENDIF

#ifndef CAN_BRG_SEG_2_PHASE_TS
#define CAN_BRG_SEG_2_PHASE_TS TRUE //phase segment 2 time select bit (def: freely programmable)
#endif

#ifndef CAN_BRG_SAM
#define CAN_BRG_SAM 0 //sample of the can bus line (def: bus line is sampled 1 times prior to sample point)
#endif

#ifndef CAN_BRG_PHASE_SEGMENT_1
#define CAN_BRG_PHASE_SEGMENT_1 5 //phase segment 1 (def: 6 x Tq)
#endif

#ifndef CAN_BRG_PROPAGATION_TIME
#define CAN_BRG_PROPAGATION_TIME 2 //propagation time select (def: 3 x Tq)
#endif

#ifndef CAN_BRG_WAKE_FILTER
#define CAN_BRG_WAKE_FILTER FALSE //selects can bus line filter for wake up bit
#endif

#ifndef CAN_BRG_PHASE_SEGMENT_2
#define CAN_BRG_PHASE_SEGMENT_2 5 //phase segment 2 time select (def: 6 x Tq)
#endif

#ifndef CAN_USE_RX_DOUBLE_BUFFER
#define CAN_USE_RX_DOUBLE_BUFFER TRUE //if buffer 0 overflows, do NOT use buffer 1 to put buffer 0 data
#endif

#ifndef CAN_ENABLE_DRIVE_HIGH
#define CAN_ENABLE_DRIVE_HIGH 0
#endif

#ifndef CAN_ENABLE_CAN_CAPTURE
#define CAN_ENABLE_CAN_CAPTURE 0
#endif

enum CAN_OP_MODE {CAN_OP_CONFIG=4, CAN_OP_LISTEN=3, CAN_OP_LOOPBACK=2, CAN_OP_DISABLE=1, CAN_OP_NORMAL=0};
enum CAN_WIN_ADDRESS {CAN_WIN_RX0=0, CAN_WIN_RX1=5, CAN_WIN_TX0=4, CAN_WIN_TX1=3, CAN_WIN_TX2=2};

//can control
struct {
int1 void0; //0
CAN_WIN_ADDRESS win:3;   //1:3 //window address bits
int1 abat;   //4 //abort all pending transmissions
CAN_OP_MODE reqop:3;   //5:7   //request can operation mode bits
} CANCON;
#byte CANCON = 0xF6F


enum CAN_INT_CODE {CAN_INT_WAKEUP=7, CAN_INT_RX0=6, CAN_INT_RX1=5, CAN_INT_TX0=4, CAN_INT_TX1=3, CAN_INT_TX2=2, CAN_INT_ERROR=1, CAN_INT_NO=0};

//can status register READ-ONLY
struct {
int1 void0;   //0
CAN_INT_CODE icode:3;   //1:3   //interrupt code
int1 void4;   //4
CAN_OP_MODE opmode:3;   //5:7   //operation mode status
} CANSTAT;
#byte CANSTAT = 0xF6E

//communication status register READ-ONLY
struct {
int1 ewarn;   //0 //error warning
int1 rxwarn;   //1 //receiver warning
int1 txwarn;   //2 //transmitter warning
int1 rxbp;   //3 //receiver bus passive
int1 txbp;   //4 //transmitter bus passive bit
int1 txbo;   //5   //transmitter bus off
int1 rx1ovfl;   //6   //receive buffer 1 overflow
int1 rx0ovfl;   //7   //receive buffer 0 overflow
} COMSTAT;
#byte COMSTAT=0xF74

//baud rate control register 1
struct {
int brp:6;   //0:5   //baud rate prescalar
int sjw:2;   //6:7   //synchronized jump width
} BRGCON1;
#byte BRGCON1=0xF70

//baud rate control register 2
struct {
int prseg:3; //0:2 //propagation time select
int seg1ph:3; //3:5 //phase segment 1
int1 sam; //6 //sample of the can bus line
int1 seg2phts; //7 //phase segment 2 time select
} BRGCON2;
#byte BRGCON2=0xF71

//baud rate control register 3
struct {
int seg2ph:3;   //0:2   //phase segment 2 time select
int void543:3;   //3:5
int1 wakfil;   //6 //selects can bus line filter for wake-up
int1 void7;   //7
} BRGCON3;
#byte BRGCON3=0xF72

//can i/o control register
struct {
int void3210:4;   //0:3
int1 cancap;   //4 //can message receive caputre
int1 endrhi;   //5 //enable drive high
int void76:2;   //6:7
} CIOCON;
#byte CIOCON=0xF73

//transmit buffer n control register
struct txbNcon_struct {
int txpri:2;   //0:1   //transmit priority bits
int1 void2; //2
int1 txreq;   //3   //transmit request status (clear to request message abort)
int1 txerr;   //4   //transmission error detected
int1 txlarb;   //5   //transmission lost arbitration status
int1 txabt;   //6   //transmission aborted status
int1 void7;
};
struct txbNcon_struct TXB0CON;
struct txbNcon_struct TXB1CON;
struct txbNcon_struct TXB2CON;
struct txbNcon_struct TXBaCON;
#byte   TXB0CON=0xF40
#byte   TXB1CON=0xF30
#byte   TXB2CON=0xF20
#byte TXBaCON=0xF60 //txbXcon when in the access bank


//transmit buffer n standard identifier
#byte TXB0SIDH=0xF41
#byte TXB0SIDL=0xF42
#byte TXB1SIDH=0xF31
#byte TXB1SIDL=0xF32
#byte TXB2SIDH=0xF21
#byte TXB2SIDL=0xF22

//transmit buffer n extended identifier
#byte TXB0EIDH=0xF43
#byte TXB0EIDL=0xF44
#byte TXB1EIDH=0xF33
#byte TXB1EIDL=0xF34
#byte TXB2EIDH=0xF23
#byte TXB2EIDL=0xF24

#define RX0MASK 0xF1B //rxm0eidl
#define RX1MASK 0xF1F //rxm1eidl
#define RX0FILTER0 0xF03 //rxf0eidl
#define RX0FILTER1 0xF07 //rxf1eidl
#define RX1FILTER2 0xF0B //rxf2eidl
#define RX1FILTER3 0xF0F //rxf3eidl
#define RX1FILTER4 0xF13 //rxf4eidl
#define RX1FILTER5 0xF17 //rxf5eidl
#define RXB0ID 0xF64 //rxb0eidl
#define RXB1ID 0xF54 //rxb1eidl
#define TXB0ID 0xF44 //txb0eidl
#define TXB1ID 0xF34 //txb1eidl
#define TXB2ID 0xF24 //tsb2eidl
#define TXRXBaID 0xF64

//transmit buffer n data byte m
#byte TXB0D0=0xF46
#byte TXB0D7=0xF4D
#byte TXB1D0=0xF36
#byte TXB1D7=0xF3D
#byte TXB2D0=0xF26
#byte TXB2D7=0xF2D

//transmit buffer n data length
struct txbNdlc_struct {
int dlc:4;   //0:3
int void54:2; //4:5
int1 rtr; //6 //transmission frame remote tranmission
int1 void7; //7
};
struct txbNdlc_struct TXB0DLC;
struct txbNdlc_struct TXB1DLC;
struct txbNdlc_struct TXB2DLC;
struct txbNdlc_struct TXBaDLC;
#byte TXB0DLC=0xF45
#byte TXB1DLC=0xF35
#byte TXB2DLC=0xF25
#byte TXBaDLC=0xF65 //txbXdlc when in the access bank


//transmit error count register
#byte TXERRCNT=0xF76


enum CAN_RX_MODE {CAN_RX_ALL=3, CAN_RX_EXT=2, CAN_RX_STD=1, CAN_RX_VALID=0}; // CAN MODE

//receive buffer 0 control register
struct {
int1 filthit0;   //0 //filter hit
int1 jtoff;   //1 //jump table offset
int1 rxb0dben;   //2 //receive buffer 0 double buffer enable
int1 rxrtrro;   //3 //receive remote transfer request
int1 void4;   //4
CAN_RX_MODE rxm:2;   //5:6 //receiver buffer mode
int1 rxful;   //7 //receive full status
} RXB0CON;
#byte RXB0CON=0xF60

//receive buffer 1 control register
struct {
int filthit:3;   //0:2
int1 rxrtrro;   //3 //receive remote transfer request
int1 void4;   //4
CAN_RX_MODE rxm:2;   //5:6 //receive buffer mode
int1 rxful;   //7   //receive full
} RXB1CON;
#byte   RXB1CON=0xF50


//receive buffer n standard identifier
#byte   RXB0SIDH=0xF61
#byte   RXB1SIDH=0xF51

//receive buffer n extended identifier
#byte   RXB0EIDH=0xF63
#byte   RXB0EIDL=0xF64
#byte   RXB1EIDH=0xF53
#byte   RXB1EIDL=0xF54

#byte TXRXBaEIDL=0xF64

struct TXRXBaSIDL_struct{
int void012:3; //0:3
int1 ext; //extendid id
int1 srr; //substitute remove request bit
int void567:3; //5:7
} ;
#byte TXRXBaSIDL=0xF62

struct TXRXBaSIDL_struct RXB0SIDL;
struct TXRXBaSIDL_struct RXB1SIDL;
#byte   RXB0SIDL=0xF62
#byte   RXB1SIDL=0xF52


//receive buffer n data length code register
struct rxbNdlc_struct {
int dlc:4;   //0:3 //data length code
int1 rb0; //4 //reserved
int1 rb1;   //5 //reserved
int1 rtr;   //6 //receiver remote transmission request bit
int1 void7;   //7
};
struct rxbNdlc_struct RXB0DLC;
struct rxbNdlc_struct RXB1DLC;
struct rxbNdlc_struct RXBaDLC;
#byte   RXB0DLC=0xF65
#byte   RXB1DLC=0xF55
#byte   RXBaDLC=0xF65

//receive buffer n data field byte m register
#byte RXB0D0=0xF66
#byte RXB1D0=0xF56
//#byte RXB0D2=0xF68
//byte RXB0D3=0xF69
//#byte RXB0D4=0xF6A
//#byte RXB0D5=0xF6B
//#byte RXB0D6=0xF6C
//#byte RXB0D7=0xF6D
//#byte TXRXBaD0=0xF66
//#byte TXRXBaD7=0xF6D
//#byte TXB0D0=0xF46
//#byte TXB0D7=0xF4D

//receive error count
#byte RXERRCNT=0xF75

//receive acceptance filter n standard indifier
#byte RXF0SIDH=0xF00
#byte RXF0SIDL=0xF01
#byte RXF1SIDH=0xF04
#byte RXF1SIDL=0xF05
#byte RXF2SIDH=0xF08
#byte RXF2SIDL=0xF09
#byte RXF3SIDH=0xF0C
#byte RXF3SIDL=0xF0D
#byte RXF4SIDH=0xF10
#byte RXF4SIDL=0xF11
#byte RXF5SIDH=0xF14
#byte RXF5SIDL=0xF15

//receive acceptance filter n extended indifier
#byte RXF0EIDH=0xF02
#byte RXF0EIDL=0xF03
#byte RXF1EIDH=0xF06
#byte RXF1EIDL=0xF07
#byte RXF2EIDH=0xF0A
#byte RXF2EIDL=0xF0B
#byte RXF3EIDH=0xF0E
#byte RXF3EIDL=0xF0F
#byte RXF4EIDH=0xF12
#byte RXF4EIDL=0xF13
#byte RXF5EIDH=0xF16
#byte RXF5EIDL=0xF17

//receive acceptance mask n standard identifer mask
#byte RXM0SIDH=0xF18
#byte RXM0SIDL=0xF19
#byte RXM1SIDH=0xF1C
#byte RXM1SIDL=0xF1D

//receive acceptance mask n extended identifer mask
#byte RXM0EIDH=0xF1A
#byte RXM0EIDL=0xF1B
#byte RXM1EIDH=0xF1E
#byte RXM1EIDL=0xF1F

//value to put in mask field to accept all incoming id's
#define CAN_MASK_ACCEPT_ALL 0

//can interrupt flags
#bit CAN_INT_IRXIF = 0xFA4.7
#bit CAN_INT_WAKIF = 0xFA4.6
#bit CAN_INT_ERRIF = 0xFA4.5
#bit CAN_INT_TXB2IF = 0xFA4.4
#bit CAN_INT_TXB1IF = 0xFA4.3
#bit CAN_INT_TXB0IF = 0xFA4.2
#bit CAN_INT_RXB1IF = 0xFA4.1
#bit CAN_INT_RXB0IF = 0xFA4.0

//PROTOTYPES

struct rx_stat {
int1 err_ovfl;
int filthit:3;
int1 buffer;
int1 rtr;
int1 ext;
int1 inv;
};

void can_init(void);
void can_set_baud(void);
void can_set_mode(CAN_OP_MODE mode);
void can_set_id(int addr, int32 id, int1 ext);
int32 can_get_id(int  addr, int1 ext);
int can_putd(int32 id, int * data, int len, int priority, int1 ext, int1 rtr);
int1 can_getd(int32 & id, int * data, int & len, struct rx_stat & stat);

#endif






//****************************************************************
//****************************************************************
//****************************************************************
//****************************************************************
//****************************************************************
//****************************************************************




//#include "C:\CAN\CAN_RX\can-18xxx8.h"


//macros
#define can_kbhit() (RXB0CON.rxful || RXB1CON.rxful)
#define can_tbe() (!TXB0CON.txreq || !TXB1CON.txreq || !TXB2CON.txreq)
#define can_abort() (CANCON.abat=1)


////////////////////////////////////////////////////////////////////////
//
// can_init()
//
// Initializes PIC18xxx8 CAN peripheral. Sets the RX filter and masks so the
// CAN peripheral will receive all incoming IDs. Configures both RX buffers
// to only accept valid valid messages (as opposed to all messages, or all
// extended message, or all standard messages). Also sets the tri-state
// setting of B2 to output, and B3 to input (apparently the CAN peripheral
// doesn't keep track of this)
//
// The constants (CAN_USE_RX_DOUBLE_BUFFER, CAN_ENABLE_DRIVE_HIGH,
// CAN_ENABLE_CAN_CAPTURE) are given a default define in the can-18xxx8.h file.
// These default values can be overwritten in the main code, but most
// applications will be fine with these defaults.
//
//////////////////////////////////////////////////////////////////////////////
void can_init(void)
{
set_tris_b((*0xF93 & 0xFB ) | 0x08); //b3 is in, b2 is out
//can_set_mode(CAN_OP_CONFIG); //must be in config mode before params can be set
can_set_baud();

RXB0CON=0;
RXB0CON.rxm=CAN_RX_VALID; //CAN_RX_ALL=3, CAN_RX_EXT=2, CAN_RX_STD=1, CAN_RX_VALID=0
RXB0CON.rxb0dben=CAN_USE_RX_DOUBLE_BUFFER; // CAN_USE_RX_DOUBLE_BUFFER = 1

RXB1CON=RXB0CON;
RXB1CON.filthit = 0; // filter 0

CIOCON.endrhi = CAN_ENABLE_DRIVE_HIGH; // CAN_ENABLE_DRIVE_HIGH = 0
CIOCON.cancap = CAN_ENABLE_CAN_CAPTURE; // CAN_ENABLE_CAN_CAPTURE = 0
/*
can_set_id(RX0MASK, 0x02, 1); //set mask 0 -- CAN_MASK_ACCEPT_ALL
can_set_id(RX0FILTER0, 0, 0); //set filter 0 of mask 0
can_set_id(RX0FILTER1, 0, 0); //set filter 1 of mask 0

can_set_id(RX1MASK, 0x02, 1); //set mask 1 -- CAN_MASK_ACCEPT_ALL
can_set_id(RX1FILTER2, 0, 0); //set filter 0 of mask 1
can_set_id(RX1FILTER3, 0, 0); //set filter 1 of mask 1
can_set_id(RX1FILTER4, 0, 0); //set filter 2 of mask 1
can_set_id(RX1FILTER5, 0, 0); //set filter 3 of mask 1
*/
//RXB0EIDL=RXB0EIDH=RXB0SIDL=RXB0SIDH=0x00;
//RXF1SIDL=RXF0SIDL=0x00;
//can_set_mode(CAN_OP_NORMAL); // CAN_OP_NORMAL por CAN_OP_LOOPBACK
}

////////////////////////////////////////////////////////////////////////
//
// can_set_baud()
//
// Configures the baud rate control registers. All the defines here
// are defaulted in the can-18xxx8.h file. These defaults can, and
// probably should, be overwritten in the main code.
//
// Current defaults are set to work with Microchip's MCP250xxx CAN
// Developers Kit if this PIC is running at 20Mhz.
//
////////////////////////////////////////////////////////////////////////
void can_set_baud(void) {
BRGCON1.brp=CAN_BRG_PRESCALAR; // Tq= (2*(brp+1))/Fosc => Tq= (64/4915200)=13us
BRGCON1.sjw=CAN_BRG_SYNCH_JUMP_WIDTH; // Sjwt= (sjw+1)*Tq => sjwt= 13us

BRGCON2.prseg=CAN_BRG_PROPAGATION_TIME; // prst=(prot+1)*Tq => prst= (2+1)*0,406us= 39us
BRGCON2.seg1ph=CAN_BRG_PHASE_SEGMENT_1; // ps1 = (5+1) *Tq => ps1= 78us
BRGCON2.sam=1;//CAN_BRG_SAM; // 1 sample
BRGCON2.seg2phts=CAN_BRG_SEG_2_PHASE_TS; // freely programmable

BRGCON3.seg2ph=CAN_BRG_PHASE_SEGMENT_2; // ps2=(5+1)*Tq=78us
BRGCON3.wakfil=CAN_BRG_WAKE_FILTER; // false don't wake up
}



////////////////////////////////////////////////////////////////////////
//
// can_set_mode()
//
////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////
//
// can_set_id()
//
// Configures the xxxxEIDL, xxxxEIDH, xxxxSIDL and xxxxSIDH registers to
// configure the defined buffer to use the specified ID
//
// Paramaters:
// addr - pointer to first byte of ID register, starting with xxxxEIDL.
// For example, a pointer to RXM1EIDL
// id - ID to set buffer to
// ext - Set to TRUE if this buffer uses an extended ID, FALSE if not
//
////////////////////////////////////////////////////////////////////////
void can_set_id(int addr, int32 id, int1 ext) {
int *ptr;

ptr=addr;
// 31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10 09 08 07 06 05 04 03 02 01 00
//id = x7 x6 x5 x4 x3 x2 x1 x0 x7 x6 x5 x4 x3 x2 x1 x0 x7 x6 x5 x4 x3 x2 x1 x0 x7 x6 x5 x4 x3 x2 x1 x0
// Byte3 Byte2 Byte1 BYTE0

if (ext) { //extended (29 bits)
//eidl
*ptr=make8(id,0); //0:7

//eidh
ptr--;
*ptr=make8(id,1); //8:15

//sidl
ptr--;
*ptr=make8(id,2) & 0x03; //16:17 x7 x6 x5 x4 x3 x2 x1 x0 & 00000011 = 000000 x1x0
*ptr|=(make8(id,2) << 3) & 0xE0; //18:20 x4 x3 x2 x1 x0 0 0 0 & 11100000 = x4x3x200000 | 000000x1x0 = x4x3x2000x1x0
*ptr|=0x08; // x4x3x2000x1x0 | 00001000 = x4 x3 x2 0 1 0 x1 x0 // it mean Extend id activated
// X20 X19 X18 0 1 0 X17 X16

//sidh
ptr--;
*ptr=((make8(id,2) >> 5) & 0x07 ); //21:23 0 0 0 0 0 x7 x6 x5 & 00000111 = 0 0 0 0 0 x7 x6 x5
*ptr|=((make8(id,3) << 3) & 0xF8);//24:28 x4 x3 x2 x1 x0 0 0 0 & 11111000 = x4 x3 x2 x1 x0 0 0 0 | 0 0 0 0 0 x7 x6 x5 =
//   Byte3 Byte2
// X28 X27 X26 X25 X24 X23 X22 X21
}
else { //standard (11 bits)
//eidl //eidh
*ptr=0; ptr--; *ptr=0;

//sidl
ptr--;
*ptr=(make8(id,0) << 5) & 0xE0; // x2 x1 x0 0 0 0 0 0 & 11100000 = X02 X01 X00 0 0 0 0 0

//sidh
ptr--;
*ptr=(make8(id,0) >> 3) & 0x1F; // 0 0 0 x7 x6 x5 x4 x3 & 00011111 = 0 0 0 X07 X06 X05 X04 X03
*ptr|=(make8(id,1) << 5) & 0xE0; // x2 x1 x0 0 0 0 0 0 & 11100000 = X10 X09 X08 0 0 0 0 0
//   X10 X09 X08 0 0 0 0 0 | 0 0 0 X07 X06 X05 X04 X03 =
// X10 X09 X08 X07 X06 X05 X04 X03
}
}

////////////////////////////////////////////////////////////////////////
//
// can_get_id()
//
// Returns the ID of the specified buffer. (The opposite of can_set_id())
// This is used after receiving a message, to see which ID sent the message.
//
// Paramaters:
// addr - pointer to first byte of ID register, starting with xxxxEIDL.
// For example, a pointer to RXM1EIDL
// ext - Set to TRUE if this buffer uses an extended ID, FALSE if not
//
// Returns:
// The ID of the buffer
//
////////////////////////////////////////////////////////////////////////
int32 can_get_id(int  addr, int1 ext) {
int32 ret;
int * ptr;

ret=0;
ptr=addr;

if (ext) {
ret=*ptr; //eidl

ptr--; //eidh
ret|=((int32)*ptr << 8);

ptr--; //sidl
ret|=((int32)*ptr & 0x03) << 16;
ret|=((int32)*ptr & 0xE0) << 13;

ptr--; //sidh
ret|=((int32)*ptr << 21);
}
else {
ptr-=2; //sidl
ret=((int32)*ptr & 0xE0) >> 5; // x7 x6 x5 0 0 0 0 0 >>5 = 00000000 00000000 00000000 00000x7x6x5

ptr--; //sidh
ret|=((int32)*ptr << 3);
}

return(ret);
}

////////////////////////////////////////////////////////////////////////
//
// can_putd()
//
// Puts data on a transmit buffer, at which time the CAN peripheral will
// send when the CAN bus becomes available.
//
// Paramaters:
// id - ID to transmit data as
// data - pointer to data to send
// len - length of data to send
// priority - priority of message. The higher the number, the
// sooner the CAN peripheral will send the message.
// Numbers 0 through 3 are valid.
// ext - TRUE to use an extended ID, FALSE if not
// rtr - TRUE to set the RTR (request) bit in the ID, false if NOT
//
// Returns:
// If successful, it will return TRUE
// If un-successful, will return FALSE
//
////////////////////////////////////////////////////////////////////////
int1 can_putd(int32 id, int * data, int len, int priority, int1 ext, int1 rtr) {
int i;
int * txd0;
int port;

txd0=&TXB0D0; // ?????? TXB0D0 por TXRXBaD0

// find emtpy transmitter
//map access bank addresses to empty transmitter
if (!TXB0CON.txreq) {
CANCON.win=CAN_WIN_TX0;
//set priority.
TXB0CON.txpri=priority;
//set tx mask
can_set_id(TXB0ID, id, ext); // ????? TXB0ID por TXRXBaID
//set tx data count
TXB0DLC=len;
TXB0DLC.rtr=rtr;
port=0;
}
else if (!TXB1CON.txreq) {
CANCON.win=CAN_WIN_TX1;
//set priority.
TXB1CON.txpri=priority;
//set tx mask
can_set_id(TXB0ID, id, ext); // ????? TXB0ID por TXRXBaID
//set tx data count
TXB1DLC=len;
TXB1DLC.rtr=rtr;
txd0=&TXB1D0; // ?????? TXB0D0 por TXRXBaD0
port=1;

}
else if (!TXB2CON.txreq) {
CANCON.win=CAN_WIN_TX2;
//set priority.
TXB2CON.txpri=priority;
//set tx mask
can_set_id(TXB0ID, id, ext); // ????? TXB0ID por TXRXBaID
//set tx data count
TXB2DLC=len;
TXB2DLC.rtr=rtr;
txd0=&TXB2D0; // ?????? TXB0D0 por TXRXBaD0
port=2;

}
else
return(0);

for (i=0; i<len; i++) {
*txd0=*data;
txd0++;
data++; }
if ( port == 0 )
//enable transmission
TXB0CON.txreq=1; // ???? TXB0CON por TXBaCON
else if ( port == 1 )
TXB1CON.txreq=1; // ???? TXB0CON por TXBaCON
else
TXB2CON.txreq=1; // ???? TXB0CON por TXBaCON
CANCON.win= CAN_WIN_TX0; // ???? CAN_WIN_TX0 por CAN_WIN_RX0
return(1);
}

////////////////////////////////////////////////////////////////////////
//
// can_getd()
//
// Gets data from a receive buffer, if the data exists
//
// Returns:
// id - ID who sent message
// data - pointer to array of data
// len - length of received data
// stat - structure holding some information (such as which buffer
// recieved it, ext or standard, etc)
//
// Returns:
// Function call returns a TRUE if there was data in a RX buffer, FALSE
// if there was none.
//
////////////////////////////////////////////////////////////////////////
int1 can_getd(int32 & id, int * data, int & len, struct rx_stat & stat)
{
int i;
int * ptr;

if (RXB0CON.rxful) {
CANCON.win=CAN_WIN_RX0;
stat.buffer=0;

CAN_INT_RXB0IF=0;

stat.err_ovfl=COMSTAT.rx0ovfl;
COMSTAT.rx0ovfl=0;

if (RXB0CON.rxb0dben)
stat.filthit=RXB0CON.filthit0;

len = RXB0DLC.dlc;
stat.rtr=RXB0DLC.rtr;
stat.ext=RXB0SIDL.ext;
ptr = &RXB0D0;
}
else if ( RXB1CON.rxful )
{
CANCON.win=CAN_WIN_RX1;
stat.buffer=1;

CAN_INT_RXB1IF=0;

stat.err_ovfl=COMSTAT.rx1ovfl;
COMSTAT.rx1ovfl=0;

stat.filthit=RXB1CON.filthit;

len = RXB1DLC.dlc;
stat.rtr= RXB1DLC.rtr;
stat.ext= RXB1SIDL.ext;
ptr =&RXB1D0;

}
else
return (0);


for ( i = 0; i < len; i++ )
*(data+i) = *(ptr+i);

// return to default addressing
CANCON.win=CAN_WIN_RX0;
stat.inv=CAN_INT_IRXIF;
CAN_INT_IRXIF = 0;
if (stat.buffer) {
RXB1CON.rxful=0;
}
else {
RXB0CON.rxful=0;
}
id=can_get_id(TXRXBaID,stat.ext);
return(1);
}

//****************************************************************
//****************************************************************
//****************************************************************
//****************************************************************
//****************************************************************
//****************************************************************




