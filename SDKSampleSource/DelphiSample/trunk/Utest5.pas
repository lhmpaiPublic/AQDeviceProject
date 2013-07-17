unit Utest5;

interface

type
TPersion = class(TObject)
  private
  ttt : string;
  public
  Name : string;
  Age : byte;
  Address : string;
  Constructor Create; virtual;
    function Getname: string;
    function Echo(Value: string): string;
  end;

TEmp = class(TPersion)
  public
   Office : String;
   Empno : Integer;
   Baserate : real;
   Constructor Create; override;
   function Salary : real; virtual; abstract;
end;

THourly = class(TEmp)
  Hrs : Integer;
  Constructor Create; override;
  function Salary : real; override;
end;

TSalary = class(TEmp)
  Salesamt : real;
  Commissionrate : real;
  Constructor Create; override;
  function Salary : real; override;
end;
implementation

{ TPersion }

constructor TPersion.Create;
begin
 Name := 'Kim';
 Age := 20;
 Address := 'Anywhere';
end;

function TPersion.Getname: string;
begin
 Result := Name;
end;

{ TEmp }

constructor TEmp.Create;
begin
  inherited;
 (* 상속받은 create를 재정의 합니다*)
 Office := '데브기어';
 Empno := 1;
 Baserate := 10;
end;

{ THourly }

constructor THourly.Create;
begin
  inherited;
 Hrs := 10;
end;

function THourly.Salary: real;
begin
 Result := Baserate* Hrs;
end;

{ TSalary }

constructor TSalary.Create;
begin
  inherited;
  Commissionrate := 1;
  Salesamt := 5;
end;

function TSalary.Salary: real;
begin
  result := (Salesamt* Commissionrate) + (Baserate + 40.0);
end;

function TPersion.Echo(Value: string): string;
begin
 Result := Value;
end;

initialization

Finalization

end.
