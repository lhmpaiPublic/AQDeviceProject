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
    Label2: TLabel;
    ComboBox1: TComboBox;
    ComboBox2: TComboBox;
    ListBox1: TListBox;
    Button3: TButton;
    procedure Button1Click(Sender: TObject);
    procedure Button2Click(Sender: TObject);
    procedure FormCreate(Sender: TObject);
    procedure FormClose(Sender: TObject; var Action: TCloseAction);
    procedure Button3Click(Sender: TObject);
  private
    { Private declarations }
  public
    { Public declarations }
  end;
  function Readerfunc(lpThreadParameter:Pointer;
       readkind: AQEventReaderKind;   eventdata: PByte;
   eventdatalen: integer): AQErrorCode;  stdcall;
   function P2pfunc(lpThreadParameter:Pointer;
       p2pkind: AQEventP2PKind;   eventdata: PByte;
   eventdatalen: integer): AQErrorCode;  stdcall;
   function Cardfunc(lpThreadParameter:Pointer;
       cardkind: AQEventCardKind;   eventdata: PByte;
   eventdatalen: integer): AQErrorCode;  stdcall;
var
  Form1: TForm1;
  p:pointer;
  error:AQErrorCode;

implementation

{$R *.dfm}

procedure TForm1.Button1Click(Sender: TObject);
var
  ReaderType : AQPollingReaderType;
begin
    case ComboBox1.ItemIndex of
    0 :
     begin
      If Any_Ok = SetNFCCardMode(Cardfunc) Then
      ListBox1.Items.Add('Card Mode Ok');;
    end;
    1 :
    begin
    If Any_Ok = SetNFCP2PMode(P2pfunc) Then
      ListBox1.Items.Add('P2P Mode Ok');;
    end;
    2 :
    begin
      case ComboBox2.ItemIndex of
       0: ReaderType:=Reader_TypeA;
       1: ReaderType:=Reader_TypeB;
       2: ReaderType:=Reader_Felica212;
       3: ReaderType:=Reader_Felica424;
       4: ReaderType:=Reader_Iso15693;
      end;
      If Any_Ok = SetNFCReaderMode(Readerfunc, ReaderType) Then
      ListBox1.Items.Add('Reader Mode Ok');
    end;
    end;
end;
procedure TForm1.Button2Click(Sender: TObject);
begin
  PollingStop();
end;
procedure TForm1.Button3Click(Sender: TObject);
var
googleuri:String ;
 error : AQErrorCode;
begin
    googleuri := 'http://www.naver.com';
	error := ActiveUriDataWrite(header_full,
  Pbyte(googleuri) , Length(googleuri));
	If error=Any_Ok Then
    ListBox1.Items.Add('write ok')
  else
    ListBox1.Items.Add('write faile');
end;

procedure TForm1.FormClose(Sender: TObject; var Action: TCloseAction);
begin
    AQNFCDestroy();
end;

procedure TForm1.FormCreate(Sender: TObject);
begin
    ListBox1.Items.Add('===>>');
    ComboBox1.Items.Add('Card Mode');
    ComboBox1.Items.Add('P2P Mode');
    ComboBox1.Items.Add('Reader Mode');

    ComboBox2.Items.Add('Reader_None');
    ComboBox2.Items.Add('Reader_TypeA');
    ComboBox2.Items.Add('Reader_Felica212');
    ComboBox2.Items.Add('Reader_Felica424');
    ComboBox2.Items.Add('Reader_Iso15693');
    error :=  AQNFCManager(0);
    case error of
    Any_Ok:  ListBox1.Items.Add('NFC Open Ok');

   Any_E_NotNfcOpen:  ListBox1.Items.Add('NFC Open Fail');

   Any_E_NotSerialPort:  ListBox1.Items.Add('SerialPort Error');
    end;
end;

function Cardfunc(lpThreadParameter: Pointer;
  cardkind: AQEventCardKind; eventdata: PByte;
  eventdatalen: integer): AQErrorCode;
begin
        ShowMessage('Hi! Card Mode ');
end;

function P2pfunc(lpThreadParameter: Pointer;
  p2pkind: AQEventP2PKind; eventdata: PByte;
  eventdatalen: integer): AQErrorCode;
begin
         ShowMessage('Hi! P2p Mode ');
end;

function Readerfunc(lpThreadParameter: Pointer;
  readkind: AQEventReaderKind; eventdata: PByte;
  eventdatalen: integer): AQErrorCode;
begin
         ShowMessage('Hi! Reader Mode ');
end;

end.
