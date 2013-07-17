program test;

uses
  Vcl.Forms,
  Utest in 'Utest.pas' {Form1},
  Utest5 in 'Utest5.pas',
  AQLib in 'AQLib.pas';

{$R *.res}

begin
  Application.Initialize;
  Application.MainFormOnTaskbar := True;
  Application.CreateForm(TForm1, Form1);
  Application.Run;
end.
