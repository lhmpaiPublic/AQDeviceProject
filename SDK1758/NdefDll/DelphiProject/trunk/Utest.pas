unit Utest;

interface

uses
  Winapi.Windows, Winapi.Messages, System.SysUtils, System.Variants, System.Classes, Vcl.Graphics,
  Vcl.Controls, Vcl.Forms, Vcl.Dialogs, Vcl.StdCtrls, AQLib;

type
  TForm1 = class(TForm)
    Button1: TButton;
    Button2: TButton;
    Label1: TLabel;
    ComboBox1: TComboBox;
    ListBox1: TListBox;
    procedure Button1Click(Sender: TObject);
    procedure Button2Click(Sender: TObject);
    procedure FormCreate(Sender: TObject);
    procedure FormClose(Sender: TObject; var Action: TCloseAction);
  private
    { Private declarations }
  public
    { Public declarations }
  end;
  function Readerfunc(lpThreadParameter:Pointer;
       readkind: AQEventReaderKind;   eventdata: PByte;
   eventdatalen: integer): Cardinal;  stdcall;
   function P2pfunc(lpThreadParameter:Pointer;
       p2pkind: AQEventP2PKind;   eventdata: PByte;
   eventdatalen: integer): Cardinal;  stdcall;
   function Cardfunc(lpThreadParameter:Pointer;
       cardkind: AQEventCardKind;   eventdata: PByte;
   eventdatalen: integer): Cardinal;  stdcall;
   //Listbox 출력 함수
   procedure AddListbox(st: string);
  //Card Mode Setting 및 Data Write
  function CardModeTagWrite(strData : Ansistring): boolean;
  //P2P Client Mode Setting 및 Data Write
  function P2PClientModeTagWrite(strData : Ansistring): boolean;
var
  Form1: TForm1;
  p:pointer;
  //AQ Nfc 초기화 상태
  bAQStart:AQErrorCode;
  googleuri: Ansistring ;
implementation

{$R *.dfm}

//Mode Start
procedure TForm1.Button1Click(Sender: TObject);
begin
   case ComboBox1.ItemIndex of
    0 :    //Card Mode
     begin
      googleuri := 'URLBASE,http://www.naver.com';
      If CardModeTagWrite(googleuri) Then
      AddListbox('Card Mode Ok')
      else
      AddListbox('Card Mode faile');
    end;   //0
    1 :     //P2P Server Mode
    begin
    If Any_Ok = AQDeviceNFCDataP2PServer(P2pfunc, P2P_All) Then
      AddListbox('P2P Server Mode Ok')
      else
      AddListbox('P2P Mode faile');
    end;  //1
    2 :     //P2P Client Mode
    begin
      googleuri := 'URLBASE,http://www.naver.com';
      If P2PClientModeTagWrite(googleuri) Then
      AddListbox('P2P Client Mode Ok')
      else
      AddListbox('P2P Mode faile');
    end;   //2
    3 :       //Reader Mode
    begin
      If Any_Ok = SetNFCReaderMode(Readerfunc, Reader_TypeA) Then
      AddListbox('Reader Mode Ok')
      else
      AddListbox('Reader Mode faile');
    end;   //3
  end;  //case ComboBox1.ItemIndex of
end; //TForm1.Button1Click

 //Mode Stop
procedure TForm1.Button2Click(Sender: TObject);
begin
    If bAQStart = Any_Ok Then
    begin
      PollingStop();
      AddListbox('PollingStop');
    end;    // If bAQStart = Any_Ok Then
end;   //TForm1.Button2Click

//종료
procedure TForm1.FormClose(Sender: TObject; var Action: TCloseAction);
begin
    AQNFCDestroy();
end;  //TForm1.FormClose

//초기화
procedure TForm1.FormCreate(Sender: TObject);
begin
    ListBox1.Items.Add('===>>');
    ComboBox1.Items.Add('Card Mode');
    ComboBox1.Items.Add('P2P Server Mode');
    ComboBox1.Items.Add('P2P Client Mode');
    ComboBox1.Items.Add('Reader Mode');
    ComboBox1.ItemIndex := 0;
    //AQ NFC
    bAQStart :=  AQNFCManager(self);
    case bAQStart of
    Any_Ok:
     begin
       ListBox1.Items.Add('NFC Open Ok');
     end;   //Any_Ok
    else
     begin
       ListBox1.Items.Add('NFC Open Fail');
     end;  //else
    end;  //case bAQStart of
end;  //TForm1.FormCreate

//================================================================
//여기 SDK 내부에서 NFC 모듈을 운영하는 프로세서
//이곳에서 처리하면 스래드가 틀려서 메모리 접근 에러 문제 발생할 수 있음
//메인 스래드로 넘겨서 처리하세요
//Card Call back function
function Cardfunc(lpThreadParameter: Pointer;
  cardkind: AQEventCardKind; eventdata: PByte;
  eventdatalen: integer): Cardinal;
var
 return:Cardinal;
begin
  return := 0;
   AddListbox('Cardfunc');
  case cardkind of
        FieldOn:
        begin
          AddListbox('FieldOn');
        end;
        FieldOff:
        begin
         AddListbox('FieldOff');
        end;
        Transaction:
        begin
         AddListbox('Transaction');
        end;
  end;   //case cardkind of
  Cardfunc:=return;
end;    //Cardfunc

 //P2P Call back function
function P2pfunc(lpThreadParameter: Pointer;
  p2pkind: AQEventP2PKind; eventdata: PByte;
  eventdatalen: integer): Cardinal;
 var
 return:Cardinal;
 RespData: array[0..1024] of byte;
 Resplen:Integer;
 bklen: array[0..3] of byte;
 ErrCheck:AQErrorCode;

 ParserTemp11: array[0..1024] of byte;
 ParserTemp11len:Integer;
 temppos:Integer;
 Lenless:Integer;
 pos:Integer;
 ParserStringData:AnsiString;
begin
  return := 0;
  RespData[0] := 0;
  ZeroMemory(@RespData[0], Length(RespData) * SizeOf(RespData[0])) ;
  AddListbox('P2pfunc');
  case p2pkind of
    Llcp_Activated:
    begin
      AddListbox('Llcp_Activated');
    end;
    Llcp_DeActivated:
    begin
      AddListbox('Llcp_DeActivated');
      PollingStop();
      AddListbox('PollingStop');
    end;
    NfcNppData:
    begin
      AddListbox('NfcNppData');
      if eventdatalen >= 4 then
      begin
        bklen[3] :=  eventdata[0];
				bklen[2] :=  eventdata[1];
				bklen[1] :=  eventdata[2];
				bklen[0] :=  eventdata[3];
        CopyMemory(@Resplen,  @bklen[0], 4);
        CopyMemory(@RespData[0],  @eventdata[4], Resplen);
      end;
      pos:=0;
      lenless:=Resplen;
      temppos:=0;
      ParserTemp11len:=0;
       while lenless>0 do
       begin
          ParserTemp11len:=1024;
         ErrCheck:=NFCDataParser(@RespData[pos],lenless,
         temppos, @ParserTemp11[0], ParserTemp11len);
         if ErrCheck <> Any_Ok then break;
         AddListbox(PAnsiChar(@ParserTemp11[0]));
         lenless:=lenless-temppos;
         pos:=pos+temppos;
       end;  //while lenless>0 do
    end;
  end;
  P2pfunc:=return;
end; //P2pfunc

// Reader Call back function
function Readerfunc(lpThreadParameter: Pointer;
  readkind: AQEventReaderKind; eventdata: PByte;
  eventdatalen: integer): Cardinal;
var
 return:Cardinal;
 RespData: array[0..1024] of byte;
 Resplen:Integer;
 i:Integer;
 datapos:Integer;
 ErrCheck:AQErrorCode;
 readlen:Integer;

 ParserTemp11: array[0..1024] of byte;
 ParserTemp11len:Integer;
 temppos:Integer;
 Lenless:Integer;
 pos:Integer;
 ParserStringData:AnsiString;

 //밑에 인수는 쓰지 않는 것(아무 변수나 선언한 것)
 // 없으면 에러가 난다 이유를 알아봐야 함
 //testtemp:Integer;

begin
  return := 0;
  ZeroMemory(@RespData[0], Length(RespData) * SizeOf(RespData[0])) ;
  AddListbox('Readerfunc');
  case readkind of
        TargetDiscovered: //카드를 접촉했을 때
        begin
         AddListbox('TargetDiscovered');
         case ReaderModeDiscovered(eventdata[0]) of
              TypeA:
              begin
                AddListbox('TypeA');
              end;   //TypeA
              MifareEtcTag:
              begin
               AddListbox('MifareEtcTag');
               datapos:=0;
               Resplen:=1024;
               i:=4;
               ErrCheck:= MIFARERead(0,i,@RespData[datapos],Resplen);
               if ErrCheck = Any_Ok then
                begin
                  datapos:=Resplen;
                  readlen:=RespData[1]+3;
                  while datapos<readlen do
                    begin
                      i:=i+4;
                      ErrCheck:= MIFARERead(0,i,@RespData[datapos],Resplen);
                      datapos:=datapos+Resplen;
                      if ErrCheck <> Any_Ok then break;
                    end;  //while datapos>readlen do
                end; //if ErrCheck = Any_Ok then
                AddListbox(intToStr(readlen));
                pos:=2;
                lenless:=datapos;
                while lenless>0 do
                begin
                ParserTemp11len:=1024;
                 ErrCheck:=NFCDataParser(@RespData[pos],lenless,
                  temppos, @ParserTemp11[0], ParserTemp11len);
                  if ErrCheck <> Any_Ok then break;

                  //SetString(ParserStringData,  PAnsiChar(@ParserTemp11[0]), ParserTemp11len);
                  AddListbox(PAnsiChar(@ParserTemp11[0]));
                  lenless:=lenless-temppos;
                  pos:=pos+temppos;
                end;  //while lenless>0 do
              end;   //MifareEtcTag
         end;  //case ReaderModeDiscovered(eventdata[0]) of
        end; //TargetDiscovered
        TargetEventLost:  //카드 접촉이 끊겼을 때
        begin
          AddListbox('TargetEventLost');
        end;   //TargetEventLost
  end; //case readkind of
  result:=return;
end; // Readerfunc

//==============================================================

//ListBox 출력
procedure AddListbox(st: string);
begin
    Form1.ListBox1.Items.Add(st);
    Form1.ListBox1.TopIndex := -1 + Form1.ListBox1.Items.Count;
end;    //AddListbox

//Card Mode TagWrite
function CardModeTagWrite(strData : Ansistring): boolean;
var
 ErrCheck:AQErrorCode;
begin
   If bAQStart <> Any_Ok Then
    begin
      AddListbox('Not NFC');
    end
    else
    begin
      ErrCheck := AQDeviceNFCDataCardWrite(strData, 1024, Cardfunc, Card_Hostcard);
     case ErrCheck of
      Any_Ok :
      begin
       AddListbox('Card Write Ok');
      end;   //Any_Ok
     Any_E_NFCParserLoad :  //strData 형식이 잘못되었을 때
     begin
      AddListbox('Nfc Parser Error');
     end;  //Any_E_NFCParserLoad
    else
     begin
      AddListbox('Card Mode Error');
     end;   //else
    end;  //case ErrCheck of
    end;
   CardModeTagWrite := ErrCheck=Any_Ok;
end;  //CardModeTagWrite

// P2P Client Write
function P2PClientModeTagWrite(strData : Ansistring): boolean;
var
 ErrCheck:AQErrorCode;
begin
   If bAQStart <> Any_Ok Then
   begin
      AddListbox('Not NFC');
   end
   else  // ! If bAQStart <> Any_Ok Then
   begin
     ErrCheck := AQDeviceNFCDataP2PWrite(strData, 1024, P2pfunc,
       P2P_All);
     case ErrCheck of
      Any_Ok :
      begin
       AddListbox('P2P Write Ok');
      end;   //Any_Ok
     Any_E_NFCParserLoad :    //strData 형식이 잘못되었을 때
     begin
      AddListbox('Nfc Parser Error');
     end;  //Any_E_NFCParserLoad
     else  // ! case ErrCheck of
     begin
      AddListbox('P2P Error');
     end;   //else
    end;  //case ErrCheck of
   end;  //If bAQStart <> Any_Ok Then
   P2PClientModeTagWrite := ErrCheck=Any_Ok;
end;  //P2PClientModeTagWrite

end.
