unit AQLib;

interface
type
  //AQ Device SDK Error Code
 AQErrorCode = (
    Any_Ok = $00,
    Any_E_NotConnected = $01,
    Any_E_CmdParUnknown = $02,
    Any_E_Nok = $03,
    Any_E_NoPipeAvailable = $04,
    Any_E_RegParUnknown = $05,
    Any_E_PipeNotOpened = $06,
    Any_E_CmdNotSupported = $07,
    Any_E_Inhibited = $08,
    Any_E_Timeout = $09,
    Any_E_RegAccessDenied = $0A,
    Any_E_PipeAccessDenied = $0B,
    Any_E_CrcError = $80,
    Any_E_SamCount=$81,
	  Any_E_SamExpired=$82,
	  Any_E_SamLicense=$83,
	  Any_E_SamInvalid=$84,
	  Any_E_SamEmpty=$85,
	  Any_E_SamInvalidLicense=$86,
    Any_E_NotNfcOpen = $F1,
    Any_E_NotNfc7816Open = $F2,
    Any_E_NotSerialPort = $F3,
    Any_E_NotLoadLib = $F4,
    Any_E_UrlCheck = $F5,
		Any_E_SoftReset = $F6,
		Any_FWUpdateReady = $FA,
		Any_E_FWUpdate = $FB,
		Any_E_NotPolling = $FC,
		Any_E_NFCParserLoad = $FD,
		Any_E_ReqInterface = $FE,
    Any_E_None = $FF
  );
  // NFC Polling Reader 타입
  AQPollingReaderType = (
    // Reader Mode Setting
    Reader_None = $00,
    Reader_TypeA = $01,
    Reader_TypeB = $02,
    Reader_Felica212 = $04,
    Reader_Felica424 = $08,
    Reader_Iso15693 = $10
  );
   //NFC Polling Card 타입
    AQPollingCardType =  (
    Card_None = $00,
		Card_Hostcard = $01,
		Card_Swpcard = $02,
		Card_Wicard = $04
  );

	//NFC Polling P2P 타입
	AQPollingP2PType =(
		P2P_None = $00,
		P2P_106Kpassive = $01,
		P2P_212Kpassive = $02,
		P2P_424Kpassive = $04,
		P2P_106Kactive = $08,
		P2P_212Kactive = $10,
		P2P_424Kactive = $20,
    P2P_All = $63
	);

 // NFC ReaderMode Event Discovered TargetType
  ReaderModeDiscovered = (
    TypeA = $01,
    MifareEtcTag = $02,
    Mifare1k4k = $04,
    TypeB = $08,
    Felica = $10,
    JewelTopaz = $20,
    Iso15693 = $40
  );

  // NFC ReaderMode Event Discovered TargetType
  P2pNfcActivatedMode = (
    PassiveMode = $00,
    ActiveMode = $01
  );

  // NFC ReaderMode Event Kind
  AQEventReaderKind = (
    TargetDiscovered = $10,
    TargetEventLost = $11
  );

  // NFC P2PMode Event Kind
  AQEventP2PKind = (
    NfcActivated = $10,
    NfcDeactivated = $11,
    NfcReciveData = $12,
    NfcNppData = $13,
    Llcp_Activated = $14,
    Llcp_DeActivated = $15
  );

  // NFC CardMode Event Kind
  AQEventCardKind = (
    FieldOn = $11,
    CardDeactivated = $12,
    CardActivated = $13,
    FieldOff = $14,
    Transaction = $15
  );
  //Nfc Header index
NfcHeader = (
    header_full = $0,
    header_first = $1,
    header_middle = $2,
    header_last = $3
);
//Media Mime Type
MediaMimetype   = (
    mime_text = $0,
    mime_application = $1
);
   //Reader Mode Collback function
   READEREVENTFUNC_ROUTINE =     function (lpThreadParameter:Pointer;
       readkind: AQEventReaderKind;   eventdata: PByte;
   eventdatalen: integer): Cardinal;  stdcall;
   //P2P Mode Collback function
   P2PEVENTFUNC_ROUTINE =     function (lpThreadParameter:Pointer;
       p2pkind: AQEventP2PKind;   eventdata: PByte;
   eventdatalen: integer): Cardinal;  stdcall;
   //Card Mode Collback function
   CARDEVENTFUNC_ROUTINE =     function (lpThreadParameter:Pointer;
       cardkind: AQEventCardKind;   eventdata: PByte;
   eventdatalen: integer): Cardinal;  stdcall;

   // AQ Device NFC first setting function
function AQNFCManager(lpThreadParameter: Pointer): AQErrorCode; stdcall;
// AQ Device NFc close function
procedure AQNFCDestroy(); stdcall;
// 카드 모드 세팅
function SetNFCCardMode(_cardfunc: CARDEVENTFUNC_ROUTINE): AQErrorCode; stdcall;
// Reader 모드 세팅
function SetNFCReaderMode(_readfunc: READEREVENTFUNC_ROUTINE;
 readermode: AQPollingReaderType): AQErrorCode; stdcall;
// Card 모드 세팅
function SetNFCP2PMode(_p2pfunc: P2PEVENTFUNC_ROUTINE): AQErrorCode; stdcall;

// 디바이스 리셋 함수
function ModeReset_init(): Boolean; stdcall;
// 에러 값 가져오는 함수
function GetNFCCommandErrorData(ErrorData: Pchar; Var ErrorDatalen: integer)
  : Boolean; stdcall;
// NFC 함수
// Polling Stop
function PollingStop(): AQErrorCode; stdcall;
// 디바이스 버전 채크
function AQDeviceVersion(): AQErrorCode; stdcall;
// Apdu cmdresp
function NfcApduCommand(Apdudata: PByte; len: integer; respdata: Pchar;
  Var resplen: integer): AQErrorCode; stdcall;
// jewel
function JEWELTOPAZCmdResp(_cmd: byte; _data: PByte; len: integer;
  respdata: PByte; Var resplen: integer): AQErrorCode; stdcall;

// ISO15693 APDU Command
function ISO15693CmdResp(_cmd: byte; payload: PByte; len: integer;
  respdata: PByte; Var resplen: integer): AQErrorCode; stdcall;

// ISO 7816 Open
function ISO7816Open(samIndex: byte): AQErrorCode; stdcall;

// ISO 7816 Close
function ISO7816Close(): AQErrorCode; stdcall;
// ISO 7816 APDU Command
function ISO7816CmdResp(cmddata: PByte; len: integer; _data: PByte;
  Var resplen: integer): AQErrorCode; stdcall;
// P2p 구현 함수
// Ip1타입 P2p
function NFCIp1Send(mi: byte; respdata: PByte; len: integer): AQErrorCode;
  stdcall;
// P2p Receive
function NPPServer(): AQErrorCode; stdcall;

// Mifare
// 키 인증 함수
function MIFAREAuth(sector: byte; keykind: byte; keydata: PByte; len: integer)
  : AQErrorCode; stdcall;
// Data Read 함수
function MIFARERead(sector: byte; blocknum: byte; respdata: PByte;
  Var resplen: integer): AQErrorCode; stdcall;
// Data Write 함수
function MIFAREWrite(sector: byte; blocknum: byte; _data: PByte; len: integer)
  : AQErrorCode; stdcall;
// NDEF 파싱 함수
function NFCDataParser(strData:PByte; strDatalen:Integer;
  Var parserpos:Integer; NFCParsebuf: PByte; Var NFCParselen:Integer)
  : AQErrorCode; stdcall;

  // Uri Type  Data Write
function ActiveUriDataWrite(headertype: NfcHeader; _uridata: PByte;
 len: integer) : AQErrorCode; stdcall;
// Uri Type  Data Mifare Write
function ActiveMifareUriDataWrite(sector: byte; blocknum: byte;
 _uridata: PByte; uridatalen: integer) : AQErrorCode; stdcall;
// Media data text/ Write
function ActiveMediaTextDataWrite(headertype: NfcHeader; MimeString: byte;
MimeStringlen: integer; payloaddata: PByte; payloaddatalen: integer)
 : AQErrorCode; stdcall;
// Media data application/ Write
function ActiveMediaApplicationDataWrite(headertype: NfcHeader; MimeString: byte;
MimeStringlen: integer; payloaddata: PByte; payloaddatalen: integer)
 : AQErrorCode; stdcall;
//카드 모드 NFC Write 함수
function AQDeviceNFCDataCardWrite(strData: Ansistring;
  maxbuflen: integer; _cardfunc: CARDEVENTFUNC_ROUTINE; cardtype: AQPollingCardType)
  : AQErrorCode; stdcall;
  //P2P 모드 NFC Write 함수
function AQDeviceNFCDataP2PWrite(strData : Ansistring;
  maxbuflen : integer; _p2pfunc: P2PEVENTFUNC_ROUTINE; p2ptype : AQPollingP2PType)
 : AQErrorCode; stdcall;
	//P2P 모드 NFC Server 함수
function AQDeviceNFCDataP2PServer(_p2pfunc: P2PEVENTFUNC_ROUTINE;
   p2ptype : AQPollingP2PType)
 : AQErrorCode; stdcall;
implementation

// AQ Device Instance 객체 가져오기
function AQNFCManager; external 'AQdeviceDll.dll';
// 인스턴스 객체 소멸
procedure AQNFCDestroy; external 'AQdeviceDll.dll';
// 카드 모드 세팅
function SetNFCCardMode; external 'AQdeviceDll.dll';
// Reader 모드 세팅
function SetNFCReaderMode; external 'AQdeviceDll.dll';
// Card 모드 세팅
function SetNFCP2PMode;  external 'AQdeviceDll.dll';
// 디바이스 리셋 함수
function ModeReset_init; external 'AQdeviceDll.dll';
// 에러 값 가져오는 함수
function GetNFCCommandErrorData; external 'AQdeviceDll.dll';
// NFC 함수
// Polling Stop
function PollingStop; external 'AQdeviceDll.dll';
// 디바이스 버전 채크
function AQDeviceVersion; external 'AQdeviceDll.dll';
// Apdu cmdresp
function NfcApduCommand; external 'AQdeviceDll.dll';
// jewel
function JEWELTOPAZCmdResp;
  external 'AQdeviceDll.dll';
// ISO15693 APDU Command
function ISO15693CmdResp;
  external 'AQdeviceDll.dll';
// ISO 7816 Open
function ISO7816Open;
  external 'AQdeviceDll.dll';
// ISO 7816 Close
function ISO7816Close; external 'AQdeviceDll.dll';
// ISO 7816 APDU Command
function ISO7816CmdResp; external 'AQdeviceDll.dll';
// P2p 구현 함수
// Ip1타입 P2p
function NFCIp1Send; external 'AQdeviceDll.dll';
// P2p Receive
function NPPServer; external 'AQdeviceDll.dll';
// Mifare
// 키 인증 함수
function MIFAREAuth; external 'AQdeviceDll.dll';
// Data Read 함수
function MIFARERead; external 'AQdeviceDll.dll';
// Data Write 함수
function MIFAREWrite; external 'AQdeviceDll.dll';
// Uri Type  Data Write
function ActiveUriDataWrite; external 'AQdeviceDll.dll';
// Uri Type  Data Mifare Write
function ActiveMifareUriDataWrite; external 'AQdeviceDll.dll';
// Media data text/ Write
function ActiveMediaTextDataWrite; external 'AQdeviceDll.dll';
// Media data application/ Write
function ActiveMediaApplicationDataWrite; external 'AQdeviceDll.dll';
//카드 모드 NFC Write 함수
function AQDeviceNFCDataCardWrite; external 'AQdeviceDll.dll';
//P2P 모드 NFC Write 함수
function AQDeviceNFCDataP2PWrite; external 'AQdeviceDll.dll';
//P2P 모드 NFC Server 함수
function AQDeviceNFCDataP2PServer; external 'AQdeviceDll.dll';
// NDEF 파싱 함수
function NFCDataParser; external 'AQdeviceDll.dll';
end.
