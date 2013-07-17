Public Enum AQErrorCode
    Any_Ok = &H0
    Any_E_NotConnected = &H1
    Any_E_CmdParUnknown = &H2
    Any_E_Nok = &H3
    Any_E_NoPipeAvailable = &H4
    Any_E_RegParUnknown = &H5
    Any_E_PipeNotOpened = &H6
    Any_E_CmdNotSupported = &H7
    Any_E_Inhibited = &H8
    Any_E_Timeout = &H9
    Any_E_RegAccessDenied = &HA
    Any_E_PipeAccessDenied = &HB
    Any_E_CrcError = &H80
    Any_E_SamCount = &H81
    Any_E_SamExpired = &H82
    Any_E_SamLicense = &H83
    Any_E_SamInvalid = &H84
    Any_E_SamEmpty = &H85
    Any_E_SamInvalidLicense = &H86
    Any_E_NotNfcOpen = &HF1
    Any_E_NotNfc7816Open = &HF2
    Any_E_NotSerialPort = &HF3
    Any_E_None = &HFF
End Enum
'NFC Polling Reader 타입
Public Enum AQPollingReaderType
    'Reader Mode Setting
    Reader_None = &H0
    Reader_TypeA = &H1
    Reader_TypeB = &H2
    Reader_Felica212 = &H4
    Reader_Felica424 = &H8
    Reader_Iso15693 = &H10
End Enum
'NFC ReaderMode Event Discovered TargetType
Public Enum ReaderModeDiscovered
    TypeA = &H1
    MifareEtcTag = &H2
    Mifare1k4k = &H4
    TypeB = &H8
    Felica = &H10
    JewelTopaz = &H20
    Iso15693 = &H40
End Enum
'NFC P2p Mode Type
Public Enum P2pNfcActivatedMode
    PassiveMode = &H0
    ActiveMode = &H1
End Enum
'NFC ReaderMode Event Kind
Public Enum AQEventReaderKind
    TargetDiscovered = &H10
    TargetEventLost = &H11
End Enum
'NFC P2PMode Event Kind
Public Enum AQEventP2PKind
    NfcActivated = &H10
    NfcDeactivated = &H11
    NfcReciveData = &H12
    NfcNppData = &H13
    Llcp_Activated = &H14
    Llcp_DeActivated = &H15
End Enum
'NFC CardMode Event Kind
Public Enum AQEventCardKind
    FieldOn = &H11
    CardDeactivated = &H12
    CardActivated = &H13
    FieldOff = &H14
    Transaction = &H15
End Enum
'Nfc Header index
Public Enum NfcHeader
    header_full = &H0
    header_first = &H1
    header_middle = &H2
    header_last = &H3
End Enum
'Media Mime Type
Public Enum MediaMimetype
    mime_text = &H0
    mime_application = &H1
End Enum

Module AQdeviceModule

    Public Delegate Function READEREVENTFUNC_ROUTINE(ByRef lpThreadParameter As Integer, ByVal readkind As AQEventReaderKind, ByVal eventdata As Byte, ByVal eventdatalen As Integer) As UInteger
    Public Delegate Function P2PEVENTFUNC_ROUTINE(ByRef lpThreadParameter As Integer, ByVal readkind As AQEventP2PKind, ByVal eventdata As Byte, ByVal eventdatalen As Integer) As UInteger
    Public Delegate Function CARDEVENTFUNC_ROUTINE(ByRef lpThreadParameter As Integer, ByVal readkind As AQEventCardKind, ByVal eventdata As Byte, ByVal eventdatalen As Integer) As UInteger

    'AQ Device NFC 처음 세팅 함수
    Public Declare Function AQNFCManager Lib "AQdeviceDll.dll" _
    (ByRef lpThreadParameter As UInteger) As AQErrorCode
    'AQ Device NFc 종료 함수
    Public Declare Sub AQNFCDestroy Lib "AQdeviceDll.dll" _
    ()

    'Reader Mode 처음 세팅 함수
    'Card Mode 처음 세팅 함수
    Public Declare Function SetNFCCardMode Lib "AQdeviceDll.dll" _
    (ByVal _cardfunc As CARDEVENTFUNC_ROUTINE) As AQErrorCode
    'Reader Mode 처음 세팅 함수
    Public Declare Function SetNFCReaderMode Lib "AQdeviceDll.dll" _
    (ByVal _readfunc As READEREVENTFUNC_ROUTINE, ByVal readermode As AQPollingReaderType) As AQErrorCode
    'P2P Mode 처음 세팅함수
    Public Declare Function SetNFCP2PMode Lib "AQdeviceDll.dll" _
    (ByVal _p2pfunc As P2PEVENTFUNC_ROUTINE) As AQErrorCode


    '디바이스 다시 초기화(시리얼 포트까지 초기화)
    Public Declare Function ModeReset_init Lib "AQdeviceDll.dll" _
    () As UInteger
    '에러 시 에러 데이터 가져오기(에러 확인 함수)
    Public Declare Function GetNFCCommandErrorData Lib "AQdeviceDll.dll" _
    (ByRef ErrorData As Byte, ByRef ErrorDatalen As UInteger) As UInteger
    'NFC 함수
    'PollingStop
    Public Declare Function PollingStop Lib "AQdeviceDll.dll" _
    () As AQErrorCode

    'Apdu cmdresp
    Public Declare Function NfcApduCommand Lib "AQdeviceDll.dll" _
    (ByRef Apdudata As Byte, ByVal len As UInteger, ByRef respdata As Byte, ByRef resplen As UInteger) As AQErrorCode
    'Ndef data Write
    Public Declare Function NDEFDataWrite Lib "AQdeviceDll.dll" _
   (ByRef Ndefdata As Byte, ByVal len As UInteger) As AQErrorCode
    'Ndef data Read
    Public Declare Function NDEFDataRead Lib "AQdeviceDll.dll" _
   (ByRef respdata As Byte, ByVal len As UInteger) As AQErrorCode
    'jewel
    Public Declare Function JEWELTOPAZCmdResp Lib "AQdeviceDll.dll" _
    (ByVal _cmd As Byte, ByRef _data As Byte, ByVal len As UInteger, ByRef respdata As Byte, ByRef resplen As UInteger) As AQErrorCode
    'iso15693
    Public Declare Function ISO15693CmdResp Lib "AQdeviceDll.dll" _
    (ByVal _cmd As Byte, ByRef payload As Byte, ByVal len As UInteger, ByRef respdata As Byte, ByRef resplen As UInteger) As AQErrorCode
    'iso7816Open
    Public Declare Function ISO7816Open Lib "AQdeviceDll.dll" _
    (ByVal samIndex As Byte) As AQErrorCode
    'iso7816Close
    Public Declare Function ISO7816Close Lib "AQdeviceDll.dll" _
    () As AQErrorCode
    'iso7816cmdresp
    Public Declare Function ISO7816CmdResp Lib "AQdeviceDll.dll" _
    (ByRef cmddata As Byte, ByVal len As UInteger, ByRef respdata As Byte, ByRef resplen As UInteger) As AQErrorCode
    'p2p Clp1
    Public Declare Function NFCIp1Send Lib "AQdeviceDll.dll" _
   (ByVal mi As Byte, ByRef _data As Byte, ByVal len As UInteger) As AQErrorCode
    'p2p receive
    Public Declare Function NPPServer Lib "AQdeviceDll.dll" _
   () As AQErrorCode
    'p2p send
    Public Declare Function NPPClient Lib "AQdeviceDll.dll" _
   (ByRef _data As Byte, ByVal len As UInteger) As AQErrorCode
    'mifare 인증
    Public Declare Function MIFAREAuth Lib "AQdeviceDll.dll" _
   (ByVal sector As Byte, ByVal keykind As Byte, ByRef keydata As Byte, ByVal len As UInteger) As AQErrorCode
    'mifare read
    Public Declare Function MIFARERead Lib "AQdeviceDll.dll" _
   (ByVal sector As Byte, ByVal blocknum As Byte, ByRef respdata As Byte, ByRef resplen As UInteger) As AQErrorCode
    'mifare write
    Public Declare Function MIFAREWrite Lib "AQdeviceDll.dll" _
   (ByVal sector As Byte, ByVal blocknum As Byte, ByRef _data As Byte, ByVal len As UInteger) As AQErrorCode
    'Uri Type  Data Write
    Public Declare Function ActiveUriDataWrite Lib "AQdeviceDll.dll" _
   (ByVal headertype As NfcHeader, ByRef _uridata As Byte, ByVal len As UInteger) As AQErrorCode
    'Uri Type  Data Mifare Write
    Public Declare Function ActiveMifareUriDataWrite Lib "AQdeviceDll.dll" _
   (ByVal sector As Byte, ByVal blocknum As Byte, ByRef _uridata As Byte, ByVal uridatalen As UInteger) As AQErrorCode
    'Media data text/ Write
    Public Declare Function ActiveMediaTextDataWrite Lib "AQdeviceDll.dll" _
   (ByVal headertype As NfcHeader, ByRef MimeString As Byte, ByVal MimeStringlen As UInteger, ByRef payloaddata As Byte, ByVal payloaddatalen As UInteger) As AQErrorCode
    'Media data application/ Write
    Public Declare Function ActiveMediaApplicationDataWrite Lib "AQdeviceDll.dll" _
   (ByVal headertype As NfcHeader, ByRef MimeString As Byte, ByVal MimeStringlen As UInteger, ByRef payloaddata As Byte, ByVal payloaddatalen As UInteger) As AQErrorCode
End Module